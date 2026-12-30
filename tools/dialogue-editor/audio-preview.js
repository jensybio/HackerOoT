/* Lightweight Web Audio client for the shared native PCM stream. */
"use strict";

function resolvePreview(cue, catalog, mode) {
    const ids = catalog.soundIds || {};
    const mixed = catalog.mixed || {};
    let name = cue;
    if (/^0x[\da-f]{1,4}$/i.test(cue)) {
        const id = Number(cue);
        name = Object.keys(mixed).find(key => mixed[key] === id) ||
            Object.keys(ids).find(key => ids[key] === id) || cue;
    }
    const raw = (catalog.previews || []).includes(name) ? name : null;
    const id = Object.hasOwn(mixed, name) ? mixed[name] : null;
    if (mode === "mixed" && id !== null) return {mode:"mixed", id, name};
    if (raw !== null) return {mode:"raw", name:raw, fallback:mode === "mixed"};
    return null;
}

class DialoguePreview {
    constructor(status, active) {
        this.status = status;
        this.active = active;
        this.job = null;
        this.context = null;
        this.serial = 0;
    }

    stop(text = "") {
        const job = this.job;
        this.job = null;
        if (job) {
            job.abort.abort();
            if (job.mode === "mixed") {
                fetch("/audio/cancel", {method:"POST", headers:{"Content-Type":"application/json"},
                    body:JSON.stringify({request:job.token}), keepalive:true}).catch(()=>{});
            }
            for (const node of job.nodes) {
                node.onended = null;
                try { node.stop(); } catch {}
                node.disconnect();
            }
            job.nodes.clear();
        }
        this.active(false);
        this.status(text);
    }

    async play(target, spec, echo) {
        this.stop();
        const job = {mode:target.mode, token:Date.now()+"-"+(++this.serial)+"-"+crypto.getRandomValues(new Uint32Array(1))[0],
            abort:new AbortController(), nodes:new Set(), rate:0, frames:0, next:0, done:false, silent:false};
        this.job = job;
        this.active(true);
        this.status("Laster …");
        try {
            this.context ??= new AudioContext();
            await this.context.resume();
            if (this.job !== job) return;
            if (target.mode === "raw") {
                const response = await fetch("/preview/" + encodeURIComponent(target.name), {signal:job.abort.signal});
                if (!response.ok) throw Error("Råprøven er ikke tilgjengelig.");
                const buffer = await this.context.decodeAudioData(await response.arrayBuffer());
                if (this.job !== job) return;
                this.schedule(job, buffer);
                job.done = true;
            } else {
                const seed = crypto.getRandomValues(new Uint32Array(1))[0];
                const response = await fetch("/audio/play", {method:"POST", headers:{"Content-Type":"application/json"},
                    body:JSON.stringify({request:job.token, id:target.id, spec, echo, seed}), signal:job.abort.signal});
                if (!response.ok) {
                    const error = await response.json().catch(()=>({}));
                    throw Error(error.error || "Lydmotoren svarte ikke.");
                }
                const reader = response.body.getReader(), decoder = new TextDecoder();
                let pending = "";
                try {
                    while (this.job === job) {
                        const {value, done} = await reader.read();
                        if (this.job !== job) return;
                        pending += decoder.decode(value, {stream:!done});
                        let newline;
                        while ((newline = pending.indexOf("\n")) !== -1) {
                            const line = pending.slice(0,newline);
                            pending = pending.slice(newline+1);
                            if (line) {
                                while (this.job === job && job.next - this.context.currentTime > .25)
                                    await new Promise(resolve=>setTimeout(resolve,20));
                                if (this.job !== job) return;
                                this.packet(job, JSON.parse(line));
                            }
                        }
                        if (pending.length > 131072) throw Error("Ugyldig lydstrøm.");
                        if (done) break;
                    }
                    if (pending.trim() || !job.done) throw Error("Lydstrømmen ble avbrutt.");
                } finally {
                    await reader.cancel().catch(()=>{});
                    reader.releaseLock();
                }
            }
            // Natural completion only once the final scheduled buffer is heard.
            while (this.job === job && job.nodes.size)
                await new Promise(resolve=>setTimeout(resolve,20));
            if (this.job === job) {
                this.job = null;
                this.active(false);
                this.status(job.silent ? "SFX-en er stille i denne avspillingen." : "");
            }
        } catch (error) {
            if (this.job === job)
                this.stop("Kunne ikke spille av: " + error.message +
                    (target.mode === "mixed" ? " Prøv rå lydprøve hvis tilgjengelig." : ""));
        }
    }

    schedule(job, buffer) {
        const context = this.context, node = context.createBufferSource();
        node.buffer = buffer;
        node.connect(context.destination);
        job.nodes.add(node);
        node.onended = () => {job.nodes.delete(node); node.disconnect();};
        if (!job.next) {
            job.next = context.currentTime + .075;
            this.status(job.mode === "raw" ? "Spiller rå lydprøve …" : "Spiller mikset SFX …");
        } else if (job.next < context.currentTime) {
            job.next = context.currentTime + .025;
            this.status("Spiller mikset SFX · strømmen hentet seg inn.");
        }
        node.start(job.next);
        job.next += buffer.duration;
    }

    packet(job, msg) {
        if (job.done) throw Error("Uventede lyddata etter avslutning.");
        if (msg.type === "format") {
            if (job.rate || ![22050,32000].includes(msg.rate) || msg.channels !== 2)
                throw Error("Uventet lydformat.");
            job.rate = msg.rate;
        } else if (msg.type === "pcm") {
            if (!job.rate) throw Error("PCM uten lydformat.");
            const bytes = Uint8Array.from(atob(msg.data), c=>c.charCodeAt(0));
            if (!bytes.length || bytes.length%4 || bytes.length>65536) throw Error("Ugyldig PCM-blokk.");
            const view = new DataView(bytes.buffer), frames = bytes.length/4;
            const buffer = this.context.createBuffer(2, frames, job.rate);
            for (let channel=0;channel<2;channel++) {
                const out = buffer.getChannelData(channel);
                for (let i=0;i<frames;i++) out[i] = view.getInt16(i*4+channel*2,true)/32768;
            }
            this.schedule(job, buffer);
            job.frames += frames;
        } else if (msg.type === "done") {
            if (!job.rate || !job.frames || msg.frames !== job.frames) throw Error("Ufullstendig PCM.");
            job.done = true;
            job.silent = msg.silent === true;
        } else if (msg.type === "cancelled") {
            throw Error("Avspilling stoppet.");
        } else if (msg.type === "error") {
            throw Error(msg.message || "Lydmotorfeil.");
        } else throw Error("Ukjent lydpakke.");
    }
}

if (typeof module !== "undefined") module.exports = {DialoguePreview, resolvePreview};
