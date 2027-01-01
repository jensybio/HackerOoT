// Run with Node after the launcher has installed the pinned Three.js modules.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
const root = new URL('../', import.meta.url);
const {three} = JSON.parse(readFileSync(new URL('dependencies.json', root)));
const moduleURL = new URL('dependencies/three-'+three.version+'/build/three.module.js',root);
const {AnimationClip, Object3D, NumberKeyframeTrack} = await import(moduleURL);
// Resolve the browser's import map locally, without npm or a web server.
const source = readFileSync(new URL('workspace/playback.js',root),'utf8')
  .replace("from 'three'", "from '"+moduleURL.href+"'");
const {Playback} = await import('data:text/javascript,'+encodeURIComponent(source));
const model = new Object3D();
const keys = Array.from({length:31},(_,i)=>i);
const track = new NumberKeyframeTrack('.position[x]',keys.map(i=>i/30),keys);
const p = new Playback(model,[new AnimationClip('Idle',1,[track])],{fps:30,playback_fps:20});
function check(frame){
  assert.equal(p.frame,frame);
  assert.ok(Math.abs(model.position.x-frame)<1e-4);
}
p.select(0,false);
assert.equal(p.count,31);
assert.equal(p.playing,false);
check(0);
for(const speed of [0.25,0.5,1,1.5,2]){
  p.stop();
  p.setSpeed(speed);
  p.play();
  const start=p.lastTime;
  p.tick(start+501/speed);
  check(10);
  p.tick(start+1549/speed);
  check(30);
  p.tick(start+1551/speed);
  check(0);
}
p.seek(100);
check(30);
p.seek(15.1);
check(15);
assert.equal(p.playing,false);
p.seek(-5);
check(0);
p.setSpeed(1);
p.loop=false;
p.play();
const start=p.lastTime;
p.setSpeed(2,start+251);
check(5);
p.tick(start+501);
check(15);
p.tick(start+1000);
check(30);
assert.equal(p.playing,false);
p.play();
check(0);
p.select(-1,false);
assert.equal(p.action,null);
p.dispose();
console.log('Playback timing and pose checks passed');
