import {Playback} from './playback.js';
import * as THREE from 'three';
import {OrbitControls} from 'three/addons/controls/OrbitControls.js';
import {SkeletonView} from './skeleton.js';
import {Navigation} from './navigation.js';
import {GLTFLoader} from 'three/addons/loaders/GLTFLoader.js';

export class Preview {
  constructor(node, onOrbit, onPick) {
    this.node = node;
    this.renderer = new THREE.WebGLRenderer({antialias:true, alpha:false});
    this.renderer.setPixelRatio(Math.min(window.devicePixelRatio || 1, 2));
    this.renderer.setClearColor(0x151b20);
    this.renderer.outputColorSpace = THREE.SRGBColorSpace;
    node.prepend(this.renderer.domElement);
    this.rig = new SkeletonView(node,onPick);
    this.scene = new THREE.Scene();
    this.scene.add(new THREE.HemisphereLight(0xe4f0ff, 0x49535e, 2.2));
    const key = new THREE.DirectionalLight(0xfff3e5, 2.3); key.position.set(4,7,5); this.scene.add(key);
    const fill = new THREE.DirectionalLight(0xacc5ed, .8); fill.position.set(-4,1,-2); this.scene.add(fill);
    this.camera = new THREE.PerspectiveCamera(42,1,.01,1000);
    this.camera.position.set(4,3,7);
    this.controls = new OrbitControls(this.camera,this.renderer.domElement);
    this.controls.enableDamping = true; this.controls.dampingFactor = .12;
    this.controls.addEventListener('start',()=>onOrbit?.());
    this.navigation = new Navigation(node,this.controls,onOrbit);
    this.initStage(); this.shadingMode = null; this.hasMaterials = false;
    this.clayMaterial = new THREE.MeshStandardMaterial({color:0xb8c3c4,roughness:.82,metalness:0,side:THREE.DoubleSide});
    this.wireMaterial = new THREE.MeshStandardMaterial({color:0xb8c3c4,wireframe:true,emissive:0x839d9e,side:THREE.DoubleSide});
    this.sourceMaterials = new WeakMap();
    this.loader = new GLTFLoader();
    this.serial = 0; this.orthoSpan = 5; this.model = null;
    this.resizeObserver = new ResizeObserver(()=>this.resize()); this.resizeObserver.observe(node);
    this.resize();
    this.renderer.setAnimationLoop(()=>{
      const now=performance.now();
      if(this.playback?.tick(now))this.onPose?.();
      this.flipbooks?.tick(now);
      this.controls.update();
      this.updateOrientation();
      this.renderer.render(this.scene,this.camera);
      this.rig.draw(this.camera);
    });
  }
  initStage() {
    // All models share one floor, including when the user changes scale.
    this.grid=new THREE.GridHelper(10,40,0x718581,0x354447);
    this.axes=new THREE.AxesHelper(.6);
    this.stage=new THREE.Group();
    this.scene.add(this.grid,this.axes,this.stage);
    this.scaleMode='relative';
  }
  setScaleMode(mode) {
    this.scaleMode=mode;
    if(!this.model)return;
    // The animation mixer owns the GLB's root. Only transform its parent.
    const scale=mode==='absolute'?1:this.relativeScale;
    this.stage.scale.setScalar(scale);
    this.stage.position.copy(this.anchor).multiplyScalar(-scale);
    this.stage.updateMatrixWorld(true);
    this.updateBounds();
    // Expand clipping and orbit limits without moving the camera.
    const distance=this.camera.position.distanceTo(this.center);
    this.camera.near=Math.min(this.camera.near,Math.max(.00001,this.radius/1000));
    this.camera.far=Math.max(this.camera.far,this.radius*200+distance);
    this.controls.minDistance=Math.min(this.controls.minDistance,this.radius*.05);
    this.controls.maxDistance=Math.max(this.controls.maxDistance,this.radius*100+distance);
    this.camera.updateProjectionMatrix();
  }
  resize() {
    const w=this.node.clientWidth,h=this.node.clientHeight;
    if(!w||!h)return;
    const aspect=w/h;this.renderer.setSize(w,h,false);
    if(this.camera.isPerspectiveCamera)this.camera.aspect=aspect;
    else {
      this.camera.left=-this.orthoSpan*aspect/2;this.camera.right=-this.camera.left;
      this.camera.top=this.orthoSpan/2;this.camera.bottom=-this.camera.top;
    }
    this.camera.updateProjectionMatrix();
  }
  updateOrientation() {
    const inv=this.camera.quaternion.clone().invert();
    for(const [key,vec] of [['X',new THREE.Vector3(1,0,0)],['Y',new THREE.Vector3(0,1,0)],['Z',new THREE.Vector3(0,0,1)]]){
      vec.applyQuaternion(inv); const x=40+vec.x*22,y=40-vec.y*22;
      const line=document.getElementById('axis'+key), label=document.getElementById('label'+key);
      line.setAttribute('x2',x);line.setAttribute('y2',y);label.setAttribute('x',40+vec.x*30);label.setAttribute('y',43-vec.y*30);
    }
  }
  disposeModel(model) {
    if(!model)return;
    const materials=new Set(), geometries=new Set(), textures=new Set(), images=new Set();
    model.traverse(o=>{
      if(!o.isMesh)return;
      geometries.add(o.geometry);
      const source=this.sourceMaterials.get(o) ?? o.material;
      for(const m of Array.isArray(source)?source:[source])materials.add(m);
    });
    geometries.forEach(g=>g.dispose());
    for(const material of materials){
      if(!material)continue;
      for(const value of Object.values(material))if(value?.isTexture)textures.add(value);
      material.dispose();
    }
    for(const texture of textures){images.add(texture.image);texture.dispose();}
    for(const image of images)image?.close?.();
    model.traverse(o=>{if(o.isSkinnedMesh)o.skeleton?.dispose();});
  }
  async load(url, metadata, preferences, tiles = {}, settings = {}) {
    const serial=++this.serial;
    const gltf=await this.loader.loadAsync(url);
    if(serial!==this.serial){this.disposeModel(gltf.scene);return false;}
    const model=gltf.scene;model.updateMatrixWorld(true);
    // Blender may sort actions alphabetically. Restore source priority
    // before sampling a pose or binding the timeline dropdown.
    const actions=new Map(gltf.animations.map(clip=>[clip.name,clip]));
    const clips=metadata?.clips?.map(c=>actions.get(c.name)) ?? gltf.animations;
    if(clips.some(c=>!c) || clips.length!==gltf.animations.length){
      this.disposeModel(model);
      throw Error('Animation library differs from the cached preview');
    }
    const playback=new Playback(model,clips,metadata);
    playback.loop=preferences.loop;
    if(gltf.animations.length){
      playback.select(0,preferences.autoplay);
      model.updateMatrixWorld(true);
    }
    const box=new THREE.Box3().setFromObject(model,true);
    if(box.isEmpty()||![...box.min,...box.max].every(Number.isFinite)){this.disposeModel(model);throw Error('Asset has invalid bounds');}
    const previous=this.model;
    const materials=gltf.parser.json.materials ?? [];
    if(materials.some(material=>material.pbrMetallicRoughness?.baseColorTexture)){
      let decodedTexture=false;
      model.traverse(o=>{
        if(!o.isMesh)return;
        const assigned=Array.isArray(o.material)?o.material:[o.material];
        if(assigned.some(material=>material?.map?.image))decodedTexture=true;
      });
      if(!decodedTexture){this.disposeModel(model);throw Error('Embedded textures could not be decoded');}
    }
    const data=gltf.parser.json.extras?.labFlipbooks;
    const configured=new Set();
    const unlit={value:false};
    model.traverse(o=>{
      if(!o.isMesh)return;
      if(o.isSkinnedMesh && gltf.animations.length)o.frustumCulled=false;
      this.sourceMaterials.set(o,o.material);
      for(const material of Array.isArray(o.material)?o.material:[o.material]){
        if(configured.has(material))continue;
        configured.add(material);
        const tile=tiles[material.name];
        if(tile && material.map)applyTile(material,tile,settings[material.name],unlit);
        else installShading(material,unlit);
      }
      if(!o.geometry.getAttribute('normal'))o.geometry.computeVertexNormals();
    });
    const books=await bindFlipbooks(data,configured);
    if(serial!==this.serial){
      books.dispose();playback.dispose();this.disposeModel(model);return false;
    }
    this.hasMaterials=materials.length>0;
    this.unlit=unlit;
    this.flipbooks?.dispose();
    this.flipbooks=books;
    this.costumeMaterials=configured;
    this.playback?.dispose();
    this.playback=playback;
    if(previous){this.stage.remove(previous);this.disposeModel(previous);}
    // Measure once in unscaled coordinates, before parenting. Keep the
    // initial floor contact and unit bounding radius throughout playback.
    this.anchor=box.getCenter(new THREE.Vector3());
    this.anchor.y=box.min.y;
    const diagonal=box.getSize(new THREE.Vector3()).length();
    this.relativeScale=diagonal>0?2/diagonal:1;
    this.model=model;
    this.stage.add(model);
    this.box=box;
    this.center=new THREE.Vector3();
    this.rig.bind(model,gltf.parser);
    this.applyShading();
    this.setScaleMode(this.scaleMode);
    if(!previous)this.frame(new THREE.Vector3(1,.55,1.8));
    return true;
  }
  updateBounds() {
    this.model.updateMatrixWorld(true);
    this.box.setFromObject(this.model,true);
    this.box.getCenter(this.center);
    this.radius=Math.max(this.box.getSize(new THREE.Vector3()).length()/2,.001);
  }
  frame(dir) {
    if(!this.model)return;
    this.updateBounds();
    const direction=(dir||this.camera.position.clone().sub(this.controls.target)).normalize();
    if(direction.lengthSq()<.5)direction.set(1,.55,1.8).normalize();
    const aspect=Math.max(.05,this.node.clientWidth/Math.max(1,this.node.clientHeight));
    const fov=THREE.MathUtils.degToRad(42)/2;
    const fit=Math.min(fov,Math.atan(Math.tan(fov)*aspect));
    const distance=this.radius/Math.sin(fit)*1.12;
    this.controls.target.copy(this.center);
    this.camera.position.copy(this.center).addScaledVector(direction,distance);
    this.camera.near=Math.max(.00001,this.radius/1000);this.camera.far=Math.max(this.radius*200+distance,this.camera.position.length()+10);
    this.orthoSpan=this.radius*2.35/Math.min(1,aspect);this.camera.zoom=1;
    this.controls.minDistance=this.radius*.05;this.controls.maxDistance=this.radius*100;
    this.controls.minZoom=.025;this.controls.maxZoom=100;
    this.resize();this.controls.update();
  }
  project(ortho) {
    if(ortho===!!this.camera.isOrthographicCamera)return;
    const old=this.camera, target=this.controls.target.clone();
    const distance=Math.max(old.position.distanceTo(target),.001);
    if(ortho) {
      this.orthoSpan=2*distance*Math.tan(THREE.MathUtils.degToRad(42)/2);
      this.camera=new THREE.OrthographicCamera(-1,1,1,-1,old.near,old.far);
    } else {
      this.camera=new THREE.PerspectiveCamera(42,1,old.near,old.far);
    }
    this.camera.position.copy(old.position);this.camera.quaternion.copy(old.quaternion);
    if(!ortho){const direction=old.position.clone().sub(target).normalize();this.camera.position.copy(target).addScaledVector(direction,this.orthoSpan/old.zoom/(2*Math.tan(THREE.MathUtils.degToRad(42)/2)));}
    this.controls.object=this.camera;this.controls.target.copy(target);this.resize();this.controls.update();
  }
  view(name) {
    const directions={front:[0,0,1],side:[1,0,0],top:[0,1,.0001]};
    if(directions[name])this.frame(new THREE.Vector3(...directions[name]));
  }
  reset() {this.project(false);this.frame(new THREE.Vector3(1,.55,1.8));}
  get activeShading(){
    if(!this.hasMaterials&&['textured','unlit'].includes(this.shadingMode))return 'solid';
    return this.shadingMode ?? (this.hasMaterials?'textured':'solid');
  }
  shading(mode){this.shadingMode=mode;this.applyShading();}
  applyShading(){
    const mode=this.activeShading;
    if(this.unlit)this.unlit.value=mode==='unlit';
    this.model?.traverse(o=>{
      if(!o.isMesh)return;
      if(mode==='textured'||mode==='unlit'){
        o.material=this.sourceMaterials.get(o);
      }else{
        const material=mode==='wire'?this.wireMaterial:this.clayMaterial;
        const source=this.sourceMaterials.get(o);
        o.material=Array.isArray(source)?source.map(()=>material):material;
      }
    });
  }
  showGrid(value){this.grid.visible=value;}
  showAxes(value){this.axes.visible=value;}
}

// Fast64's UVs already include half a texel. glTF restores the top-left
// origin. Fold AFTER interpolation so triangles can span multiple repeats.
export function applyTile(material, axes, info={}, unlit={value:false}) {
  const pair = key => new THREE.Vector2(...axes.map(axis => axis[key]));
  const limits = new THREE.Vector2(...axes.map(a => a.clamp ? a.extent : -1));
  // Use native wrapping for image-sized periods to preserve filtering and
  // derivatives across seams. Only fold subregions manually.
  const wrap = a => a.period === a.size
    ? (a.mirror ? THREE.MirroredRepeatWrapping : THREE.RepeatWrapping)
    : THREE.ClampToEdgeWrapping;
  const [wrapS, wrapT] = axes.map(wrap);
  if (material.map.wrapS !== wrapS || material.map.wrapT !== wrapT) {
    // GLTFLoader can share the original map across different materials.
    material.map = material.map.clone();
    Object.assign(material.map, {wrapS, wrapT, needsUpdate: true});
  }
  const periods = new THREE.Vector2(...axes.map(a =>
    a.period === a.size ? 0 : (a.mirror ? -a.period : a.period)));
  installShading(material,unlit,info,shader=>{
    const generated=info.mapping==='sphere'||info.mapping==='linear';
    if(generated){
      // Project after skinning and the normal matrix. The RSP generates
      // coordinates per vertex, before interpolation and tile addressing.
      const projection=info.mapping==='linear'?'acos(n) / 3.14159265':'0.5 * (n + 1.0)';
      shader.vertexShader='varying vec2 labProjected;\n'+shader.vertexShader.replace(
        '#include <defaultnormal_vertex>', `#include <defaultnormal_vertex>
        vec2 n = clamp(normalize(transformedNormal).xy, -1.0, 1.0);
        labProjected = ${projection};`);
    }
    Object.assign(shader.uniforms, {
      labSize: {value: pair('size')}, labScale: {value: pair('scale')},
      labOrigin: {value: pair('origin')}, labLimit: {value: limits},
      labPeriod: {value: periods},
    });
    shader.fragmentShader = `
      ${generated?'varying vec2 labProjected;':''}
      uniform vec2 labSize, labScale, labOrigin, labLimit, labPeriod;
      float labAxis(float coord, float limit, float period) {
        if (limit >= 0.0) coord = clamp(coord, 0.0, limit);
        float center = coord + 0.5;
        if (period < 0.0) {
          float span = -period;
          return span - abs(mod(center, 2.0 * span) - span);
        }
        return period > 0.0 ? mod(center, period) : center;
      }
      vec2 labUV(vec2 uv) {
        vec2 st = ${generated?'labProjected * 1024.0':'(uv * labSize - 0.5)'} * labScale - labOrigin;
        return vec2(labAxis(st.x, labLimit.x, labPeriod.x),
                    labAxis(st.y, labLimit.y, labPeriod.y)) / labSize;
      }
    ` + shader.fragmentShader.replace('#include <map_fragment>',
      THREE.ShaderChunk.map_fragment.replace('vMapUv', 'labUV(vMapUv)'));
  });
}

// Share one switch across the active model. Keep alpha tests, texture
// addressing and generated highlights identical when studio lights are off.
function installShading(material,unlit,info={},configure=null){
  material.customProgramCacheKey=()=>['lab-v2',!!configure,info.mapping,info.combine].join(':');
  material.onBeforeCompile=shader=>{
    configure?.(shader);
    shader.uniforms.labUnlit=unlit;
    let declarations='uniform bool labUnlit;\n';
    let finish='if(labUnlit) outgoingLight = diffuseColor.rgb;';
    if(info.combine==='ramp'||info.combine==='gloss'){
      // Fast64 colors and sampled sRGB images arrive in linear space.
      // Combine in the original encoded domain, convert back for Three.
      shader.uniforms.labPrim={value:new THREE.Vector3(...info.primitive)};
      shader.uniforms.labEnv={value:new THREE.Vector3(...info.environment)};
      shader.uniforms.labLod={value:info.lod};
      declarations+='uniform vec3 labPrim, labEnv; uniform float labLod;\n';
      const blend=info.combine==='gloss'?
        'vec3 factor = (texel - prim) * labLod + texel;':'vec3 factor = texel;';
      // Replace the intensity sample before studio lighting. A gloss cycle
      // without SHADE uses its own highlight instead of diffuse shading.
      shader.fragmentShader=shader.fragmentShader.replace('diffuseColor *= sampledDiffuseColor;', `
        vec3 texel = sRGBTransferOETF(sampledDiffuseColor).rrr;
        vec3 prim = sRGBTransferOETF(vec4(labPrim,1.0)).rgb;
        vec3 env = sRGBTransferOETF(vec4(labEnv,1.0)).rgb;
        ${blend}
        vec3 rgb = clamp((prim - env) * factor + env, 0.0, 1.0);
        diffuseColor *= sRGBTransferEOTF(vec4(rgb,sampledDiffuseColor.a));`);
      if(info.combine==='gloss')finish='outgoingLight = diffuseColor.rgb;';
    }
    shader.fragmentShader=declarations+shader.fragmentShader.replace('#include <opaque_fragment>',
      finish+'\n#include <opaque_fragment>');
  };
  material.needsUpdate=true;
}

// The GLB retains the ordinary first frame. Keep the sampler, color space and
// UV transform of each material, even if GLTFLoader shared the original map.
// Preview cues keyed by source symbol, independent of dropdown order or missing clips.
// En_Zl4 uses 08 for the right eye and 09 for the left. Other clips stay neutral.
const expressionCues=new Map([
  ['gChuGirlNoddingOffAnim',{eyes:'Closed'}],
  ['gChuGirlWakeUpAnim',{eyes:'Wake up'}],
  ...[
    ['00E5C8','Squint','Neutral'], ['010DF8',null,'Surprised'],
    ['011698','Open','Surprised'], ['011B34',null,'Happy'],
    ['013280',null,'Worried'], ['013A50','Look right','Worried'],
    ['015F14','Look left','Worried'], ['016D08',null,'Surprised'],
    ['01805C',null,'Worried'], ['018898',null,'Surprised'],
    ['01A2FC',null,'Surprised'], ['01C494','Squint','Happy'],
    ['00F0A4','Squint','Happy']
  ].map(([id,eyes,mouth])=>['gChildZeldaAnim_'+id,{eyes,mouth}])
]);

function wakeEye(frame,count){
  // Approximate EnBomBowlMan_BlinkAwake within the finite clip, including on seek.
  if(frame<2)return frame===0?'Closed':'Half';
  const start=Math.max(2,Math.min(32,count-6));
  return ['Closed','Half','Open','Closed','Half','Open'][frame-start]??'Open';
}

export async function bindFlipbooks(data, materials, decode=async png=>{
  const image=new Image();
  image.src='data:image/png;base64,'+png;
  await image.decode();
  return image;
}){
  const decoded=new Map(), channels=[], warnings=[], owned=new Set();
  for(const entry of data?.channels??[]){
    const targets=[...materials].filter(m=>m.map && entry.materials.includes(m.name));
    if(!targets.length){warnings.push('No material for segment '+entry.segment);continue;}
    const frames=[entry.frames[0]], images=[];
    for(const frame of entry.frames.slice(1)){
      try{
        const id=frame.symbol;
        if(!decoded.has(id))decoded.set(id,decode(data.images[id]));
        const image=await decoded.get(id);
        if(targets.some(m=>image.width!==m.map.image.width || image.height!==m.map.image.height))
          throw Error('Size mismatch');
        images.push(image);
        frames.push(frame);
      }catch{warnings.push('Cannot decode '+frame.symbol);}
    }
    if(!images.length)continue;
    const maps=targets.map(m=>{
      const original=m.map;
      return [original,...images.map(image=>{
        const texture=original.clone();
        texture.source=new THREE.Source(image);
        texture.needsUpdate=true;
        owned.add(texture);
        return texture;
      })];
    });
    channels.push({...entry,frames,index:0,set(index){
      if(!Number.isInteger(index)||!frames[index])return;
      targets.forEach((m,i)=>{m.map=maps[i][index];});
      this.index=index;
    }});
  }
  const eyes=channels.filter(c=>c.kind==='eye');
  const linkable=eyes.length===2 && eyes[0].frames.length===eyes[1].frames.length &&
    eyes[0].frames.every((f,i)=>f.symbol===eyes[1].frames[i].symbol);
  // One clock keeps independent eye channels in sync. No guessed frame
  // numbers for unknown tables or partial decodes.
  // Neutral preview timing in 20 Hz actor updates. Sequence-specific
  // overrides (waking, dialogue, etc.) deliberately stay out of this clock.
  const symbol=eyes[0]?.frames[0].symbol??'';
  const [minimum,range,hold,order]=[
    [/^gZorabanGirl/,30,50,2,[0,1,2,1]],
    [/^gChildZelda1Eye/,30,10,1,[0,1,2,1]],
    [/^gChildZeldaEye/,30,30,1,[0,2,1]],
    [/^gZelda2Eye/,60,60,1,[0,2,1]],
    [/^g(?:MalonChild|MalonAdult|Zora)Eye/,30,30,1,[0,1,2]],
    [/^g(?:RutoChild|AdultRuto|Impa|Nabooru)Eye/,60,60,1,[0,2,1]],
    [/^gChuGirlEye/,20,60,1,[0,1,2]],
    [/.*/,40,60,1,[0,1,2,1]]
  ].find(([pattern])=>pattern.test(symbol)).slice(1);
  for(const eye of eyes){
    const find=regex=>eye.frames.findIndex(frame=>regex.test(frame.symbol));
    const open=find(/EyeOpen(?:LookingUpRight)?Tex$|_eye_open_up_ci8_ci8$/);
    const half=find(/Eye(?:Half2?|Blink)Tex$|_eye_half_up_ci8_ci8$/);
    const shut=find(/Eye(?:Closed|Shut)Tex$|_eye_closed_ci8_ci8$/);
    if(Math.min(open,half,shut)<0)continue;
    eye.blink=order.map(i=>[open,half,shut][i]);
    eye.auto=true;
    eye.set(open);
  }
  for(const c of channels){
    c.follow=!!c.blink || (c.kind==='mouth' && c.frames[0].symbol==='gChildZeldaMouthNeutralTex');
    c.auto=c.follow;
    c.autoLabel=c.blink?'Blink':'Neutral';
  }
  let active, cue, wakeFrame=0, wakeCount=0;
  function apply(c){
    if(!c.follow)return;
    const eye=c.kind==='eye';
    let value=eye?cue?.eyes:cue?.mouth;
    const chu=c.frames[0].symbol.startsWith('gChuGirlEye');
    const prefix=chu?'gChuGirlEye':eye?'gChildZeldaEye':'gChildZeldaMouth';
    const label=value;
    if(value==='Wake up')value=wakeEye(wakeFrame,wakeCount);
    if(value==='Look right'||value==='Look left')
      value=(value==='Look right')===(c.segment===8)?'Out':'In';
    const index=value?c.frames.findIndex(f=>f.symbol===prefix+value+'Tex'):-1;
    c.autoLabel=index>=0?label:eye?'Blink':'Neutral';
    const target=index>=0?index:(c.blink?.[phase]??0);
    if(c.auto && c.index!==target)c.set(target);
  }
  const wait=()=>50*(minimum+Math.floor(Math.random()*range));
  let phase=0, next=0;
  return {channels,warnings,linkable,linked:linkable,
    associate(symbol,frame,count){
      const changed=symbol!==active;
      if(!changed && cue?.eyes!=='Wake up')return false;
      active=symbol;
      cue=expressionCues.get(symbol);
      wakeFrame=frame;
      wakeCount=count;
      for(const c of channels)apply(c);
      return changed;
    },
    tick(now){
      if(!eyes.length || now<next)return;
      if(next)phase=(phase+1)%order.length;
      next=now+(phase?hold*50:wait());
      for(const eye of eyes)apply(eye);
    },
    select(channel,index){
      for(const c of this.linked && channel.kind==='eye'?eyes:[channel]){
        c.auto=index===-1 && c.follow;
        if(c.auto)apply(c);else c.set(index);
      }
    },
    link(value){
      this.linked=value && linkable;
      if(this.linked)this.select(eyes[0],eyes[0].auto?-1:eyes[0].index);
    },
    reset(){
      phase=next=0;
      for(const c of channels){c.auto=c.follow;if(c.auto)apply(c);else c.set(0);}
      this.linked=linkable;
    },
    dispose(){for(const c of channels)c.set(0);for(const t of owned)t.dispose();}
  };
}
