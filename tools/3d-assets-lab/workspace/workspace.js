/* Adapted from Hero of Blocks SFX Lab 0.6 workspace.js. */
"use strict";
const AssetsWorkspace = (() => {
  const clamp = (n, min, max) => Math.max(min, Math.min(max, n));
  const defaults = {left:.31, top:.63};
  const key = "hob.3dassetslab.workspace.v1";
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
  return {splitBounds,readShares,initLayout};
})();
if(typeof module!=="undefined")module.exports=AssetsWorkspace;

