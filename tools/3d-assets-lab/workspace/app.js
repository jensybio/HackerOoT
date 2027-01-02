import {characterPanel} from './characters.js';
import {createLibrary, reference} from './library.js';
import {jointDetails} from './skeleton.js';
import {Preview} from './preview.js';
const $=id=>document.getElementById(id);
AssetsWorkspace.initLayout($('workspace'));
let preview=null, displayed=null, loadingError=null, lastStatus=null;
let target=reference, pending=false, sequence=0, timer;
const controls=['solid','wire','textured','unlit','persp','ortho','view','frame','resetCam','grid','axes','scaleMode','navMode','panHandle','zoomHandle'];
function message(text){$('viewMessage').textContent=text;$('viewMessage').hidden=!text;}
function pressed(id,value){$(id).setAttribute('aria-pressed',String(value));}
function state(text,kind){$('engineState').textContent=text;$('statusDot').className=kind||'';}
try {
  preview=new Preview($('viewport'),()=>{$('view').value='free';},selectJoint);
  document.addEventListener('keydown',e=>{
    if(!displayed || e.defaultPrevented || e.ctrlKey || e.metaKey || e.altKey || e.isComposing ||
       e.key.toLowerCase()!=='f' || e.target.isContentEditable || e.target.closest('input,select,textarea'))return;
    e.preventDefault();
    if(!e.repeat)preview.frame();
  });
} catch(e){loadingError='WebGL initialization failed: '+e.message;message(loadingError);}
const navKey='hob.3dassetslab.navigation.v1';
try {
  const saved=localStorage.getItem(navKey);
  if(['auto','trackpad','mouse'].includes(saved))$('navMode').value=saved;
} catch {}
function setNavigationMode(){
  const mode=$('navMode').value;
  if(preview)preview.navigation.mode=mode;
  try {localStorage.setItem(navKey,mode);} catch {}
}
$('navMode').onchange=setNavigationMode;
setNavigationMode();
function projection(ortho){preview?.project(ortho);pressed('ortho',ortho);pressed('persp',!ortho);}
function updateShading(){
  const mode=preview?.activeShading ?? 'solid';
  for(const id of ['solid','wire','textured','unlit'])pressed(id,mode===id);
  $('viewInfo').textContent=preview?.rig.mode==='only'?'Skeleton only':{solid:'Solid',wire:'Wireframe',textured:'Approximate materials',unlit:'Unlit · Studio lights off'}[mode];
}
for(const id of ['solid','wire','textured','unlit'])$(id).onclick=()=>{
  if(preview?.rig.mode==='only')changeMode('overlay');
  preview?.shading(id);
  updateShading();
};
$('persp').onclick=()=>projection(false);$('ortho').onclick=()=>projection(true);
$('view').onchange=()=>{if($('view').value!=='free'){projection(true);preview?.view($('view').value);}};
$('scaleMode').value='relative';
$('scaleMode').onchange=()=>{
  preview?.setScaleMode($('scaleMode').value);
  $('viewport').focus({preventScroll:true});
};
$('frame').onclick=()=>preview?.frame();
$('resetCam').onclick=()=>{preview?.reset();pressed('persp',true);pressed('ortho',false);$('view').value='free';};
for(const [id,method] of [['grid','showGrid'],['axes','showAxes']])$(id).onclick=()=>{const v=$(id).getAttribute('aria-pressed')!=='true';pressed(id,v);preview?.[method](v);};
function rows(asset,current) {
  const values=[['Type',asset.type],['Source',asset.source],
    asset.display_list?['Display list',asset.display_list]:['Skeleton',asset.skeleton]];
  for(const texture of asset.shared_textures??[]){
    values.push(['Shared texture',texture.package+' / '+texture.symbol]);
  }
  if(current){
    const s=current.source_metrics,g=current.glb_metrics,t=current.timings;
    const anim=current.animation;
    const clip=anim?.clips?.[Number($('clip').value)] ?? anim;
    if(clip?.frames){
      const bank=clip.bank;
      if(clip.actor_indices)values.push(['Actor index',$('clip').selectedOptions[0]?.textContent.split(" – ")[0]]);
      values.push(['Animation',bank?.label || clip.name],['Symbol',clip.symbol],
        ['Clip source',bank?.package || asset.package || asset.source.split('/').pop()]);
      if(bank)values.push(['Package index',bank.package_index+' / '+bank.package_count]);
      if(bank?.library_index)values.push(['Library index',bank.library_index+' / '+bank.library_count]);
      values.push(['Frames',clip.frames],['Playback at 1×',(anim.playback_fps ?? anim.fps)+' fps']);
    }
    if(s.scale){
      const scale=s.scale;
      values.push(['Actor overlay',scale.overlay || '—'],
        [asset.display_list?'Model scale':'Actor scale',Number(scale.actor_scale.toPrecision(6))],
        ['Scale source',scale.source],['Import factor',Number(scale.import_factor.toPrecision(6))]);
    }
    values.push(['Triangles',s.triangles],['Vertices (source mesh)',s.vertices],...(asset.display_list?[]:[['Bones',s.bones]]),
      ['Materials (source)',s.materials.length],['GLB vertices',g.vertices],
      ...(asset.display_list?[]:[['GLB skins',g.skins],['GLB joints',g.joints_per_skin.join(', ')]]),
      ['Preview materials',g.materials??0],['Embedded images',g.images??0],
      ...(asset.display_list?[]:[['Animations',g.animations],
        ['Animation import',t.idle_animation==null?'—':t.idle_animation.toFixed(3)+' s']]),
      ['GLB size', (g.bytes/1024).toFixed(1)+' KiB'],['Import time',t.profile_import.toFixed(3)+' s'],['Export time',t.asset_glb.toFixed(3)+' s']);
    const materialInfo=current.preview_materials;
    if(materialInfo){
      const settings=Object.values(materialInfo.settings??{});
      if(settings.length){
        const count=fn=>settings.filter(fn).length;
        values.push(['Environment maps',count(m=>m.mapping==='sphere')],
          ['Linear environment maps',count(m=>m.mapping==='linear')],
          ['Color ramps',count(m=>m.combine==='ramp')],['LOD blends',count(m=>m.combine==='gloss')]);
      }
      values.push(['Texture formats',materialInfo.texture_formats.join(', ')||'—']);
      if(g.alpha_masks){
        values.push(['Masked materials',g.alpha_masks.length]);
        const masks=g.alpha_masks.map(name=>materialInfo.alpha?.[name]?.texture??name);
        if(masks.length)values.push(['Masked textures',[...new Set(masks)].join(', ')]);
      }
      if(materialInfo.flipbook_count)values.push(['Dynamic channels',materialInfo.flipbook_count]);
      if(materialInfo.flipbook_warnings?.length)values.push(['Texture warnings',materialInfo.flipbook_warnings.join(', ')]);
      if(materialInfo.missing_textures.length)
        values.push(['Unresolved textures',materialInfo.missing_textures.join(', ')]);
    }
  }
  writeRows(values);
}
function writeRows(values){
  $('metadata').replaceChildren(...values.flatMap(([label,value])=>{
    const dt=document.createElement('dt'),dd=document.createElement('dd');dt.textContent=label;dd.textContent=String(value??'—');return [dt,dd];
  }));
}
const treeRows=new Map();
let hierarchyActive=false;

let tab='models';
const costumes=characterPanel($,key=>openModel(key,false,true));
const library=createLibrary(inspectSelection,openModel);

function navigate(next){
  tab=next;
  hierarchyActive=tab==='hierarchy';
  for(const [name,id] of [['models','library'],['objects','objects'],['hierarchy','hierarchy']]){
    $(id+'Body').hidden=tab!==name;
    pressed(id+'Tab',tab===name);
  }
  inspectSelection();
}

function inspectSelection() {
  library.show(tab);
  const joint=hierarchyActive && preview?.rig.selected;
  const details=hierarchyActive?null:library.details();

  $('clearJoint').hidden=!joint;
  const shown=displayed ?? (lastStatus?.key===reference?lastStatus:null);
  $('inspectedName').textContent=joint?joint.name:details?.title||shown?.asset.name||'Zoraban Girl';
  if(joint)writeRows(jointDetails(joint));
  else if(details)writeRows(details.rows);
  else if(shown)rows(shown.asset,shown.current);
  else writeRows([['Preview','Not loaded']]);
  diagnostic();
  document.querySelector('.inspector-scroll').scrollTop=0;
}

function changeMode(mode) {
  $('skeletonMode').value=mode;
  preview.rig.setMode(mode);
  updateShading();
}

function selectJoint(joint) {
  const rig=preview.rig;
  if(rig.selected)treeRows.get(rig.selected).button.setAttribute('aria-pressed','false');
  rig.selected=joint;
  if(!joint){inspectSelection();return;}
  if(rig.mode==='off')changeMode('overlay');
  for(let parent=joint.parent;parent;parent=parent.parent)treeRows.get(parent).expand(true);
  const {button}=treeRows.get(joint);
  button.setAttribute('aria-pressed','true');
  navigate('hierarchy');
  button.scrollIntoView({block:'nearest'});
}

function branch(joint) {
  const group=document.createElement('div');
  const row=document.createElement('div');
  row.className='joint-row';
  const toggle=document.createElement('button');
  toggle.className='branch';
  const children=document.createElement('div');
  children.className='joint-children';
  function expand(open){
    children.hidden=!open;
    toggle.textContent=open?'▾':'▸';
    toggle.setAttribute('aria-expanded',String(open));
  }
  if(joint.children.length){
    toggle.setAttribute('aria-label','Toggle '+joint.name);
    toggle.onclick=()=>expand(children.hidden);
    expand(true);
    children.append(...joint.children.map(branch));
  }else{
    toggle.disabled=true;
    toggle.textContent='·';
  }
  const button=document.createElement('button');
  button.className='joint';
  button.title=joint.name;
  button.textContent=joint.name;
  button.setAttribute('aria-pressed','false');
  button.onclick=()=>selectJoint(joint);
  treeRows.set(joint,{button,expand});
  row.append(toggle,button);
  group.append(row,children);
  return group;
}

function rebuildHierarchy(){
  const joints=preview.rig.joints;
  treeRows.clear();
  $('jointTree').replaceChildren(...joints.filter(j=>!j.parent).map(branch));
  $('jointCount').textContent=joints.length;
  $('hierarchyTab').disabled=$('skeletonMode').disabled=!joints.length;
  $('skeletonMode').value=preview.rig.mode;
  navigate(hierarchyActive && !joints.length?'models':tab);
}

$('objectsTab').onclick=()=>navigate('objects');
$('libraryTab').onclick=()=>navigate('models');
$('hierarchyTab').onclick=()=>navigate('hierarchy');
$('skeletonMode').onchange=()=>changeMode($('skeletonMode').value);
$('clearJoint').onclick=()=>selectJoint(null);

const preferences={loop:true,autoplay:false};
for(const key of Object.keys(preferences)){
  const storageKey='hob.3dassetslab.'+key;
  try{
    const value=localStorage.getItem(storageKey);
    if(value!==null)preferences[key]=value==='true';
  }catch{}
  $(key).checked=preferences[key];
  $(key).onchange=()=>{
    preferences[key]=$(key).checked;
    try{localStorage.setItem(storageKey,String(preferences[key]));}catch{}
    if(key==='loop' && preview?.playback)preview.playback.loop=preferences.loop;
  };
}

const scrubber=$('scrubber');
const track=$('track');
function timecode(frame,fps){
  const ms=Math.round(1000*frame/fps);
  return String(Math.floor(ms/60000)).padStart(2,'0')+':'+
    String(Math.floor(ms/1000)%60).padStart(2,'0')+'.'+String(ms%1000).padStart(3,'0');
}

function drawRuler(){
  const playback=preview?.playback;
  if(!playback?.clips.length)return;
  const count=playback.frames[Number($('clip').value)];
  const width=track.clientWidth;
  if(!width || !count)return;
  const last=count-1;
  const spacing=width/Math.max(1,last);
  const labelWidth=14+String(count).length*6;
  const stride=spacing>=labelWidth?1:5*Math.ceil(labelWidth/(5*spacing));
  const minor=spacing>=5?1:stride/5;
  const ticks=document.createDocumentFragment();
  for(let i=0;i<=last;i+=minor){
    const tick=document.createElement('span');
    tick.style.left=(100*i/Math.max(1,last))+'%';
    if(i===0 || (i%stride===0 && (last-i)*spacing>=labelWidth) || i===last)
      tick.textContent=i+1;
    ticks.append(tick);
  }
  if(last%minor){
    const end=document.createElement('span');
    end.style.left='100%';
    end.textContent=count;
    ticks.append(end);
  }
  $('ruler').replaceChildren(ticks);
  scrubber.setAttribute('aria-valuemax',count);
}
new ResizeObserver(drawRuler).observe(track);

function seek(frame){
  const playback=preview.playback;
  if(!playback.action)playback.select(Number($('clip').value),false);
  playback.seek(frame);
  updatePose();
}
function stepFrame(direction,shift){
  const playback=preview.playback;
  const count=playback.action?playback.count:playback.frames[Number($('clip').value)];
  if(!count)return;
  const target=playback.frame+direction*(shift?5:1);
  seek(((target%count)+count)%count);
}
function scrub(event){
  const rect=track.getBoundingClientRect();
  const count=preview.playback.frames[Number($('clip').value)];
  if(rect.width)seek((event.clientX-rect.left)/rect.width*(count-1));
}
scrubber.onpointerdown=e=>{
  if(e.button!==0 || !e.isPrimary)return;
  scrubber.focus({preventScroll:true});
  scrubber.setPointerCapture(e.pointerId);
  scrub(e);
};
scrubber.onpointermove=e=>{if(scrubber.hasPointerCapture(e.pointerId))scrub(e);};
document.addEventListener('keydown',e=>{
  if(e.defaultPrevented || e.ctrlKey || e.metaKey || e.altKey || e.isComposing ||
     !preview?.playback?.clips.length || e.target.isContentEditable ||
     e.target.closest('input:not([type=checkbox]),textarea'))return;
  if(e.code==='Space'){
    e.preventDefault();
    if(!e.repeat)$('play').click();
    return;
  }
  if(e.target.closest('select,.splitter'))return;
  if(e.key==='ArrowLeft'||e.key==='ArrowRight'){
    e.preventDefault();
    e.stopPropagation();
    stepFrame(e.key==='ArrowLeft'?-1:1,e.shiftKey);
  }else if(e.key==='Home'||e.key==='End'){
    e.preventDefault();
    seek(e.key==='Home'?0:Infinity);
  }
},true); // Capture before the Pan and Zoom handles consume horizontal arrows.

function updatePose(){
  const playback=preview.playback;
  const rest=playback.index<0;
  const symbol=displayed.current.animation?.clips?.[playback.index]?.symbol;
  if(preview.flipbooks.associate(symbol,playback.frame,playback.count))textureInspector();
  $('play').textContent=playback.playing?'Pause':'Play';
  pressed('rest',rest);
  $('frameCount').textContent=rest?'Rest Pose':
    'Frame '+(playback.frame+1)+' / '+playback.count+' · '+(playback.fps*playback.speed)+' fps';
  $('timecode').textContent=rest?'':timecode(playback.frame,playback.fps)+' / '+timecode(playback.count,playback.fps);
  $('playhead').hidden=rest;
  $('playhead').style.left=(100*playback.frame/Math.max(1,playback.count-1))+'%';
  scrubber.setAttribute('aria-valuenow',playback.frame+1);
  scrubber.setAttribute('aria-valuetext',$('frameCount').textContent);
  if(hierarchyActive && preview.rig.selected){
    const details=jointDetails(preview.rig.selected);
    $('metadata').querySelectorAll('dd').forEach((cell,i)=>{
      const value=String(details[i][1]);
      if(cell.textContent!==value)cell.textContent=value;
    });
  }
}

function clipOptions(clips,metadata){
  const options=clips.flatMap((clip,i)=>{
    const source=metadata?.clips?.[i], bank=source?.bank;
    const name=bank?.label || source?.symbol || (i===0 && metadata?.name) || clip.name;
    return (source?.actor_indices ?? [bank?.library_index]).map(number=>{
      const option=new Option(number==null?name:number+' – '+name,String(i));
      option.title=source?.symbol || name;
      return {index:number??Infinity,option};
    });
  });
  return options.sort((a,b)=>a.index-b.index);
}

function showTextures(active,character=false){
  $('characterPanel').hidden=!character;
  pressed('characterView',character);
  $('timelineContent').hidden=active||character;
  $('dynamicTextures').hidden=!active;
  pressed('timelineView',!active&&!character);
  pressed('textureView',active);
  if(!active&&!character)drawRuler();
}
$('timelineView').onclick=()=>showTextures(false);
$('textureView').onclick=()=>showTextures(true);
$('characterView').onclick=()=>showTextures(false,true);

function bindTransport(metadata){
  const playback=preview.playback;
  const available=playback.clips.length>0;
  $('transport').hidden=!available;
  $('noAnimation').hidden=available;
  $('noAnimation').textContent=displayed.asset.display_list?'Static model · No animation':'Rest pose · No compatible clip loaded';
  const options=clipOptions(playback.clips,metadata);
  const picker=$('clip');
  picker.replaceChildren(...options.map(item=>item.option));
  if(available)picker.selectedIndex=options.findIndex(item=>item.option.value===String(playback.index));
  $('prevClip').disabled=$('nextClip').disabled=options.length<2;
  for(const [id,delta] of [['prevClip',-1],['nextClip',1]]){
    $(id).onclick=()=>{
      if(options.length<2)return;
      picker.selectedIndex=(picker.selectedIndex+delta+options.length)%options.length;
      picker.onchange();
    };
  }
  textureInspector();
  $('textureView').disabled=!(preview.flipbooks.channels.length || preview.flipbooks.warnings.length);
  const character=!!displayed.asset.character && !$('characterPanel').hidden;
  showTextures(!character && !$('textureView').disabled && !$('dynamicTextures').hidden,character);
  preview.onPose=available?updatePose:null;
  if(!available)return;
  playback.speed=Number($('speed').value);
  $('speed').onchange=()=>{
    playback.setSpeed(Number($('speed').value));
    updatePose();
  };
  $('first').onclick=()=>seek(0);
  $('prev').onclick=e=>stepFrame(-1,e.shiftKey);
  $('next').onclick=e=>stepFrame(+1,e.shiftKey);
  $('last').onclick=()=>seek(Infinity);
  drawRuler();
  const selected=()=>Number($('clip').value);
  $('clip').onchange=()=>{
    playback.select(selected(),playback.playing);
    if(hierarchyActive ? !preview.rig.selected : !library.details())
      rows(displayed.asset,displayed.current);
    drawRuler();
    updatePose();
  };
  $('play').onclick=()=>{
    if(!playback.action)playback.select(selected(),false);
    if(playback.playing)playback.pause();
    else playback.play();
    updatePose();
  };
  $('stop').onclick=()=>{playback.select(selected(),false);updatePose();};
  $('rest').onclick=()=>{
    playback.select(playback.action?-1:selected(),false);
    updatePose();
  };
  updatePose();
}

function diagnostic(){
  const selected=library.selectedKey();
  const status=selected===lastStatus?.key?lastStatus:
    hierarchyActive || selected===displayed?.key?displayed:null;
  const failure=status?.error || (status===lastStatus && loadingError);
  const warning=status?.current?.warning;
  const backend=status?.current?.backend_warning;
  $('diagnostic').hidden=!(failure||warning||backend);
  $('diagnostic').classList.toggle('warning',!failure&&!!(warning||backend));
  $('diagnosticTitle').textContent=failure?'Conversion diagnostic':warning?'Asset warning':'Backend warning';
  $('errorText').textContent=failure||[warning,backend && (warning?'Backend warning · ':'')+backend].filter(Boolean).join('\n\n');
}

function render(status){
  const changed=lastStatus?.key!==status.key || lastStatus?.error!==status.error ||
    lastStatus?.current?.generation!==status.current?.generation;
  lastStatus=status;
  costumes.busy(pending||status.building);
  const {asset,current,building,stale,error}=status;
  library.status({...status,error:error||loadingError},displayed?.key,pending||building);
  const failure=error||loadingError;
  state(building?'Converting '+asset.name:failure?'Preview failed · '+asset.name:
    pending?'Loading '+asset.name:stale?'Source changed':displayed?'Ready':'Waiting for preview',
    failure?'error':displayed&&!building&&!pending&&!stale?'ready':'');
  if(changed)inspectSelection();
  diagnostic();
  for(const id of controls)$(id).disabled=!preview||!displayed;
  $('unlit').disabled=$('textured').disabled=!displayed||!preview?.hasMaterials;
  updateShading();
  if(!displayed)message(loadingError || (building?'Importing '+asset.name+'…':error?'Conversion failed. See Inspector.':
    current?'Loading model…':'No cached model. Open a model to build it.'));
}

async function sync(command='status', key=target){
  const id=++sequence;
  clearTimeout(timer);
  const query='model='+encodeURIComponent(key);
  try{
    const response=await fetch('/api/'+command+'?'+query,{cache:'no-store',method:command==='status'?'GET':'POST'});
    const status=await response.json();
    if(id!==sequence)return;
    if(!response.ok)throw Error(status.error||'HTTP '+response.status);
    target=key;
    status.geometry=key;
    if(status.asset.character)status.key=status.asset.id;
    const {current,asset}=status;
    pending=!!(preview && current && !status.building && !status.error && !status.stale &&
      current.generation!==displayed?.current.generation && !loadingError);
    render(status);
    if(pending){
      try{
        const url='/api/model.glb?'+query+'&generation='+current.generation;
        const old=preview.playback;
        const carry=status.asset.character && displayed?.asset.character?.family===asset.character.family &&
          old?.clips[old.index] && {name:old.clips[old.index].name,frame:old.frame,playing:old.playing};
        const ok=await preview.load(url,current.animation,preferences,current.preview_materials?.tiles,
          current.preview_materials?.settings);
        if(ok){
          displayed=status;
          $('monitorName').textContent=asset.name;
          $('viewport').dataset.generation=current.generation;
          message('');
          if(carry){
            const player=preview.playback;
            const index=player.clips.findIndex(c=>c.name===carry.name);
            if(index>=0){
              player.select(index,false);
              player.seek(carry.frame);
              if(carry.playing)player.play();
            }
          }
          if(asset.character)library.selectBody(status.key);
          library.status(status,status.key,false);
          costumes.bind(status,preview.costumeMaterials);
          bindTransport(current.animation);
          rebuildHierarchy();
        }
      }catch(e){loadingError='Model load failed: '+e.message;}
      pending=false;
      render(status);
    }
  }catch(e){
    pending=false;
    costumes.busy(false);
    if(lastStatus)library.status(lastStatus,displayed?.key,false);
    state(e.message,'error');
    if(!displayed)message(e.message);
  }finally{
    if(id===sequence)timer=setTimeout(()=>sync(),lastStatus?.building?500:2500);
  }
}

function openModel(key,force=false,variant=false){
  if(pending||lastStatus?.building)return;
  if(force && !variant && key===displayed?.key && displayed.asset.character)key=displayed.geometry;
  if(preview)loadingError=null;
  pending=true;
  if(lastStatus)library.status(lastStatus,displayed?.key,true);
  sync(force?'rebuild':'open',key);
  return true;
}
sync();

function textureInspector(){
  const books=preview?.flipbooks;
  const controls=$('textureControls');
  controls.replaceChildren();
  if(!books)return;
  const eyes=books.channels.filter(c=>c.kind==='eye');
  const fields=[];
  for(const channel of books.channels){
    const row=document.createElement('label'), title=document.createElement('span');
    const select=document.createElement('select');
    const segment='0x'+channel.segment.toString(16).toUpperCase().padStart(2,'0');
    const label=channel.kind==='mouth'?'Mouth':channel.kind==='eye'?
      (eyes.length===1?'Eyes':displayed.asset.skeleton==='gChildZeldaSkel'?
        (channel.segment===8?'Right eye':'Left eye'):'Eye '+segment):segment;
    if(channel.follow)select.add(new Option('Auto · '+channel.autoLabel,'-1'));
    for(const [index,frame] of channel.frames.entries()){
      const option=new Option(frame.label,String(index));
      option.title=frame.symbol;
      select.add(option);
    }
    function refresh(){
      row.hidden=books.linked && channel===eyes[1];
      title.textContent=books.linked && channel===eyes[0]?'Eyes':label;
      select.value=channel.auto?'-1':String(channel.index);
      select.title=channel.layer+' · '+segment+' · '+(channel.auto?'Auto · '+channel.autoLabel:channel.frames[channel.index].symbol);
    }
    fields.push(refresh);
    select.onchange=()=>{books.select(channel,Number(select.value));update();};
    row.append(title,select);
    controls.append(row);
  }
  const footer=document.createElement('footer'), linked=document.createElement('input');
  if(books.linkable){
    const label=document.createElement('label');
    linked.type='checkbox';
    linked.onchange=()=>{books.link(linked.checked);update();};
    label.append(linked,'Link eyes');
    footer.append(label);
  }
  const reset=document.createElement('button');
  reset.textContent='Reset textures';
  reset.onclick=()=>{books.reset();update();};
  footer.append(reset);
  if(books.channels.length)controls.append(footer);
  for(const warning of books.warnings){
    const note=document.createElement('small');
    note.textContent=warning;
    controls.append(note);
  }
  function update(){
    linked.checked=books.linked;
    for(const refresh of fields)refresh();
  }
  update();
}
