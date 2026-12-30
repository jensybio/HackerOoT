/* Workspace, stepped rotary controls and pre-master PCM metering.
 * No native engine changes, and no UI framework dependency. */
"use strict";
const SfxWorkspace = (() => {
  const clamp = (n, min, max) => Math.max(min, Math.min(max, n));
  const defaults = {left:.46, top:.52};
  const key = "hob.sfxlab.workspace.v1";
  function splitBounds(size, first, second) {
    const min = Math.min(first, size * .42);
    return {min, max:Math.max(min, size - Math.min(second, size * .42))};
  }
  function readShares(storage) {
    try {
      const raw = JSON.parse(storage.getItem(key));
      return {
        left:Number.isFinite(raw?.left) && raw.left >= 0 && raw.left <= 1 ? raw.left : defaults.left,
        top:Number.isFinite(raw?.top) && raw.top >= 0 && raw.top <= 1 ? raw.top : defaults.top
      };
    } catch { return {...defaults}; }
  }
  function initLayout(root) {
    let storage;
    try { storage = localStorage; } catch {}
    let shares = readShares(storage), maximized = "";
    const axes = [
      {key:"left",node:document.getElementById("columnSplitter"),size:()=>root.clientWidth-8,
       coord:e=>e.clientX,origin:()=>root.getBoundingClientRect().left,
       start:()=>document.getElementById("columnSplitter").getBoundingClientRect().left,
       first:220,second:310,minus:"ArrowLeft",plus:"ArrowRight",prop:"--left-width"},
      {key:"top",node:document.getElementById("rowSplitter"),size:()=>root.clientHeight-8,
       coord:e=>e.clientY,origin:()=>root.getBoundingClientRect().top,
       start:()=>document.getElementById("rowSplitter").getBoundingClientRect().top,
       first:195,second:155,minus:"ArrowUp",plus:"ArrowDown",prop:"--top-height"}
    ];
    const persist = () => { try { storage.setItem(key,JSON.stringify(shares)); } catch {} };
    function bounds(a) {
      const size = Math.max(0,a.size());
      return {size,...splitBounds(size,a.first,a.second)};
    }
    function layout() {
      if (maximized) return;
      for (const a of axes) {
        const {size,min,max} = bounds(a), pixels = clamp(size*shares[a.key],min,max);
        root.style.setProperty(a.prop,pixels+"px");
        a.node.setAttribute("aria-valuemin",String(size?Math.round(min/size*100):0));
        a.node.setAttribute("aria-valuemax",String(size?Math.round(max/size*100):100));
        a.node.setAttribute("aria-valuenow",String(size?Math.round(pixels/size*100):0));
      }
    }
    function update(a, pixels) {
      const {size,min,max}=bounds(a);
      if (size) shares[a.key]=clamp(pixels,min,max)/size;
      layout();
    }
    for (const a of axes) {
      let pointer=null, offset=0;
      a.node.addEventListener("pointerdown",e=>{
        if (e.button!==0 || pointer!==null) return;
        pointer=e.pointerId; offset=a.coord(e)-a.start();
        a.node.setPointerCapture(pointer);
        a.node.classList.add("dragging"); document.body.classList.add("resizing");
      });
      a.node.addEventListener("pointermove",e=>{
        if (pointer===e.pointerId) update(a,a.coord(e)-a.origin()-offset);
      });
      function end(e) {
        if (pointer!==e.pointerId) return;
        pointer=null; a.node.classList.remove("dragging"); document.body.classList.remove("resizing"); persist();
      }
      for (const type of ["pointerup","pointercancel","lostpointercapture"]) a.node.addEventListener(type,end);
      a.node.addEventListener("keydown",e=>{
        const {size,min,max}=bounds(a), current=clamp(size*shares[a.key],min,max), step=e.shiftKey?40:10;
        if (e.key===a.minus) update(a,current-step);
        else if (e.key===a.plus) update(a,current+step);
        else if (e.key==="Home") update(a,min);
        else if (e.key==="End") update(a,max);
        else return;
        e.preventDefault(); persist();
      });
      a.node.ondblclick=()=>{shares[a.key]=defaults[a.key];persist();layout();};
    }
    const buttons=[...root.querySelectorAll(".maximize")];
    function maximize(target) {
      maximized = maximized === target ? "" : target;
      if (maximized) root.dataset.maximized=maximized; else delete root.dataset.maximized;
      for (const button of buttons) {
        const active=button.dataset.panel===maximized;
        button.setAttribute("aria-pressed",String(active));
        button.title=(active?"Restore ":"Maximize ")+button.dataset.panel;button.setAttribute("aria-label",button.title);
        button.querySelector("path").setAttribute("d",active?"M3 9h6V3m12 6h-6V3M9 21v-6H3m12 6v-6h6":"M9 3H3v6m12-6h6v6M3 15v6h6m12-6v6h-6");
      }
      layout();
    }
    for (const button of buttons) button.onclick=()=>maximize(button.dataset.panel);
    for (const heading of root.querySelectorAll("[data-maximize]")) heading.ondblclick=e=>{
      if (!e.target.closest("button,input,select")) maximize(heading.dataset.maximize);
    };
    document.getElementById("resetWorkspace").onclick=()=>{
      shares={...defaults};persist();if(maximized)maximize(maximized);else layout();
    };
    document.addEventListener("keydown",e=>{
      if(e.key==="Escape"&&maximized)maximize(maximized);
    });
    new ResizeObserver(layout).observe(root);layout();
  }
  function knobAngle(value,min,max) { return -135+270*(clamp(value,min,max)-min)/(max-min); }
  function createKnob(node,{min=0,max,initial,defaultValue=initial,ticks=max-min+1,pixels=140,display,onChange}) {
    let value=initial, drag=null;
    const marks=node.querySelector(".knob-ticks"), pointer=node.querySelector(".knob-pointer"), number=node.querySelector(".knob-number");
    for(let i=0;i<ticks;i++){
      const tick=document.createElementNS("http://www.w3.org/2000/svg","line");
      tick.setAttribute("x1","56");tick.setAttribute("x2","56");tick.setAttribute("y1","8");tick.setAttribute("y2","13");
      tick.setAttribute("transform",`rotate(${-135+270*i/(ticks-1)} 56 56)`);marks.append(tick);
    }
    function render() {
      const text=display(value);
      pointer.setAttribute("transform",`rotate(${knobAngle(value,min,max)} 56 56)`);
      number.textContent=text.center??String(value);
      node.setAttribute("aria-valuenow",String(value));node.setAttribute("aria-valuetext",text.label);
      document.getElementById(node.id.replace("Knob","Value")).textContent=text.label;
    }
    function set(next,notify=false) {
      const previous=value;value=clamp(Math.round(next),min,max);render();
      if(notify&&previous!==value)onChange(value);
    }
    node.addEventListener("pointerdown",e=>{
      if(e.button!==0||drag)return;
      node.focus({preventScroll:true});drag={id:e.pointerId,y:e.clientY,value};
      node.setPointerCapture(e.pointerId);document.body.classList.add("knob-dragging");
    });
    node.addEventListener("pointermove",e=>{
      if(drag?.id===e.pointerId) set(drag.value+(drag.y-e.clientY)*(max-min)/pixels,true);
    });
    function end(e){if(drag?.id===e.pointerId){drag=null;document.body.classList.remove("knob-dragging");}}
    for(const type of ["pointerup","pointercancel","lostpointercapture"])node.addEventListener(type,end);
    node.addEventListener("wheel",e=>{
      if(!e.deltaY)return;e.preventDefault();set(value+(e.deltaY<0?1:-1),true);
    },{passive:false});
    node.addEventListener("keydown",e=>{
      let next=value;
      if(["ArrowUp","ArrowRight"].includes(e.key))next++;
      else if(["ArrowDown","ArrowLeft"].includes(e.key))next--;
      else if(e.key==="PageUp")next+=Math.max(1,Math.round((max-min)/10));
      else if(e.key==="PageDown")next-=Math.max(1,Math.round((max-min)/10));
      else if(e.key==="Home")next=min;
      else if(e.key==="End")next=max;
      else return;
      e.preventDefault();set(next,true);
    });
    node.ondblclick=()=>set(defaultValue,true);
    set(initial);return {set,get:()=>value};
  }

  // Read signed 16-bit stereo PCM, not master-gain-scaled browser samples.
  // Time each window against the actual Web Audio buffer start.
  function pcmWindows(view,frames,rate,start) {
    const result=[], stride=Math.max(1,Math.round(rate*.018));
    for(let offset=0;offset<frames;offset+=stride){
      const end=Math.min(frames,offset+stride), peaks=[0,0];
      for(let i=offset;i<end;i++)for(let c=0;c<2;c++)peaks[c]=Math.max(peaks[c],Math.abs(view.getInt16(i*4+c*2,true))/32768);
      result.push({start:start+offset/rate,end:start+end/rate,peaks});
    }
    return result;
  }
  function audiblePeaks(queue,now) {
    const peaks=[0,0];
    const merge=w=>{for(let c=0;c<2;c++)peaks[c]=Math.max(peaks[c],w.peaks[c]);};
    while(queue.length&&queue[0].end<=now){
      const sample=queue.shift();
      if(sample.end>=now-.12)merge(sample);
    }
    if(queue.length&&queue[0].start<=now)merge(queue[0]);
    return peaks;
  }
  const dbfs=peak=>peak>0?Math.max(-60,Math.min(0,20*Math.log10(peak))):-60;
  function createMeter(read) {
    const tracks=["L","R"].map(c=>document.getElementById("meter"+c));
    const outputs=["L","R"].map(c=>document.getElementById("meter"+c+"Value"));
    const levels=[-60,-60], holds=[-60,-60], deadlines=[0,0];
    let frame=0,last=0;
    function draw(){
      for(let c=0;c<2;c++){
        tracks[c].style.setProperty("--level",(levels[c]+60)/60*100+"%");
        tracks[c].style.setProperty("--peak",(holds[c]+60)/60*100+"%");
        tracks[c].classList.toggle("active",holds[c]>-60);
        outputs[c].textContent=holds[c]<=-60?"−∞":holds[c].toFixed(1);
      }
    }
    function update(now){
      frame=0;
      const dt=last?Math.min(.25,(now-last)/1000):0;last=now;
      const {active,peaks}=read();
      for(let c=0;c<2;c++){
        const level=dbfs(peaks[c]);
        levels[c]=Math.max(level,levels[c]-48*dt);
        if(level> -60&&level>=holds[c]){holds[c]=level;deadlines[c]=now+550;}
        else if(now>deadlines[c])holds[c]=Math.max(level,holds[c]-32*dt);
        holds[c]=Math.max(-60,holds[c]);levels[c]=Math.max(-60,levels[c]);
      }
      draw();
      if(active||levels.some(n=>n> -60)||holds.some(n=>n> -60))frame=requestAnimationFrame(update);
      else last=0;
    }
    return {start(){
      levels.fill(-60);holds.fill(-60);deadlines.fill(0);last=0;draw();
      if(!frame)frame=requestAnimationFrame(update);
    }};
  }
  return {splitBounds,readShares,knobAngle,createKnob,initLayout,pcmWindows,audiblePeaks,dbfs,createMeter};
})();
if(typeof module!=="undefined")module.exports=SfxWorkspace;
