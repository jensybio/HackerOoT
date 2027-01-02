// Exercise the real preview load path with synthetic scenes, without WebGL.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
const root=new URL('../',import.meta.url);
const read=file=>readFileSync(new URL(file,root),'utf8');
const {three}=JSON.parse(read('dependencies.json'));
const THREE=await import(new URL('dependencies/three-'+three.version+'/build/three.module.js',root));
const source=file=>read(file).replace(/^import .*$/gm,'').replace(/^export /gm,'');
const Preview=new Function('THREE', 'const {AnimationMixer,LoopOnce}=THREE;'+source('workspace/playback.js')+
  source('workspace/preview.js')+';return Preview;')(THREE);
const sceneFor=size=>{
  const scene=new THREE.Mesh(new THREE.BoxGeometry(size,size,size),new THREE.MeshBasicMaterial());
  const clip=(name,x,n)=>new THREE.AnimationClip(name,-1,[
    new THREE.NumberKeyframeTrack('.position[x]',[0,n/30],[x,x+1])]);
  return {scene,animations:[clip('Attack',2,7),clip('Idle',1,30)],parser:{json:{}}};
};
const metadata={fps:30,playback_fps:20,clips:[{name:'Idle'},{name:'Attack'}]};
for(const ortho of [false,true]){
  const p=Object.assign(Object.create(Preview.prototype),{
    serial:0,scene:new THREE.Scene(),node:{clientWidth:800,clientHeight:600},
    renderer:{setSize(){}},controls:{target:new THREE.Vector3(),update(){}},
    camera:new THREE.PerspectiveCamera(42,1,.01,1000),sourceMaterials:new WeakMap(),
    rig:{bind(){}},loader:{loadAsync:async size=>sceneFor(size)}
  });
  const load=size=>p.load(size,metadata,{loop:true,autoplay:false});
  p.initStage();
  const {grid,axes}=p;
  p.showGrid(false);
  p.showAxes(false);
  await load(1);
  assert.equal(p.scaleMode,'relative');
  p.project(ortho);
  p.controls.target.set(2,3,4);
  p.camera.position.set(6,7,9);
  p.camera.lookAt(p.controls.target);
  p.camera.zoom=2;
  const snapshot=()=>[...p.controls.target,...p.camera.position,...p.camera.quaternion,p.camera.zoom,p.orthoSpan];
  const before=snapshot();
  const close=(a,b)=>assert.ok(Math.abs(a-b)<1e-6, a+' vs '+b);
  for(const size of [1000,.1,10]){
    await load(size);
    assert.deepEqual(snapshot(),before);
    assert.equal(p.grid,grid);
    assert.equal(p.axes,axes);
    for(const helper of [grid,axes]){
      assert.equal(helper.visible,false);
      assert.equal(helper.position.length(),0);
    }
    assert.equal(p.stage.children.length,1);
    close(p.radius,1);
    close(p.box.min.y,0);
    close(p.center.x,0);
    close(p.center.z,0);
    const transform=p.stage.matrix.clone();
    assert.equal(p.playback.playing,false);
    assert.equal(p.playback.count,31);
    assert.equal(p.model.position.x,1);
    p.playback.select(1,false);
    assert.equal(p.playback.count,8);
    assert.equal(p.model.position.x,2);
    p.playback.seek(7);
    p.updateBounds();
    close(p.center.x,2*p.relativeScale);
    assert.ok(p.stage.matrix.equals(transform));
    p.setScaleMode('absolute');
    close(p.center.x,2);
    close(p.box.max.y,size);
    assert.equal(p.playback.frame,7);
    assert.deepEqual(snapshot(),before);
    await load(size);
    assert.equal(p.scaleMode,'absolute');
    close(p.box.max.y,size);
    p.setScaleMode('relative');
    assert.ok(p.stage.matrix.equals(transform));
    assert.deepEqual(snapshot(),before);
    p.playback.select(1,false);
  }
  p.frame();
  close(p.controls.target.x,p.relativeScale);
  close(p.radius,1);
  assert.equal(p.grid,grid);
  p.showGrid(true);
  p.showAxes(true);
  assert.ok(grid.visible && axes.visible);

  // The skeleton overlay and animated vertices must share a transform.
  const scene=new THREE.Group(), bone=new THREE.Bone();
  const geometry=new THREE.BoxGeometry(2,4,2);
  const count=geometry.attributes.position.count;
  geometry.setAttribute('skinIndex',new THREE.Uint16BufferAttribute(new Uint16Array(count*4),4));
  const weights=new Float32Array(count*4);
  for(let i=0;i<count;i++)weights[4*i]=1;
  geometry.setAttribute('skinWeight',new THREE.Float32BufferAttribute(weights,4));
  const mesh=new THREE.SkinnedMesh(geometry,new THREE.MeshBasicMaterial());
  scene.add(mesh,bone);
  mesh.bind(new THREE.Skeleton([bone]));
  p.loader.loadAsync=async()=>({scene,animations:[],parser:{json:{}}});
  await p.load('rig',null,{loop:false,autoplay:false});
  bone.position.y=1;
  for(const mode of ['relative','absolute','relative']){
    p.setScaleMode(mode);
    const scale=mode==='relative'?2/Math.sqrt(24):1;
    close(p.box.min.y,scale);
    close(p.box.max.y,5*scale);
    close(bone.getWorldPosition(new THREE.Vector3()).y,p.center.y);
    assert.equal(bone.position.y,1);
    assert.equal(p.grid,grid);
  }
  assert.notDeepEqual(snapshot(),before);
  const SkeletonView=new Function('THREE','const {Vector3,MathUtils}=THREE;'+source('workspace/skeleton.js')+
    ';return SkeletonView;')(THREE);
  p.rig=Object.assign(Object.create(SkeletonView.prototype),{canvas:{},mode:'only'});
  const camera=snapshot();
  p.loader.loadAsync=async()=>({...sceneFor(3),animations:[]});
  await p.load('static',null,{loop:true,autoplay:true});
  assert.equal(p.model.visible,true);
  assert.equal(p.rig.mode,'off');
  assert.equal(p.rig.joints.length,0);
  assert.equal(p.playback.count,0);
  assert.equal(p.playback.playing,false);
  assert.deepEqual(snapshot(),camera);
  p.loader.loadAsync=async size=>sceneFor(size);
  await load(1);
  assert.equal(p.playback.count,31);
  assert.deepEqual(snapshot(),camera);
}
console.log('Grid, scale, rig alignment, shared camera and animation checks passed');

// Exercise the actual Three shader chunks and the shared Unlit switch.
const applyTile=new Function('THREE',source('workspace/preview.js')+';return applyTile;')(THREE);
const axis={size:32,scale:2500/65536,origin:0,extent:31,clamp:true,period:32};
const keys=new Set();
for(const settings of [{},{combine:'gloss',mapping:'linear'},{combine:'ramp',mapping:'sphere'},{combine:'ramp'}]){
  const m=new THREE.MeshStandardMaterial({map:new THREE.Texture()});
  const toggle={value:false};
  applyTile(m,[axis,axis],{...settings,primitive:[1,1,1],environment:[0,.1,.2],lod:128/255},toggle);
  const shader={...THREE.ShaderLib.standard,uniforms:{}};
  m.onBeforeCompile(shader);
  keys.add(m.customProgramCacheKey());
  assert.equal(shader.uniforms.labUnlit,toggle);
  assert.equal(shader.vertexShader.includes('acos(n)'),settings.mapping==='linear');
  assert.equal(shader.fragmentShader.includes('labProjected * 1024.0'),!!settings.mapping);
  if(settings.mapping)assert.ok(shader.fragmentShader.indexOf('varying vec2 labProjected;') <
    shader.fragmentShader.indexOf('vec2 labUV('));
  assert.equal(shader.fragmentShader.includes('sRGBTransferOETF(sampledDiffuseColor)'),!!settings.combine);
  assert.equal(shader.fragmentShader.includes('* labLod + texel'),settings.combine==='gloss');
  const model=new THREE.Mesh(new THREE.BoxGeometry(),m);
  const preview=Object.assign(Object.create(Preview.prototype),{model,hasMaterials:true,unlit:toggle,
    sourceMaterials:new WeakMap([[model,m]]),clayMaterial:new THREE.MeshStandardMaterial()});
  preview.shading('solid');
  preview.shading('unlit');
  assert.equal(model.material,m);
  assert.equal(toggle.value,true);
  preview.shading('textured');
  assert.equal(toggle.value,false);
}
assert.equal(keys.size,4);
console.log('Tile, generated UV, color combiner and Unlit checks passed');

const bindBooks=new Function('THREE',source('workspace/preview.js')+';return bindFlipbooks;')(THREE);
{
  const open={width:32,height:32}, closed={width:32,height:32};
  const shared=new THREE.Texture(open);
  shared.flipY=false;
  shared.wrapS=THREE.MirroredRepeatWrapping;
  shared.colorSpace=THREE.SRGBColorSpace;
  const mats=['right','left','mouth','unrelated'].map(name=>new THREE.MeshStandardMaterial({name,map:shared}));
  const channels=mats.slice(0,3).map((mat,i)=>({
    materials:[mat.name],kind:i===2?'mouth':'eye',segment:i+8,
    frames:[{symbol:'open'},{symbol:i===2?'happy':'shut'},{symbol:'bad'}]
  }));
  let decoded=0;
  const books=await bindBooks({channels,images:{shut:'s',happy:'h'}},mats,async png=>{
    decoded++;
    if(!png)throw Error('Missing');
    return closed;
  });
  assert.equal(books.warnings.length,3);
  assert.equal(decoded,3);
  assert.ok(books.linked);
  books.select(books.channels[0],1);
  assert.equal(mats[0].map.image,closed);
  assert.equal(mats[1].map.image,closed);
  assert.equal(shared.image,open);
  assert.equal(mats[0].map.wrapS,shared.wrapS);
  assert.equal(mats[0].map.flipY,false);
  assert.equal(mats[0].map.colorSpace,shared.colorSpace);
  assert.equal(mats[2].map,shared);
  assert.equal(mats[3].map,shared);
  books.link(false);
  books.select(books.channels[1],0);
  assert.equal(mats[0].map.image,closed);
  assert.equal(mats[1].map.image,open);
  books.link(true);
  assert.equal(mats[1].map.image,closed);
  books.select(books.channels[2],1);
  assert.equal(mats[2].map.image,closed);
  books.reset();
  assert.ok(mats.every(m=>m.map===shared));
  // Drive the Inspector handlers without requiring a GPU or browser.
  const element=()=>({children:[],append(...items){this.children.push(...items);},
    replaceChildren(){this.children=[];},add(item){this.append(item);}});
  const ui={dynamicTextures:element(),textureControls:element()};
  const inspect=new Function('preview','displayed','$','document','Option',
    read('workspace/app.js').slice(read('workspace/app.js').indexOf('function textureInspector('))+
    ';return textureInspector;')({flipbooks:books},{asset:{skeleton:'gChildZeldaSkel'}},
      id=>ui[id],{createElement:element},function(label,value){Object.assign(this,{label,value});});
  inspect(true);
  const [right,left,mouth,footer]=ui.textureControls.children;
  assert.ok(left.hidden);
  const checkbox=footer.children[0].children[0];
  checkbox.checked=false;
  checkbox.onchange();
  assert.ok(!left.hidden);
  assert.equal(left.children[0].textContent,'Left eye');
  left.children[1].value='1';
  left.children[1].onchange();
  assert.equal(mats[1].map.image,closed);
  assert.equal(mats[0].map.image,open);
  footer.children[1].onclick();
  assert.ok(left.hidden && checkbox.checked);
  assert.equal(mouth.children[1].value,'0');
  assert.equal(right.children[1].value,'0');
  books.select(books.channels[0],1);
  let disposed=0;
  mats[0].map.addEventListener('dispose',()=>disposed++);
  books.dispose();
  assert.equal(disposed,1);
  assert.ok(mats.every(m=>m.map===shared));
}
console.log('Flipbook decoding, independent maps, linked eyes, reset and disposal passed');

{
  const eyeSymbols=['gChildZeldaEyeOpenTex','gChildZeldaEyeBlinkTex','gChildZeldaEyeShutTex'];
  const mats=['right','left'].map(name=>new THREE.MeshStandardMaterial({name,map:new THREE.Texture({width:32,height:32})}));
  const channels=mats.map((m,i)=>({kind:'eye',segment:8+i,materials:[m.name],
    frames:eyeSymbols.map(symbol=>({symbol}))}));
  const books=await bindBooks({channels,images:{}},mats,async()=>({width:32,height:32}));
  const [a,b]=books.channels;
  books.tick(0);books.tick(3000);
  assert.equal(a.index,2);assert.equal(b.index,2);
  books.link(false);
  books.select(a,0);
  books.tick(3050);
  assert.equal(a.index,0);assert.equal(b.index,1);
  books.select(a,-1);
  assert.equal(a.index,1);
  books.tick(3100);
  assert.equal(a.index,0);
  books.reset();
  assert.ok(a.auto && b.auto && books.linked);
}
{
  const app=read('workspace/app.js');
  const picker=new Function('Option',app.slice(app.indexOf('function clipOptions'),app.indexOf('function showTextures'))+
    ';return clipOptions;')(function(text,value){Object.assign(this,{text,value});});
  const clips=[{symbol:'laugh',actor_indices:[28]},{symbol:'stand',actor_indices:[0,33]},{symbol:'extra'}];
  assert.deepEqual(picker(clips,{clips}).map(({option:o})=>[o.text,o.value]),
    [['0 – stand','1'],['28 – laugh','0'],['33 – stand','1'],['extra','2']]);
}
console.log('Auto blink, manual overrides and animation slots passed');
{
  const events=()=>({listeners:{},addEventListener(key,fn){this.listeners[key]=fn;}});
  const doc=events(), win=events();
  doc.exitPointerLock=()=>{doc.pointerLockElement=null;};
  const button=()=>Object.assign(events(),{
    classList:{add(){},remove(){}},focus(){},setPointerCapture(){},hasPointerCapture(){return false;}
  });
  const pan=button(),zoom=button();
  const Navigation=new Function('document','window',source('workspace/navigation.js')+';return Navigation;')(doc,win);
  const nav=new Navigation(Object.assign(events(),{clientHeight:100,querySelector:id=>id==='#panHandle'?pan:zoom}),
    Object.assign(events(),{enabled:true}));
  const deltas=[];
  nav.pan=(x,y)=>deltas.push([x,y]);
  nav.zoom=y=>deltas.push(y);
  const down={button:0,pointerId:1,pointerType:'mouse',clientX:50,clientY:100,preventDefault(){}};
  pan.requestPointerLock=()=>{doc.pointerLockElement=pan;};
  pan.listeners.pointerdown(down);
  doc.listeners.pointerlockchange();
  pan.listeners.lostpointercapture({type:'lostpointercapture',pointerId:1});
  doc.listeners.mousemove({movementX:10,movementY:-110});
  doc.listeners.mouseup({button:0});
  assert.equal(doc.pointerLockElement,null);
  zoom.requestPointerLock=()=>Promise.reject(Error('Denied'));
  zoom.listeners.pointerdown(down);
  zoom.listeners.pointermove({...down,clientY:90});
  win.listeners.blur();
  assert.equal(nav.drag,null);
  assert.deepEqual(deltas,[[10,-110],-40]);
}
console.log('Pointer lock and bounded fallback passed');
{
  const app=read('workspace/app.js');
  const ui=new Proxy({clip:{
    replaceChildren(...args){this.options=args;},
    get value(){return this.options[this.selectedIndex].value;}
  }},{get(o,k){return o[k]??={};}});
  const clips=[{symbol:'laugh',actor_indices:[28]},{symbol:'stand',actor_indices:[0,33]}];
  const playback={clips,index:0,playing:true,select(i,playing){this.index=i;this.playing=playing;}};
  new Function('preview','Option','$',`
    const displayed={asset:{}},pressed=()=>{},drawRuler=()=>{},textureInspector=()=>{},
      updatePose=()=>{},hierarchyActive=false,library={details:()=>true};
  `+app.slice(app.indexOf("function clipOptions"),app.indexOf("function diagnostic"))+
    ';bindTransport({clips:preview.playback.clips});')({playback,flipbooks:{channels:[1]}},
      function(name,value){this.value=value;this.name=name;},id=>ui[id]);
  for(const id of ['nextClip','nextClip','prevClip'])ui[id].onclick();
  assert.equal(ui.clip.selectedIndex,2);
  assert.equal(playback.index,1);
  assert.equal(playback.playing,true);
  ui.textureView.onclick();
  assert.equal(ui.timelineContent.hidden,true);
  playback.playing=false;
  ui.timelineView.onclick();
  ui.prevClip.onclick();
  assert.equal(playback.playing,false);
  assert.equal(playback.index,0);
}
console.log('Clip wrap, tabs and playback state passed');
{
  const face=async (prefix,eyes,mouth=[])=>{
    const parts=mouth.length?[eyes,eyes,mouth]:[eyes];
    const mats=parts.map((_,i)=>new THREE.MeshStandardMaterial({name:'part'+i,map:new THREE.Texture({width:32,height:32})}));
    const channels=parts.map((names,i)=>({kind:i===2?'mouth':'eye',segment:8+i,materials:[mats[i].name],
      frames:names.map(name=>({symbol:prefix+(i===2?'Mouth':'Eye')+name+'Tex'}))}));
    return bindBooks({channels,images:{}},mats,async()=>({width:32,height:32}));
  };
  for(const name of ['MalonChild','MalonAdult','Zora','RutoChild','AdultRuto','Impa','Nabooru']){
    const forward=['MalonChild','MalonAdult','Zora'].includes(name);
    const books=await face('g'+name,['Open','Half','Closed','Wide']);
    const eye=books.channels[0];
    books.tick(0);books.tick(6000);
    assert.equal(eye.index,forward?1:2);
    books.select(eye,3);
    books.tick(6050);
    assert.equal(eye.index,3);
    books.reset();
    assert.equal(eye.index,0);
    assert.ok(eye.auto);
  }
  const z=await face('gChildZelda',['Open','Blink','Shut','Squint','Out','In'],['Neutral','Happy','Worried']);
  const indices=()=>z.channels.map(c=>c.index);
  z.associate('gChildZeldaAnim_01C494',0,30);
  z.tick(0);z.tick(4000);
  assert.deepEqual(indices(),[3,3,1]);
  z.link(false);
  z.select(z.channels[0],2);z.select(z.channels[2],0);
  z.associate('gChildZeldaAnim_013A50',0,30);
  assert.deepEqual(indices(),[2,5,0]);
  z.reset();
  assert.deepEqual(indices(),[4,5,2]);
  z.associate('gChildZeldaAnim_015F14',0,30);
  assert.deepEqual(indices(),[5,4,2]);
  z.associate(undefined,0,0);
  assert.deepEqual(indices(),[0,0,0]);
  const b=await face('gChuGirl',['Open','Half','Closed']);
  b.associate('gChuGirlNoddingOffAnim',0,30);
  assert.equal(b.channels[0].index,2);
  for(const frame of [0,1,2,25,26,27,28,29,30,1]){
    b.associate('gChuGirlWakeUpAnim',frame,31);
    assert.equal(b.channels[0].index,frame<3?2-frame:2-(frame-25)%3);
  }
  b.associate('gChuGirlLeanOverCounterAnim',0,30);
  assert.equal(b.channels[0].index,0);
}
console.log('Clip cues, asymmetric gaze, override priority and wake seeking passed');
{
  const storage=new Map();
  const element=()=>({value:'',children:[],classList:{toggle(){}},addEventListener(){},
    append(...items){this.children.push(...items);},replaceChildren(...items){this.children=items;},
    setAttribute(k,v){this[k]=v;},getAttribute(k){return this[k];}});
  const ui={};
  const getElementById=id=>ui[id]??=element();
  const create=new Function('document','localStorage','fetch',source('workspace/library.js')+';return createLibrary;')(
    {getElementById,createElement:element,createDocumentFragment:element},
    {getItem:k=>storage.get(k)??null,setItem:(k,v)=>storage.set(k,v)},async()=>({ok:true,json:async()=>({
      models:[{key:'test/b',name:'Bea',kind:'Skeleton',category:'NPCs',package:'test'}],
      objects:[],summary:{},warnings:[]
    })}));
  const init=async()=>{
    create(()=>{},()=>assert.fail('Star opened model'));
    await new Promise(resolve=>setImmediate(resolve));
  };
  await init();
  const lines=()=>ui.models.children[0].children;
  assert.equal(lines().length,2);
  lines()[1].children[0].onclick();
  await init();
  ui.favoritesOnly.onclick();
  assert.equal(lines().length,1);
  assert.equal(lines()[0].children[0]['aria-label'],'Favorite Bea');
  ui.modelSearch.value='Zoraban';
  ui.modelSearch.oninput();
  assert.equal(ui.modelCount.textContent,'0 models');
  ui.modelSearch.value='';
  ui.modelSearch.oninput();
  lines()[0].children[0].onclick();
  assert.equal(ui.modelCount.textContent,'0 models');
  ui.favoritesOnly.onclick();
  assert.equal(lines().length,2);
}
{
  const app=read('workspace/app.js');
  let handler, toggles=0;
  new Function('document','preview','$',app.slice(app.lastIndexOf("document.addEventListener('keydown'"),
    app.indexOf('function updatePose()')))({addEventListener:(_,fn)=>handler=fn},
    {playback:{clips:[{}]}},()=>({click(){toggles++;}}));
  for(const tag of ['button','select','input','textarea']){
    const e={code:'Space',target:{closest:s=>s.includes(tag)},preventDefault(){this.defaultPrevented=true;}};
    handler(e);
    assert.equal(!!e.defaultPrevented,['button','select'].includes(tag));
    handler({...e,defaultPrevented:false,repeat:true});
  }
  assert.equal(toggles,2);
}
console.log('Favorite persistence, filtering and global Space passed');
{
  const app=read('workspace/app.js');
  const playback={clips:[{}],frame:2,frames:[3],count:3,action:{},loop:false};
  const seen=[];
  let keydown;
  const doc={addEventListener(key,fn,capture){
    assert.equal(capture,true);
    keydown=fn;
  }};
  new Function('document','preview','$','seek',
    app.slice(app.indexOf('function stepFrame'),app.indexOf('function scrub('))+
    app.slice(app.lastIndexOf("document.addEventListener('keydown'"),app.indexOf('function updatePose()')))(
      doc,{playback},()=>({value:'0'}),frame=>{seen.push(frame);playback.frame=frame;});
  function press(key,tag,shiftKey=false){
    const e={key,shiftKey,target:{closest:s=>s.includes(tag)},
      preventDefault(){this.defaultPrevented=true;},stopPropagation(){this.stopped=true;}};
    keydown(e);
    return e;
  }
  assert.ok(press('ArrowRight','.nav-handle').stopped);
  assert.ok(press('ArrowLeft','.nav-handle').defaultPrevented);
  press('ArrowRight','button',true);
  press('ArrowLeft','button',true);
  assert.deepEqual(seen,[0,2,1,2]);
  for(const tag of ['input','select','textarea','.splitter']){
    assert.ok(!press('ArrowRight',tag).defaultPrevented);
  }
  playback.action=null;
  playback.frame=0;
  playback.frames=[1];
  press('ArrowLeft','button',true);
  assert.equal(seen.at(-1),0);
  assert.equal(seen.length,5);
  playback.clips=[];
  assert.ok(!press('ArrowLeft','.nav-handle').stopped);
}
console.log('Frame wrap, navigation priority and keyboard focus passed');
