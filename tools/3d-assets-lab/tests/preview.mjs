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
  await load(1);
  p.project(ortho);
  p.controls.target.set(2,3,4);
  p.camera.position.set(6,7,9);
  p.camera.lookAt(p.controls.target);
  p.camera.zoom=2;
  const snapshot=()=>[...p.controls.target,...p.camera.position,...p.camera.quaternion,p.camera.zoom,p.orthoSpan];
  const before=snapshot();
  for(const size of [1000,.1,10]){
    await load(size);
    assert.deepEqual(snapshot(),before);
    assert.equal(p.playback.playing,false);
    assert.equal(p.playback.count,31);
    assert.equal(p.model.position.x,1);
    p.playback.select(1,false);
    assert.equal(p.playback.count,8);
    assert.equal(p.model.position.x,2);
  }
  p.frame();
  assert.equal(p.controls.target.x,2);
  assert.notDeepEqual(snapshot(),before);
}
console.log('Shared camera and animation priority checks passed');
