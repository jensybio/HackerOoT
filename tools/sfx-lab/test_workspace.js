/* Dependency-free rotary, split, and PCM meter regression tests. */
"use strict";
const assert = require("node:assert/strict");
const w = require("./workspace.js");

assert.deepEqual(w.splitBounds(1000,220,310),{min:220,max:690});
assert.deepEqual(w.splitBounds(100,220,310),{min:42,max:58});
assert.deepEqual(w.readShares({getItem:()=>JSON.stringify({left:.61,top:.37})}),{left:.61,top:.37});
assert.deepEqual(w.readShares({getItem:()=>JSON.stringify({left:2,top:null})}),{left:.46,top:.52});
assert.deepEqual(w.readShares({getItem:()=>{throw Error("Storage blocked");}}),{left:.46,top:.52});
assert.equal(w.knobAngle(0,0,17),-135);
assert.equal(w.knobAngle(17,0,17),135);
assert.equal(w.knobAngle(1,0,2),0);

class Element {
  constructor(id=""){this.id=id;this.attributes={};this.handlers={};this.children=[];this.nodes={};this.style={setProperty:(name,value)=>{this.style[name]=value;}};this.classList={add(){},remove(){},toggle(){}};}
  querySelector(name){return this.nodes[name]??=new Element();}
  setAttribute(name,value){this.attributes[name]=value;}
  append(child){this.children.push(child);}
  addEventListener(name,fn){this.handlers[name]=fn;}
  focus(){}
  setPointerCapture(){}
}
const elements=new Map();
global.document={createElementNS:()=>new Element(),body:new Element(),getElementById:id=>{if(!elements.has(id))elements.set(id,new Element(id));return elements.get(id);}};
function fire(node,type,extra){node.handlers[type]({preventDefault(){},...extra});}
const spec=new Element("specKnob"), emitted=[];
const knob=w.createKnob(spec,{max:17,initial:0,ticks:18,display:value=>({label:"Spec "+value}),onChange:v=>emitted.push(v)});
assert.equal(spec.querySelector(".knob-ticks").children.length,18);
fire(spec,"keydown",{key:"End"});
assert.equal(knob.get(),17);
fire(spec,"wheel",{deltaY:-1});
assert.deepEqual(emitted,[17]); // clamped; no spurious change
fire(spec,"keydown",{key:"ArrowDown"});
assert.equal(knob.get(),16);
spec.ondblclick();
assert.equal(knob.get(),0);
fire(spec,"pointerdown",{button:0,pointerId:1,clientY:200});
fire(spec,"pointermove",{pointerId:1,clientY:130});
fire(spec,"pointerup",{pointerId:1});
assert.equal(knob.get(),9);
assert.equal(spec.attributes["aria-valuetext"],"Spec 9");
knob.set(5);assert.equal(knob.get(),5);assert.equal(emitted.at(-1),9); // silent external sync

const mix=new Element("mixKnob"), modes=[];
const mixKnob=w.createKnob(mix,{max:2,initial:1,ticks:3,pixels:70,display:v=>({label:["Dry","Full","Wet"][v]}),onChange:v=>modes.push(v)});
fire(mix,"keydown",{key:"ArrowLeft"});fire(mix,"keydown",{key:"End"});mix.ondblclick();
assert.deepEqual(modes,[0,2,1]);assert.equal(mixKnob.get(),1);
const echo=new Element("echoKnob"), echoKnob=w.createKnob(echo,{max:127,initial:0,ticks:13,display:v=>({label:String(v)}),onChange(){}});
fire(echo,"keydown",{key:"End"});assert.equal(echoKnob.get(),127);
fire(echo,"wheel",{deltaY:1});assert.equal(echoKnob.get(),126);
console.log("[PASS] Split bounds, persisted share validation, 18/128/3 discrete rotary steps, keyboard, wheel, drag, reset");

// Generated nonmusical sample values: no game assets or audio playback required.
const rate=32000, frames=1152, view=new DataView(new ArrayBuffer(frames*4));
view.setInt16(0,-32768,true);view.setInt16(2,8192,true);
view.setInt16(576*4,16384,true);view.setInt16(576*4+2,-16384,true);
const windows=w.pcmWindows(view,frames,rate,10);
assert.equal(windows.length,2);
assert.deepEqual(windows[0].peaks,[1,.25]);
assert.deepEqual(windows[1].peaks,[.5,.5]);
assert.deepEqual(w.audiblePeaks(windows,9.99),[0,0]); // never show future buffers
assert.deepEqual(w.audiblePeaks(windows,10.001),[1,.25]);
assert.deepEqual(w.audiblePeaks(windows,10.02),[1,.5]); // elapsed peak retained for one refresh
assert.deepEqual(w.audiblePeaks(windows,10.025),[.5,.5]);
assert.deepEqual(w.audiblePeaks(windows,10.5),[0,0]); // ignore stale buffered samples
assert.equal(w.dbfs(1),0);assert.ok(Math.abs(w.dbfs(.5)+6.0206)<.0001);assert.equal(w.dbfs(0),-60);
let read={active:true,peaks:[1,.25]}, callbacks=[];
global.requestAnimationFrame=fn=>{callbacks.push(fn);return callbacks.length;};
const meter=w.createMeter(()=>read);
meter.start();callbacks.shift()(100);
assert.equal(document.getElementById("meterLValue").textContent,"0.0");
assert.equal(document.getElementById("meterRValue").textContent,"-12.0");
read={active:false,peaks:[0,0]};
callbacks.shift()(200);
assert.equal(document.getElementById("meterLValue").textContent,"0.0"); // peak hold
for(let t=300;t<=4000&&callbacks.length;t+=100)callbacks.shift()(t);
assert.equal(document.getElementById("meterLValue").textContent,"−∞");
assert.equal(callbacks.length,0); // no idle RAF loop
console.log("[PASS] Native signed stereo PCM peaks, playback-time gating, dBFS, hold/decay, idle stop");
