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
let meter = null;
const knobs = {}, mixModes = ["dry","full","wet"];
const observed = new Map(), observedSilent = new Set(), reverse = new Map();
const repeat = () => $("repeat").getAttribute("aria-pressed") === "true";
function indexSources(id, sources) {
  for (const source of sources) {
    if (!reverse.has(source)) reverse.set(source, new Set());
    reverse.get(source).add(id);
  }
}
let selectedSource = null, relatedId = null, sharedLimit = 12, mainScroll = 0;
let inspectorMode = "source", sequenceTargetId = null, sequenceEpoch = 0;
const inspectedSound = () => relatedId === null ? selected : byId.get(relatedId);
function sequenceContext(sound) {
  $("sequenceTarget").textContent = hex(sound.id) + " · " + title(sound);
  if (sequenceTargetId === sound.id) return;
  sequenceTargetId = sound.id;
  sequenceEpoch++;
  $("analyzeSequence").disabled = false;
  $("sequenceResults").replaceChildren();
  $("sequenceStatus").textContent = "Analyze with current settings and displayed seed.";
}
function inspectorTab(mode) {
  inspectorMode = mode;
  $("sourceView").hidden = mode !== "source";
  $("sequenceView").hidden = mode !== "sequence";
  $("sourceTab").setAttribute("aria-pressed", String(mode === "source"));
  $("sequenceTab").setAttribute("aria-pressed", String(mode === "sequence"));
  if (selected) sequenceContext(inspectedSound());
}
$("sourceTab").onclick = () => inspectorTab("source");
$("sequenceTab").onclick = () => inspectorTab("sequence");
const paramLabels = {basePitch:"Base pitch ×",channelPitch:"Channel pitch ×",layerBend:"Layer bend ×",
  vibrato:"Vibrato ×",portamento:"Portamento ×",resamplingRate:"DSP resample ×",
  velocity:"Velocity",envelope:"ADSR level",pan:"Pan (0–127)",left:"Left target (raw)",right:"Right target (raw)",
  gain:"Gain (Q4.4)",send:"Reverb send (raw)"};
function rangeText(bounds) {
  const format = n => Number(n.toFixed(5)).toString();
  return bounds[0] === bounds[1] ? format(bounds[0]) : format(bounds[0]) + " – " + format(bounds[1]);
}
const sec = n => n.toFixed(3) + " s";
function disclosure(label, cls) {
  const d = el("details", undefined, cls);
  d.append(el("summary", label));
  return d;
}
function instructionList(instructions, label = "Instructions") {
  const d = disclosure(label + " · " + instructions.total + " variants / " +
    instructions.executions + " executions", "seq-instructions");
  d.append(el("div", "First-executed order · runtime operand bytes · repeated identical instructions grouped.", "hint"));
  for (const op of instructions.rows) {
    const row = el("div", undefined, "seq-op");
    const addr = el("span", op.pc.toString(16).toUpperCase().padStart(4,"0"), "muted");
    const args = op.args.map(x=>x.toString(16).toUpperCase().padStart(2,"0")).join(" ");
    const name = el("span", op.name + (args ? "  " + args : ""));
    name.title = "Opcode 0x" + op.opcode.toString(16).toUpperCase() + " · " + sec(op.first) +
      (op.count > 1 ? " – " + sec(op.last) : "") + " · raw operands (hex)";
    if (op.description) name.append(el("div", op.description, "muted"));
    row.append(addr, name, el("span", "×" + op.count, "muted"));
    d.append(row);
  }
  if (instructions.total > instructions.rows.length)
    d.append(el("div", "Showing first " + instructions.rows.length + " variants.", "hint"));
  return d;
}
function sequenceRender(data) {
  const root = $("sequenceResults");
  root.replaceChildren();
  const summary = el("div", "Seed " + hex(data.seed) + " · Spec " + data.spec +
    " · " + data.mix + " · Echo " + data.echo + (data.preset ? " · " + data.preset : ""), "hint");
  root.append(summary, el("div", "Observed " + sec(data.duration) +
    (data.capped ? " · Inspection stop at " + sec(data.stopSeconds) : data.stopped ? " · Timed stop" : "") +
    (!data.finished ? " · observation limit reached" : "") + ". One run, not all source candidates.", "hint"));
  const button = el("button", "▶", "inline-play");
  button.title = "Play analyzed run";
  button.setAttribute("aria-label", button.title);
  button.dataset.preview = "analyzed:" + data.id;
  button.onclick = () => {
    if (job?.previewKey === button.dataset.preview) { release(); return; }
    if (job) stop();
    const settings = {id:data.id, seed:data.seed, spec:data.spec, mix:data.mix,
      echo:data.echo, live:true};
    if (data.preset) settings.preset = data.preset;
    if (data.stopSeconds !== null) settings.stop = data.stopSeconds;
    startPreview(settings, button.dataset.preview);
  };
  const playRow = el("div", undefined, "inspect-row");
  playRow.append(el("span", "Play analyzed run", "inspect-label"), button);
  root.append(playRow);
  if (!data.observedSources.length) root.append(el("div", "No audible source observed in this run.", "hint"));
  if (data.unmappedUpdates) root.append(el("div", data.unmappedUpdates + " voice updates without confirmed layer ownership.", "hint"));
  for (const channel of data.channels) {
    const section = disclosure("Channel " + channel.channel + " · " + channel.layers.length + " layers", "seq-channel");
    section.open = true;
    section.append(instructionList(channel.instructions));
    for (const layer of channel.layers) {
      const item = disclosure("Layer " + layer.layer + " · " + layer.noteCount + " voice allocations", "seq-layer");
      item.open = channel.layers.length <= 2;
      for (const source of layer.sources) {
        const row = el("div", undefined, "inspect-row");
        const audition = inlineButton("source", source, sourceLabel(source));
        audition.disabled = !meta(source).available;
        row.append(el("span", sourceLabel(source), "inspect-label"), audition);
        item.append(row);
      }
      if (!layer.sources.length) item.append(el("div", "No voice observed for this layer.", "hint"));
      else {
        item.append(el("div", sec(layer.first) + " – " + sec(layer.last) + " · observed parameter ranges", "hint"));
        const grid = el("div", undefined, "seq-parameters");
        for (const [key,label] of Object.entries(paramLabels)) {
          if (!(key in layer.parameters)) continue;
          grid.append(el("span", label, "muted"), el("span", rangeText(layer.parameters[key])));
        }
        item.append(grid, el("div", "Envelope states: " + layer.states.join(", "), "hint"));
        const notes = disclosure("Voice allocations · " + layer.noteCount, "seq-notes");
        for (const note of layer.notes)
          notes.append(el("div", "Slot " + note.slot + " #" + note.generation + " · " +
            sec(note.start) + " – " + sec(note.end) + " · " + note.sources.map(sourceLabel).join(", "), "hint"));
        if (layer.noteCount > layer.notes.length) notes.append(el("div", "Showing first " + layer.notes.length, "hint"));
        item.append(notes);
      }
      item.append(instructionList(layer.instructions));
      section.append(item);
    }
    root.append(section);
  }
  if (data.sequenceInstructions.total) root.append(instructionList(data.sequenceInstructions, "Global sequence / housekeeping"));
}
async function analyzeSequence() {
  const sound = inspectedSound();
  if (!sound) return;
  const seed = parseSeed($("seedValue").value);
  if (seed === null) { $("sequenceStatus").textContent = "Enter a valid seed first."; return; }
  const settings = {id:sound.id, seed, spec:Number($("spec").value), mix, echo:Number($("echo").value)};
  if (relatedId === null && $("playMode").value === "gameplay") settings.preset = $("preset").value;
  if (relatedId === null && $("playMode").value === "timed") {
    const duration = Number($("duration").value);
    if (!Number.isFinite(duration) || duration < .1 || duration > 60) {
      $("sequenceStatus").textContent = "Duration must be 0.1–60 s."; return;
    }
    settings.stop = duration;
  }
  const epoch = ++sequenceEpoch;
  $("analyzeSequence").disabled = true;
  $("sequenceResults").replaceChildren();
  $("sequenceStatus").textContent = "Analyzing…";
  try {
    const response = await fetch("/api/analyze", {method:"POST", headers:{"Content-Type":"application/json"},
      body:JSON.stringify({request:"inspect-"+Date.now()+"-"+epoch, ...settings})});
    const result = await response.json();
    if (epoch !== sequenceEpoch) return;
    if (!response.ok) throw Error(result.error || "Sequence analysis failed");
    sequenceRender(result);
    $("sequenceStatus").textContent = "Captured run · Analyze again to use changed settings.";
  } catch (error) {
    if (epoch === sequenceEpoch) $("sequenceStatus").textContent = error.message;
  } finally {
    if (epoch === sequenceEpoch) $("analyzeSequence").disabled = false;
  }
}
$("analyzeSequence").onclick = analyzeSequence;

const meta = source => catalog.sourceMeta[source] || {label:source, available:false};
function sourceLabel(source) { return meta(source).label; }
function inlineButton(kind, value, label) {
  const button = el("button", "▶", "inline-play");
  button.dataset.preview = kind + ":" + value;
  button.title = "Play " + label;
  button.setAttribute("aria-label", button.title);
  button.onclick = () => inlinePreview(kind, value);
  return button;
}
function inlineState() {
  const active = job?.previewKey;
  document.querySelectorAll("[data-preview]").forEach(button => {
    const playing = button.dataset.preview === active;
    button.textContent = playing ? "■" : "▶";
    button.setAttribute("aria-pressed", String(playing));
  });
}
function inspectRelated(id) {
  mainScroll = $("inspectorScroll").scrollTop;
  relatedId = id; inspector();
  $("inspectorScroll").scrollTop = 0;
}
function inspector() {
  if (!selected) return;
  const sound = inspectedSound();
  sequenceContext(sound);
  const related = relatedId !== null;
  const sources = [...new Set([...sound.sources, ...(observed.get(sound.id) || [])])].sort();
  const silent = !sources.length && sound.status === "silent";
  $("font").textContent = "Font " + sound.font;
  $("relatedHeader").hidden = !related;
  if (related) {
    $("relatedTitle").textContent = hex(sound.id) + " · " + title(sound);
    $("relatedPlay").dataset.preview = "sfx:" + sound.id;
    $("relatedPlay").onclick = () => inlinePreview("sfx", sound.id);
  } else delete $("relatedPlay").dataset.preview;
  $("sourceOrigin").textContent = sound.sourcePartial ? "Partial index" :
    sound.sourceEvidence === "reviewed variants" ? "Indexed · variants" : "Indexed · dry scan";
  $("sourceOrigin").title = "Indexed source candidates; reviewed table variants plus bounded dry playback. Not a proof of all possible game states.";
  $("sources").replaceChildren(...(sources.length ? sources.map(source => {
    const row = el("div", undefined, "inspect-row");
    const label = el(related ? "span" : "button", sourceLabel(source), "inspect-label");
    label.title = source;
    label.setAttribute("aria-pressed", String(!related && selectedSource === source));
    label.onclick = () => {
      if (!related) { selectedSource = source; sharedLimit = 12; inspector(); }
    };
    if (related) { label.removeAttribute("aria-pressed"); label.classList.add("related-source"); }
    const play = inlineButton("source", source, sourceLabel(source));
    play.disabled = !meta(source).available;
    if (play.disabled) play.title = "Local source unavailable";
    row.append(label, play);
    return row;
  }) : [el("span", silent ? "Silent SFX · no sound sources." : "No indexed sources.", "muted")]));
  const showShared = !related && sources.includes(selectedSource);
  $("sharedSection").hidden = !showShared;
  $("shared").replaceChildren();
  if (showShared) {
    const list = [...(reverse.get(selectedSource) || [])].filter(id => id !== selected.id)
      .sort((a,b) => a-b).map(id => byId.get(id)).filter(Boolean);
    $("sharedCount").textContent = list.length + " · " + sourceLabel(selectedSource);
    for (const sound of list.slice(0, sharedLimit)) {
      const row = el("div", undefined, "inspect-row");
      const link = el("button", hex(sound.id) + " · " + title(sound) + " ›", "inspect-label");
      link.title = "Inspect " + title(sound);
      link.onclick = () => inspectRelated(sound.id);
      row.append(link, inlineButton("sfx", sound.id, title(sound)));
      $("shared").append(row);
    }
    if (list.length > sharedLimit) {
      const more = el("button", "Show all " + list.length);
      more.onclick = () => { sharedLimit = list.length; inspector(); };
      $("shared").append(more);
    }
    if (!list.length) $("shared").append(el("span", "No known matches.", "muted"));
  }
  inlineState();
}
$("inspectorBack").onclick = () => {
  relatedId = null; inspector();
  $("inspectorScroll").scrollTop = mainScroll;
};
const byId = new Map();
function select(s, scroll = false) {
  if (!s) return;
  if (selected !== s) { relatedId = null; selectedSource = null; sharedLimit = 12; mainScroll = 0; stop(); clearTake(); $("clock").textContent = "0.00 s"; $("progressBar").style.width = "0%"; }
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
  if (!mixModes.includes(value)) return;
  mix = value;
  knobs.mix?.set(mixModes.indexOf(value));
  acousticHint();
}
function acousticHint() {
  const hint = $("acousticHint");
  if (job?.settings.source) hint.textContent = "Raw source audition bypasses acoustic settings.";
  else if (job && (job.settings.spec !== Number($("spec").value) ||
      job.settings.echo !== Number($("echo").value) || job.settings.mix !== mix))
    hint.textContent = "Current take: Spec "+job.settings.spec+" · Echo "+job.settings.echo+
      " · "+job.settings.mix.toUpperCase()+" → changes apply to the next playback.";
  else hint.textContent = "Settings apply to the next playback.";
}
function acoustic() {
  if (!catalog?.specs) return;
  const spec = catalog.specs.find(s => s.id === Number($("spec").value));
  if (!spec) return;
  knobs.spec?.set(spec.id);
  knobs.echo?.set(Number($("echo").value));
  $("echoValue").textContent = $("echo").value + " / 127";
  $("rate").textContent = (spec.rate / 1000) + " kHz";
  acousticHint();
}
function initKnobs() {
  knobs.spec = SfxWorkspace.createKnob($("specKnob"),{
    max:17,initial:0,ticks:18,display:value=>({label:catalog.specs.find(s=>s.id===value)?.name||"Spec "+value}),
    onChange:value=>{$("spec").value=String(value);acoustic();}
  });
  knobs.echo = SfxWorkspace.createKnob($("echoKnob"),{
    max:127,initial:0,ticks:13,display:value=>({label:value+" / 127"}),
    onChange:value=>{$("echo").value=String(value);acoustic();}
  });
  knobs.mix = SfxWorkspace.createKnob($("mixKnob"),{
    max:2,initial:1,ticks:3,pixels:70,display:value=>{
      const name=["Dry","Full","Wet"][value];return {center:name,label:name};
    },onChange:value=>setMix(mixModes[value])
  });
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
  acousticHint();
  inlineState();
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
  if (j.releasing || j.settings.source) { stop("Stopped"); return; }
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
  for (const button of document.querySelectorAll("[data-play-mode=gameplay]")) button.disabled = !presets.length;
  if (!presets.length && $("playMode").value === "gameplay") $("playMode").value = "vanilla";
  playbackMode();
}
function playbackMode() {
  for (const button of document.querySelectorAll("[data-play-mode]"))
    button.setAttribute("aria-pressed",String(button.dataset.playMode === $("playMode").value));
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
  const fixed = $("seedMode").value === "fixed";
  $("seedValue").readOnly = !fixed;
  $("seedLock").setAttribute("aria-pressed",String(fixed));
  $("seedLock").title = fixed ? "Unlock for a new random seed each take" : "Lock the last seed";
  $("seedLabel").textContent = fixed ? "Fixed" : "Random";
  $("seedLockPath").setAttribute("d",fixed ? "M8 11V7a4 4 0 0 1 8 0v4" : "M8 11V7a4 4 0 0 1 8 0");
}
function sfxSettings(id, libraryMode) {
  const settings = {id, spec:Number($("spec").value), echo:Number($("echo").value), mix, live:true};
  if (libraryMode && $("playMode").value === "gameplay") settings.preset = $("preset").value;
  if (libraryMode && $("playMode").value === "timed") {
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
  return settings;
}
function play() {
  if (!selected || job) return;
  const settings = sfxSettings(selected.id, true);
  if (settings) startPreview(settings, null);
}
function inlinePreview(kind, value) {
  const key = kind + ":" + value;
  if (job?.previewKey === key) { release(); return; }
  if (job) stop();
  const settings = kind === "source" ? {source:value} : sfxSettings(value, false);
  if (settings) startPreview(settings, key);
}
async function startPreview(settings, previewKey) {
  clearTake();
  const j = {request:Date.now()+"-"+(++serial)+"-"+Math.random().toString(36).slice(2),
    settings, previewKey, controller:new AbortController(), nodes:new Set(), chunks:[], frames:0, rate:0, next:0, first:0, done:false, underruns:0, releasing:false, recorded:true, releasePending:false, meterQueue:[]};
  job = j; transport(true, "Preparing sound…");
  meter?.start();
  $("clock").textContent = "0.00 s"; $("progressBar").style.width = "0%";
  try {
    if (!context) { context = new (window.AudioContext || window.webkitAudioContext)(); gain = context.createGain(); gain.connect(context.destination); volume(); }
    await context.resume();
    if (job !== j) return;
    const response = await fetch(settings.source ? "/api/source" : "/api/play", {method:"POST", headers:{"Content-Type":"application/json"},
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
    if (j.rate || !(j.settings.source ? Number.isInteger(msg.rate) && msg.rate >= 3000 && msg.rate <= 96000 : [22050,32000].includes(msg.rate)) || msg.channels !== 2) throw Error("Unexpected PCM format");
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
    // Visualize only PCM whose scheduled playback time has arrived. Keep a
    // short bounded queue even when requestAnimationFrame pauses in a hidden tab.
    while(j.meterQueue.length && j.meterQueue[0].end < context.currentTime-.15) j.meterQueue.shift();
    j.meterQueue.push(...SfxWorkspace.pcmWindows(view,frames,j.rate,j.next));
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
    if (!j.settings.source && !j.settings.preset) {
      const set = new Set([...(observed.get(j.settings.id) || []), ...msg.sources]);
      observed.set(j.settings.id, [...set]);
      indexSources(j.settings.id, msg.sources);
      const wasSilent = observedSilent.has(j.settings.id);
      if (j.silent) observedSilent.add(j.settings.id); else observedSilent.delete(j.settings.id);
      const row = $("row-" + j.settings.id);
      if (row) {
        const flag = row.querySelector(".flag");
        const sound = byId.get(j.settings.id);
        flag.textContent = scanLabel(sound);
        flag.className = "flag " + (j.silent ? "good" : ["blocked","empty"].includes(sound.status) ? "blocked" : sound.status === "unscanned" ? "" : "good");
      }
      if (scanSort && wasSilent !== j.silent) filter(true);
    }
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
    if (!j.previewKey && repeat() && !j.releasing) play();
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
  link.download = settings.source ? sourceLabel(settings.source).replace(/[^a-zA-Z0-9._-]/g,"-").replace(/\.aifc$/i,"")+"-raw.wav" : hex(settings.id)+"-spec-"+settings.spec+"-echo-"+settings.echo+"-"+settings.mix+"-seed-"+hex(settings.seed)+(settings.preset ? "-"+settings.preset : "")+".wav";
  link.click(); setTimeout(() => URL.revokeObjectURL(url), 2000);
}
$("play").onclick = play; $("stop").onclick = release;
$("playMode").onchange = playbackMode; $("preset").onchange = playbackMode;
document.querySelectorAll("[data-play-mode]").forEach(b=>b.onclick=()=>{$("playMode").value=b.dataset.playMode;playbackMode();});
playbackMode();
$("seedMode").onchange = seedMode;
$("seedLock").onclick = () => { $("seedMode").value = $("seedMode").value === "fixed" ? "random" : "fixed"; seedMode(); };
seedMode();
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

$("search").oninput = () => filter(); $("bank").onchange = () => filter();
$("search").onkeydown = e => { if (catalog && e.key === "ArrowDown") { e.preventDefault(); $("sounds").focus(); step(0); } };
$("sounds").onkeydown = e => {
  if (e.key === "ArrowUp" || e.key === "ArrowDown") { e.preventDefault(); step(e.key === "ArrowUp" ? -1 : 1); }
};
document.addEventListener("keydown", e => {
  if (e.code === "Space" && !e.repeat && !e.target.closest("input,select,button,textarea,[role=slider],[role=separator]")) {
    e.preventDefault(); if (job) release(); else play();
  }
});
window.addEventListener("pagehide", () => { if (job) kill(job); });
(async () => {
  try {
    SfxWorkspace.initLayout($("workspace"));
    meter = SfxWorkspace.createMeter(() => ({
      active:!!job, peaks:job&&context ? SfxWorkspace.audiblePeaks(job.meterQueue,context.currentTime) : [0,0]
    }));
    const response = await fetch("/api/catalog");
    if (!response.ok) throw Error(response.statusText);
    catalog = await response.json();
    for (const s of catalog.sounds) { byId.set(s.id,s); indexSources(s.id,s.sources); }
    for (const bank of new Set(catalog.sounds.map(s=>s.bank))) $("bank").add(new Option(bank, bank));
    for (const s of catalog.specs) $("spec").add(new Option(s.id + " · " + s.name,s.id));
    initKnobs(); acoustic(); select(byId.get(0x6880) || catalog.sounds[0]); filter(true);
    $("engineState").textContent = "Engine ready · " + (catalog.hasScan ? "Dry scan loaded" : "No dry scan");
  } catch (error) { $("engineState").textContent = "Engine unavailable"; transport(false, error.message); }
})();
