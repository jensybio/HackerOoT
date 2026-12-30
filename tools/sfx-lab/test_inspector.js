/* Dependency-free state/DOM smoke test of actual Inspector functions.
 * Real Web Audio and browser layout require a separate browser test. */
"use strict";
const vm = require("node:vm");
const fs = require("node:fs");
const path = require("node:path");
const assert = require("node:assert/strict");
class Element {
  constructor(tag = "div") {
    this.tagName = tag; this.children = []; this.attributes = {}; this.dataset = {};
    this.style = {}; this.hidden = false; this.value = ""; this.textContent = "";
    this.classList = {add() {}};
  }
  append(...nodes) { this.children.push(...nodes); }
  replaceChildren(...nodes) { this.children = nodes; }
  setAttribute(k,v) { this.attributes[k] = v; }
  removeAttribute(k) { delete this.attributes[k]; }
  getAttribute(k) { return this.attributes[k]; }
  querySelector() { return new Element(); }
  scrollIntoView() {}
  add() {}
}
const elements = new Map(), panel = new Element();
const $ = id => { if (!elements.has(id)) elements.set(id,new Element()); return elements.get(id); };
const sandbox = {document: {getElementById:$, createElement:tag=>new Element(tag),
  querySelector:()=>panel, querySelectorAll:()=>[],addEventListener(){}},
  console, window:{addEventListener(){}}, Option:function(){}, fetch:()=>new Promise(()=>{})};
const source = fs.readFileSync(path.join(__dirname,"app.js"),"utf8");
// Run the real functions without the final asynchronous bootstrap.
vm.createContext(sandbox);
vm.runInContext(source.slice(0,source.lastIndexOf("(async () => {")),sandbox);
vm.runInContext(`
const mainSound = {id:0x6800,name:"NA_SE_VO_LI_SWORD_N",font:0,bank:"Voice",status:"natural",sources:["a","b"],presets:[],sourceEvidence:"reviewed variants"};
const otherA = {id:0x6812,name:"NA_SE_VO_OTHER_A",font:0,bank:"Voice",status:"natural",sources:["a"],presets:[]};
const otherB = {id:0x6813,name:"NA_SE_VO_OTHER_B",font:0,bank:"Voice",status:"natural",sources:["b"],presets:[]};
catalog = {sourceMeta:{a:{label:"Sample A",available:true},b:{label:"Sample B",available:true}},
  sounds:[mainSound,otherA,otherB]};
for (const sound of catalog.sounds) { byId.set(sound.id,sound); indexSources(sound.id,sound.sources); }
selected=mainSound; inspector();
`,sandbox);
assert.equal($("sharedSection").hidden,true);
assert.equal($("sources").children.length,2);
$("sources").children[0].children[0].onclick();
assert.equal($("sharedSection").hidden,false);
assert.match($("shared").children[0].children[0].textContent,/0x6812/);
assert.equal($("shared").children.length,1);
$("sources").children[1].children[0].onclick();
assert.match($("shared").children[0].children[0].textContent,/0x6813/);
$("shared").children[0].children[0].onclick();
assert.equal($("relatedHeader").hidden,false);
assert.equal($("sharedSection").hidden,true);
assert.equal($("sources").children.length,1);
assert.equal(vm.runInContext("selected.id",sandbox),0x6800);
$("inspectorBack").onclick();
assert.equal($("relatedHeader").hidden,true);
assert.match($("shared").children[0].children[0].textContent,/0x6813/);
assert.equal(vm.runInContext("selectedSource",sandbox),"b");
vm.runInContext(`
let called;
startPreview = (settings, key) => { called = {settings,key}; };
$("seedMode").value = "fixed"; $("seedValue").value = "1";
$("spec").value="0"; $("echo").value="0";
$("playMode").value="gameplay"; $("preset").value="adult-run";
`,sandbox);
$("shared").children[0].children[1].onclick();
assert.equal(vm.runInContext("called.settings.id",sandbox),0x6813);
assert.equal(vm.runInContext("called.settings.preset",sandbox),undefined);
assert.equal(vm.runInContext("selected.id",sandbox),0x6800);
$("sources").children[0].children[1].onclick();
assert.equal(vm.runInContext("called.settings.source",sandbox),"a");
assert.equal(vm.runInContext("called.key",sandbox),"source:a");
// Default index remains a union; gameplay observation cannot pollute it.
vm.runInContext(`
inspector(); message({settings:{id:0x6800,preset:"adult-run"},rate:32000,frames:1,recorded:false},
  {type:"done",frames:1,sources:["gear"],stop:null});
`,sandbox);
assert.equal(vm.runInContext('reverse.has("gear")',sandbox),false);
assert.equal($("sources").children.length,2);
vm.runInContext(`message({settings:{id:0x6800},rate:32000,frames:1,recorded:false},
  {type:"done",frames:1,sources:["a"],stop:null});`,sandbox);
assert.equal($("sources").children.length,2);
console.log("[PASS] Source-specific Shared With, subview/Back, independent inline target, raw source, no gameplay pollution");

// Tab switching preserves Source Inspector selection, including related view.
$("sequenceTab").onclick();
assert.equal($("sourceView").hidden,true);
assert.equal($("sequenceView").hidden,false);
assert.match($("sequenceTarget").textContent,/0x6800/);
$("sourceTab").onclick();
assert.equal($("sourceView").hidden,false);
assert.equal(vm.runInContext("selectedSource",sandbox),"b");
$("shared").children[0].children[0].onclick();
$("sequenceTab").onclick();
assert.match($("sequenceTarget").textContent,/0x6813/);
assert.equal(vm.runInContext("selected.id",sandbox),0x6800);
$("inspectorBack").onclick();
assert.match($("sequenceTarget").textContent,/0x6800/);
assert.equal(vm.runInContext("selectedSource",sandbox),"b");
console.log("[PASS] Sequence tab context, related navigation, Source selection preserved");

// New controls still produce the old request contract and do not mutate a take.
vm.runInContext(`
catalog.specs=[{id:0,name:"Default",rate:32000},{id:16,name:"Low Fidelity",rate:22050}];
$("spec").value="16"; $("echo").value="127"; $("playMode").value="timed"; $("duration").value="2.5";
$("seedMode").value="fixed"; $("seedValue").value="0x1234"; setMix("wet"); acoustic();
const captured = sfxSettings(0x6800,true);
setMix("full"); $("echo").value="0"; acoustic();
`,sandbox);
assert.equal(vm.runInContext("captured.mix",sandbox),"wet");
assert.equal(vm.runInContext("captured.echo",sandbox),127);
assert.equal(vm.runInContext("captured.spec",sandbox),16);
assert.equal(vm.runInContext("captured.seed",sandbox),0x1234);
assert.equal(vm.runInContext("captured.stop",sandbox),2.5);
assert.equal($("rate").textContent,"22.05 kHz");
$("seedLock").onclick();assert.equal($("seedValue").readOnly,true);
$("seedLock").onclick();assert.equal($("seedValue").readOnly,false);
console.log("[PASS] Acoustic snapshot, native spec rate, timed playback and seed lock");
