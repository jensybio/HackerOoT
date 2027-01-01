// Browser input adapter for the pinned Three.js r180 OrbitControls.
// A WheelEvent has no reliable device ID. Keep the guess isolated here
// and offer an explicit override for devices/browsers with ambiguous deltas.
export function wheelAction(event, mode='auto') {
  if (event.ctrlKey) return 'pinch';
  if (mode!=='auto') return mode==='trackpad'?'orbit':'zoom';
  const y=Math.abs(event.deltaY);
  const discrete=event.deltaMode!==0 ||
    (!event.deltaX && y>0 && [100,120].some(step=>y%step===0));
  return discrete?'zoom':'orbit';
}

export class Navigation {
  constructor(node, controls, onOrbit) {
    this.node=node;
    this.controls=controls;
    this.onOrbit=onOrbit;
    this.mode='auto';
    this.drag=null;
    this.gestureScale=null;
    this.nativeActive=false;
    controls.addEventListener('start',()=>{this.nativeActive=true;});
    controls.addEventListener('end',()=>{this.nativeActive=false;});
    // Intercept before OrbitControls' wheel handler. Native pointer controls
    // are untouched (left/right/middle mouse and touchscreen gestures).
    node.addEventListener('wheel',e=>this.wheel(e),{capture:true,passive:false});
    for(const type of ['gesturestart','gesturechange','gestureend'])
      node.addEventListener(type,e=>this.gesture(e),{capture:true,passive:false});
    window.addEventListener('blur',()=>{
      this.gestureScale=null;
      if(this.drag)this.end({pointerId:this.drag.id});
    });
    // Lock can arrive after a short click, and releases pointer capture.
    const handles=new Set();
    document.addEventListener('pointerlockchange',()=>{
      const locked=document.pointerLockElement;
      if(handles.has(locked)){
        if(this.drag?.button===locked)this.drag.locked=true;
        else document.exitPointerLock();
      }else if(this.drag?.locked)this.end({pointerId:this.drag.id});
    });
    document.addEventListener('mousemove',e=>{
      const d=this.drag;
      if(d && document.pointerLockElement===d.button)this.delta(d,e.movementX,e.movementY);
    });
    document.addEventListener('mouseup',e=>{
      if(this.drag && e.button===0)this.end({pointerId:this.drag.id});
    });
    for(const [id,kind] of [['panHandle','pan'],['zoomHandle','zoom']]){
      const button=node.querySelector('#'+id);
      handles.add(button);
      button.addEventListener('pointerdown',e=>this.start(e,button,kind));
      button.addEventListener('pointermove',e=>this.move(e));
      for(const type of ['pointerup','pointercancel','lostpointercapture'])
        button.addEventListener(type,e=>this.end(e));
      button.addEventListener('keydown',e=>this.key(e,kind));
    }
  }
  get available(){return this.controls.enabled&&!this.nativeActive&&!this.drag&&this.node.clientHeight>0;}
  // Use r180's existing camera math, limits and damping rather than
  // implementing a competing camera controller. Underscore methods are
  // version-specific: re-run navigation tests when changing Three.js.
  orbit(dx,dy){
    const scale=Math.PI/Math.max(1,this.node.clientHeight)*this.controls.rotateSpeed;
    this.controls._rotateLeft(dx*scale);
    this.controls._rotateUp(dy*scale);
    this.controls.update();
    this.onOrbit?.();
  }
  pan(dx,dy){
    this.controls._pan(dx*this.controls.panSpeed,dy*this.controls.panSpeed);
    this.controls.update();
  }
  zoom(delta){
    const scale=this.controls._getZoomScale(Math.min(1000,Math.abs(delta)));
    if(delta<0)this.controls._dollyIn(scale);
    else if(delta>0)this.controls._dollyOut(scale);
    this.controls.update();
  }
  wheel(e){
    e.preventDefault();
    e.stopPropagation();
    if(!this.available||this.gestureScale!==null)return;
    const action=wheelAction(e,this.mode);
    const unit=e.deltaMode===1?16:e.deltaMode===2?100:1;
    if(action==='orbit'&&this.controls.enableRotate)
      this.orbit(-e.deltaX*unit,-e.deltaY*unit);
    else if(action!=='orbit'&&this.controls.enableZoom)
      this.zoom(e.deltaY*unit*(action==='pinch'?10:1));
  }
  gesture(e){
    // Safari can expose native pinch as scale-based GestureEvents.
    e.preventDefault();e.stopPropagation();
    if(e.type==='gestureend'){this.gestureScale=null;return;}
    if(!this.available||!this.controls.enableZoom){this.gestureScale=null;return;}
    if(e.type==='gesturestart'){this.gestureScale=1;return;}
    if(this.gestureScale!==null&&Number.isFinite(e.scale)&&e.scale>0){
      const ratio=e.scale/this.gestureScale;
      this.gestureScale=e.scale;
      // Convert multiplicative pinch scale to the existing dolly curve.
      this.zoom(-Math.log(ratio)*100/-Math.log(.95));
    }
  }
  start(e,button,kind){
    if(e.button!==0||!this.available||button.disabled)return;
    e.preventDefault();
    button.focus({preventScroll:true});
    button.setPointerCapture(e.pointerId);
    this.drag={id:e.pointerId,x:e.clientX,y:e.clientY,button,kind};
    button.classList.add('dragging');
    if(e.pointerType==='mouse' && button.requestPointerLock){
      // Keep ordinary captured dragging when the browser denies the request.
      try{button.requestPointerLock()?.catch(()=>{});}catch{}
    }
  }
  move(e){
    const d=this.drag;
    if(!d||e.pointerId!==d.id)return;
    if(document.pointerLockElement===d.button)return;
    const dx=e.clientX-d.x,dy=e.clientY-d.y;
    d.x=e.clientX;d.y=e.clientY;
    this.delta(d,dx,dy);
  }
  delta(d,dx,dy){
    if(d.kind==='pan')this.pan(dx,dy);
    else this.zoom(dy*4);
  }
  end(e){
    const d=this.drag;
    if(!d||e.pointerId!==d.id)return;
    if(e.type==='lostpointercapture' && document.pointerLockElement===d.button)return;
    this.drag=null;
    if(document.pointerLockElement===d.button)document.exitPointerLock();
    d.button.classList.remove('dragging');
    if(d.button.hasPointerCapture(d.id))d.button.releasePointerCapture(d.id);
  }
  key(e,kind){
    const delta={ArrowUp:[0,-12],ArrowDown:[0,12],ArrowLeft:[-12,0],ArrowRight:[12,0]}[e.key];
    if(!delta||!this.available)return;
    e.preventDefault();
    if(kind==='pan')this.pan(...delta);
    else this.zoom((delta[1]||delta[0])*4);
  }
}
