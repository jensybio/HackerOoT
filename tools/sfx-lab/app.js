"use strict";
const $ = id => document.getElementById(id);
const el = (tag, text, cls) => {
  const node = document.createElement(tag);
  if (text !== undefined) node.textContent = text;
  if (cls) node.className = cls;
  return node;
};
const hex = id => "0x" + id.toString(16).toUpperCase().padStart(4, "0");
const title = s => s.name.replace(/^NA_SE_[A-Z]+_/, "").toLowerCase()
  .replace(/_/g, " ").replace(/\b[a-z]/g, c => c.toUpperCase());
const labels = {natural: "Natural", stop: "Timed stop", stopped: "Timed stop", blocked: "Blocked", empty: "Empty", silent: "Silent", unscanned: "Unknown"};
let catalog, selected, visible = [], mix = "full", job = null, take = null;
let context, gain, serial = 0, scanSort = 0;
const observed = new Map(), observedSilent = new Set(), reverse = new Map();
const repeat = () => $("repeat").getAttribute("aria-pressed") === "true";
function indexSources(id, sources) {
  for (const source of sources) {
    if (!reverse.has(source)) reverse.set(source, new Set());
    reverse.get(source).add(id);
  }
}
function sourceLabel(source) {
  return /^wave-\d+$/.test(source) ? "Synthetic waveform " + source.slice(5) : source;
}
function inspector() {
  if (!selected) return;
  const actual = observed.get(selected.id), sources = actual || selected.sources;
  const silent = observedSilent.has(selected.id) || (!actual && selected.status === "silent");
  $("sourceOrigin").textContent = actual ? "Last playback" : (sources.length || silent) ? "Dry scan" : "Not inspected";
  $("sources").replaceChildren(...(sources.length ? sources.map(s => el("div", sourceLabel(s), "source")) :
    [el("span", silent ? "Silent SFX · no sound sources." : "Play to inspect source components.", "muted")]));
  if (actual) {
    $("scanStatus").textContent = silent ? "Last playback: Silent SFX" : "Last playback: Completed";
  }
  const matches = new Set(sources.flatMap(s => [...(reverse.get(s) || [])]));
  matches.delete(selected.id);
  $("sharedCount").textContent = matches.size + " known";
  const list = [...matches].sort((a,b) => a-b).map(id => byId.get(id)).filter(Boolean);
  $("shared").replaceChildren();
  function show(n) {
    $("shared").replaceChildren(...list.slice(0,n).map(s => {
      const button = el("button", hex(s.id) + " · " + title(s));
      button.onclick = () => {
        $("search").value = ""; $("bank").value = "";
        select(s); filter(true);
      };
      return button;
    }));
    if (list.length > n) {
      const more = el("button", "Show all " + list.length);
      more.onclick = () => show(list.length);
      $("shared").append(more);
    }
    if (!list.length) $("shared").append(el("span", "No known matches.", "muted"));
  }
  show(12);
}
const byId = new Map();
function select(s, scroll = false) {
  if (!s) return;
  if (selected !== s) { stop(); clearTake(); $("clock").textContent = "0.00 s"; $("progressBar").style.width = "0%"; }
  if (selected) {
    const old = $("row-" + selected.id);
    if (old) old.setAttribute("aria-selected", "false");
  }
  selected = s;
  $("soundId").textContent = hex(s.id);
  $("soundBank").textContent = s.bank + " bank";
  $("soundName").textContent = title(s);
  $("symbol").textContent = s.name;
  $("font").textContent = "Font " + s.font;
  $("scanStatus").textContent = "Dry scan: " + (labels[s.status] || s.status) +
    (s.reason ? " · " + s.reason : "");
  const row = $("row-" + s.id);
  if (row) {
    row.setAttribute("aria-selected", "true");
    $("sounds").setAttribute("aria-activedescendant", row.id);
    if (scroll) row.scrollIntoView({block:"nearest"});
  }
  $("play").disabled = !!job;
  updatePresets();
  inspector();
}
function scanLabel(s) {
  return observedSilent.has(s.id) ? "Silent" : labels[s.status] || s.status;
}
function sortSounds(sounds, direction) {
  return sounds.sort((a,b) => (direction ? direction * scanLabel(a).localeCompare(scanLabel(b)) : 0) || a.id-b.id);
}
function filter(scroll = false) {
  if (!catalog) return;
  const q = $("search").value.trim().toLowerCase();
  visible = catalog.sounds.filter(s => (!$("bank").value || s.bank === $("bank").value) &&
    (!q || [s.name, title(s), hex(s.id), String(s.id)].some(v => v.toLowerCase().includes(q))));
  sortSounds(visible, scanSort);
  $("count").textContent = visible.length + " / " + catalog.sounds.length;
  $("sounds").replaceChildren(...visible.map(s => {
    const row = el("button", undefined, "sound");
    row.id = "row-" + s.id; row.tabIndex = -1;
    row.setAttribute("role", "option");
    row.setAttribute("aria-selected", String(s === selected));
    row.title = s.name;
    row.append(el("span", hex(s.id), "id"), el("span", title(s), "name"),
      el("span", scanLabel(s), "flag " + (observedSilent.has(s.id) ? "good" : ["blocked","empty"].includes(s.status) ? "blocked" : s.status === "unscanned" ? "" : "good")));
    row.onclick = () => { select(s); $("sounds").focus({preventScroll:true}); };
    row.ondblclick = () => play();
    return row;
  }));
  $("sounds").removeAttribute("aria-activedescendant");
  if (visible.length) select(visible.includes(selected) ? selected : visible[0], scroll);
  else $("sounds").append(el("div", "No matching sounds.", "empty"));
}
function step(delta) {
  if (!visible.length) return;
  const i = visible.indexOf(selected);
  select(visible[Math.max(0, Math.min(visible.length-1, i < 0 ? 0 : i+delta))], true);
}
function setMix(value) {
  mix = value;
  document.querySelectorAll("[data-mix]").forEach(b => b.setAttribute("aria-pressed", String(b.dataset.mix === mix)));
}
function acoustic() {
  $("echoValue").textContent = $("echo").value + " / 127";
  const spec = catalog.specs.find(s => s.id === Number($("spec").value));
  $("rate").textContent = (spec.rate / 1000) + " kHz";
}
function volume() {
  $("volumeValue").textContent = $("volume").value + "%";
  if (gain) gain.gain.setTargetAtTime(Number($("volume").value)/100, context.currentTime, .015);
}
function clearTake() { take = null; $("export").disabled = true; $("export").title = "Export the last complete PCM take (up to 120 seconds)"; }
function transport(active, message) {
  $("play").disabled = active || !selected;
  $("stop").disabled = !active;
  $("stop").querySelector("span").textContent = job && job.releasing ? "Cut" : "Stop";
  $("status").textContent = message;
}
function kill(j) {
  j.controller.abort();
  for (const node of j.nodes) { try { node.stop(); } catch (_) {} }
  j.nodes.clear();
  fetch("/api/cancel", {method:"POST", headers:{"Content-Type":"application/json"},
    body:JSON.stringify({request:j.request})}).catch(() => {});
}
function stop(message = "Ready") {
  if (job) { const j = job; job = null; kill(j); transport(false, message); }
}
async function release() {
  const j = job;
  if (!j) return;
  if (j.releasing) { stop("Stopped"); return; }
  j.releasing = true;
  transport(true, "Releasing…");
  if (j.done) return; // A completed worker can still have a buffered tail.
  if (!j.rate) { j.releasePending = true; return; }
  try {
    const response = await fetch("/api/release", {method:"POST",
      headers:{"Content-Type":"application/json"}, body:JSON.stringify({request:j.request})});
    if (!response.ok) throw Error(response.statusText);
    await response.json(); // The worker may already have completed naturally.
  } catch (error) {
    if (job === j) stop("Stopped");
  }
}
function updatePresets() {
  const prior = $("preset").value, presets = selected?.presets || [];
  $("preset").replaceChildren(...presets.map(p => new Option(p.label, p.key)));
  if (presets.some(p => p.key === prior)) $("preset").value = prior;
  $("gameplayMode").disabled = !presets.length;
  if (!presets.length && $("playMode").value === "gameplay") $("playMode").value = "vanilla";
  playbackMode();
}
function playbackMode() {
  const active = $("playMode").value === "gameplay";
  $("durationRow").hidden = $("playMode").value !== "timed";
  $("gameplayRow").hidden = $("gameplayInfo").hidden = !active;
  const preset = selected?.presets.find(p => p.key === $("preset").value);
  $("gameplayInfo").textContent = preset?.duration != null
    ? "Release after " + preset.duration.toFixed(2) + " s, then original tail."
    : "Repeats at gameplay cadence until Stop.";
}
function parseSeed(value) {
  if (!/^(?:0x[0-9a-f]+|[0-9]+)$/i.test(value.trim())) return null;
  const seed = Number(value.trim());
  return Number.isInteger(seed) && seed >= 0 && seed <= 0xffffffff ? seed : null;
}
function seedMode() {
  $("seedValue").readOnly = $("seedMode").value === "random";
}
async function play() {
  if (!selected || job) return;
  clearTake();
  const settings = {id:selected.id, spec:Number($("spec").value), echo:Number($("echo").value), mix, live:true};
  if ($("playMode").value === "gameplay") settings.preset = $("preset").value;
  if ($("playMode").value === "timed") {
    const duration = Number($("duration").value);
    if (!Number.isFinite(duration) || duration < .1 || duration > 60) {
      transport(false, "Duration must be 0.1–60 s"); $("duration").focus(); return;
    }
    settings.stop = duration;
  }
  if ($("seedMode").value === "random") {
    settings.seed = crypto.getRandomValues(new Uint32Array(1))[0];
    $("seedValue").value = hex(settings.seed);
  } else {
    settings.seed = parseSeed($("seedValue").value);
    if (settings.seed === null) {
      transport(false, "Seed must be an unsigned 32-bit integer"); $("seedValue").focus(); return;
    }
  }
  const j = {request:Date.now()+"-"+(++serial)+"-"+Math.random().toString(36).slice(2),
    settings, controller:new AbortController(), nodes:new Set(), chunks:[], frames:0, rate:0, next:0, first:0, done:false, underruns:0, releasing:false, recorded:true, releasePending:false};
  job = j; transport(true, "Preparing sound…");
  $("clock").textContent = "0.00 s"; $("progressBar").style.width = "0%";
  try {
    if (!context) { context = new (window.AudioContext || window.webkitAudioContext)(); gain = context.createGain(); gain.connect(context.destination); volume(); }
    await context.resume();
    if (job !== j) return;
    const response = await fetch("/api/play", {method:"POST", headers:{"Content-Type":"application/json"},
      body:JSON.stringify({...settings, request:j.request}), signal:j.controller.signal});
    if (!response.ok) throw Error((await response.json()).error || response.statusText);
    const reader = response.body.getReader(), decoder = new TextDecoder();
    let pending = "";
    while (job === j) {
      const {value, done} = await reader.read();
      if (job !== j) return;
      pending += decoder.decode(value || new Uint8Array(), {stream:!done});
      const lines = pending.split("\n"); pending = lines.pop();
      for (const line of lines) if (line) {
        const msg = JSON.parse(line);
        // Keep only a short Web Audio lookahead, even if fetch delivers a burst.
        while (job === j && msg.type === "pcm" && j.next - context.currentTime > .25)
          await new Promise(resolve => setTimeout(resolve, 20));
        if (job !== j) return;
        message(j, msg);
        if (msg.type === "format" && j.releasing && j.releasePending) {
          j.releasing = false; j.releasePending = false; release();
        }
      }
      if (done) {
        if (pending.trim() || !j.done) throw Error("Incomplete PCM stream");
        break;
      }
    }
  } catch (error) {
    if (job === j) { stop("Playback failed: " + error.message); clearTake(); }
  }
}
function message(j, msg) {
  if (msg.type === "format") {
    if (j.rate || ![22050,32000].includes(msg.rate) || msg.channels !== 2) throw Error("Unexpected PCM format");
    j.rate = msg.rate;
  } else if (msg.type === "pcm") {
    if (!j.rate || j.done) throw Error("Unexpected PCM block");
    const bytes = Uint8Array.from(atob(msg.data), c => c.charCodeAt(0));
    if (!bytes.length || bytes.length % 4) throw Error("Malformed PCM");
    const view = new DataView(bytes.buffer), frames = bytes.length/4;
    const buffer = context.createBuffer(2, frames, j.rate);
    for (let c=0;c<2;c++) {
      const dest = buffer.getChannelData(c);
      for (let i=0;i<frames;i++) dest[i] = view.getInt16(i*4+c*2,true)/32768;
    }
    const node = context.createBufferSource();
    node.buffer = buffer; node.connect(gain); j.nodes.add(node);
    node.onended = () => { j.nodes.delete(node); node.disconnect(); };
    if (!j.first) {
      j.first = j.next = context.currentTime + .075;
      transport(true, j.releasing ? "Releasing…" : "Playing");
      requestAnimationFrame(() => tick(j));
    } else if (j.next < context.currentTime) {
      j.underruns++; j.next = context.currentTime + .025;
      transport(true, j.releasing ? "Releasing · stream recovered" : "Playing · stream recovered");
    }
    node.start(j.next); j.next += buffer.duration;
    j.frames += frames;
    if (j.recorded && j.frames <= j.rate * 120) j.chunks.push(bytes);
    else if (j.recorded) {
      j.recorded = false; j.chunks = [];
      $("export").title = "Recording limit (120 s) exceeded; playback continues";
    }
  } else if (msg.type === "done") {
    if (!j.rate || !j.frames || msg.frames !== j.frames) throw Error("PCM frame count mismatch");
    j.done = true; j.scheduledStop = msg.stop; j.silent = msg.silent === true;
    observed.set(j.settings.id, msg.sources);
    const wasSilent = observedSilent.has(j.settings.id);
    if (j.silent) observedSilent.add(j.settings.id); else observedSilent.delete(j.settings.id);
    const row = $("row-" + j.settings.id);
    if (row) {
      const flag = row.querySelector(".flag");
      const sound = byId.get(j.settings.id);
      flag.textContent = scanLabel(sound);
      flag.className = "flag " + (j.silent ? "good" : ["blocked","empty"].includes(sound.status) ? "blocked" : sound.status === "unscanned" ? "" : "good");
    }
    indexSources(j.settings.id, msg.sources);
    if (scanSort && wasSilent !== j.silent) filter(true);
    inspector();
    if (j.recorded) {
      take = {settings:j.settings, rate:j.rate, frames:j.frames, chunks:j.chunks};
      $("export").disabled = false;
    }
  } else if (msg.type === "error") throw Error(msg.message);
  else if (msg.type === "cancelled") throw Error("Stream cancelled");
}
function tick(j) {
  if (job !== j) return;
  const elapsed = Math.min(j.frames/j.rate, Math.max(0, context.currentTime-j.first));
  $("clock").textContent = elapsed.toFixed(2) + " s" + (j.done ? " / " + (j.frames/j.rate).toFixed(2) + " s" : "");
  $("progressBar").style.width = (j.done ? Math.min(100,elapsed*j.rate/j.frames*100) : 0) + "%";
  if (j.done && context.currentTime >= j.next && !j.nodes.size) {
    job = null; transport(false, j.underruns ? "Finished · "+j.underruns+" stream gaps" : j.silent ? "Finished · Silent SFX" : j.scheduledStop !== null ? "Finished · released" : "Finished");
    if (!j.recorded) $("status").textContent += " · WAV limit exceeded";
    $("clock").textContent = (j.frames/j.rate).toFixed(2) + " s";
    $("progressBar").style.width = "100%";
    if (repeat() && !j.releasing) play();
  } else requestAnimationFrame(() => tick(j));
}
function exportWav() {
  if (!take) return;
  const {rate, frames, chunks, settings} = take, size = frames*4;
  const header = new ArrayBuffer(44), v = new DataView(header);
  for (const [offset,s] of [[0,"RIFF"],[8,"WAVE"],[12,"fmt "],[36,"data"]])
    for (let i=0;i<s.length;i++) v.setUint8(offset+i,s.charCodeAt(i));
  v.setUint32(4,36+size,true); v.setUint32(16,16,true);
  v.setUint16(20,1,true); v.setUint16(22,2,true); v.setUint32(24,rate,true);
  v.setUint32(28,rate*4,true); v.setUint16(32,4,true); v.setUint16(34,16,true); v.setUint32(40,size,true);
  const url = URL.createObjectURL(new Blob([header,...chunks],{type:"audio/wav"}));
  const link = el("a"); link.href = url;
  link.download = hex(settings.id)+"-spec-"+settings.spec+"-echo-"+settings.echo+"-"+settings.mix+"-seed-"+hex(settings.seed)+(settings.preset ? "-"+settings.preset : "")+".wav";
  link.click(); setTimeout(() => URL.revokeObjectURL(url), 2000);
}
$("play").onclick = play; $("stop").onclick = release;
$("playMode").onchange = playbackMode; $("preset").onchange = playbackMode; playbackMode();
$("seedMode").onchange = seedMode; seedMode();
$("sortScan").onclick = () => {
  scanSort = scanSort === 0 ? 1 : scanSort === 1 ? -1 : 0;
  $("sortArrow").textContent = scanSort === 1 ? "↑" : scanSort === -1 ? "↓" : "↕";
  $("sortScan").setAttribute("aria-label", "Scan sort: " + (scanSort === 1 ? "ascending" : scanSort === -1 ? "descending" : "ID order"));
  filter(true);
};
$("repeat").onclick = () => $("repeat").setAttribute("aria-pressed", String(!repeat()));
$("export").onclick = exportWav; $("volume").oninput = volume;
$("echo").oninput = acoustic; $("spec").onchange = acoustic;
$("reset").onclick = () => { $("spec").value = "0"; $("echo").value = "0"; setMix("full"); acoustic(); };
document.querySelectorAll("[data-mix]").forEach(b => b.onclick = () => setMix(b.dataset.mix));
$("search").oninput = () => filter(); $("bank").onchange = () => filter();
$("search").onkeydown = e => { if (catalog && e.key === "ArrowDown") { e.preventDefault(); $("sounds").focus(); step(0); } };
$("sounds").onkeydown = e => {
  if (e.key === "ArrowUp" || e.key === "ArrowDown") { e.preventDefault(); step(e.key === "ArrowUp" ? -1 : 1); }
};
document.addEventListener("keydown", e => {
  if (e.code === "Space" && !e.repeat && !e.target.closest("input,select,button,textarea")) {
    e.preventDefault(); if (job) release(); else play();
  }
});
window.addEventListener("pagehide", () => { if (job) kill(job); });
(async () => {
  try {
    const response = await fetch("/api/catalog");
    if (!response.ok) throw Error(response.statusText);
    catalog = await response.json();
    for (const s of catalog.sounds) { byId.set(s.id,s); indexSources(s.id,s.sources); }
    for (const bank of new Set(catalog.sounds.map(s=>s.bank))) $("bank").add(new Option(bank, bank));
    for (const s of catalog.specs) $("spec").add(new Option(s.id + " · " + s.name,s.id));
    acoustic(); select(byId.get(0x6880) || catalog.sounds[0]); filter(true);
    $("engineState").textContent = "Engine ready · " + (catalog.hasScan ? "Dry scan loaded" : "No dry scan");
  } catch (error) { $("engineState").textContent = "Engine unavailable"; transport(false, error.message); }
})();
