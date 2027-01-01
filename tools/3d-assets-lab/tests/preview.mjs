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
