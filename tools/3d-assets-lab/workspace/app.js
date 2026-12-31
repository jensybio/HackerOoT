import {jointDetails} from './skeleton.js';
import {Preview} from './preview.js';
const $=id=>document.getElementById(id);
AssetsWorkspace.initLayout($('workspace'));
let preview=null, loaded=null, pending=null, loadingError=null, retry=false, lastStatus=null, metadataGeneration=undefined;
const controls=['solid','wire','textured','persp','ortho','view','frame','resetCam','grid','axes','navMode','panHandle','zoomHandle'];
function message(text){$('viewMessage').textContent=text;$('viewMessage').hidden=!text;}
function pressed(id,value){$(id).setAttribute('aria-pressed',String(value));}
function state(text,kind){$('engineState').textContent=text;$('statusDot').className=kind||'';}
try {
  preview=new Preview($('viewport'),()=>{$('view').value='free';},selectJoint);
  $('viewport').addEventListener('keydown',e=>{if(e.key.toLowerCase()==='f'){e.preventDefault();preview.frame();}});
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
  for(const id of ['solid','wire','textured'])pressed(id,mode===id);
  $('viewInfo').textContent=preview?.rig.mode==='only'?'Skeleton only':{solid:'Solid',wire:'Wireframe',textured:'Approximate materials'}[mode];
}
for(const id of ['solid','wire','textured'])$(id).onclick=()=>{
  if(preview?.rig.mode==='only')changeMode('overlay');
  preview?.shading(id);
  updateShading();
};
$('persp').onclick=()=>projection(false);$('ortho').onclick=()=>projection(true);
$('view').onchange=()=>{if($('view').value!=='free'){projection(true);preview?.view($('view').value);}};
$('frame').onclick=()=>preview?.frame();
$('resetCam').onclick=()=>{preview?.reset();pressed('persp',true);pressed('ortho',false);$('view').value='free';};
for(const [id,method] of [['grid','showGrid'],['axes','showAxes']])$(id).onclick=()=>{const v=$(id).getAttribute('aria-pressed')!=='true';pressed(id,v);preview?.[method](v);};
function rows(asset,current) {
  const values=[['Type',asset.type],['Source',asset.source],['Skeleton',asset.skeleton]];
  if(current){
    const s=current.source_metrics,g=current.glb_metrics,t=current.timings;
    values.push(['Triangles',s.triangles],['Vertices (source mesh)',s.vertices],['Bones',s.bones],
      ['Materials (source)',s.materials.length],['GLB vertices',g.vertices],['GLB skins',g.skins],['GLB joints',g.joints_per_skin.join(', ')],
      ['Preview materials',g.materials??0],['Embedded images',g.images??0],
      ['GLB size', (g.bytes/1024).toFixed(1)+' KiB'],['Import time',t.profile_import.toFixed(3)+' s'],['Export time',t.asset_glb.toFixed(3)+' s']);
    const materialInfo=current.preview_materials;
    if(materialInfo){
      values.push(['Texture formats',materialInfo.texture_formats.join(', ')||'—']);
      values.push(['Eyes',s.default_eye?'Default open texture':'Default texture unresolved']);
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

function showHierarchy(active) {
  hierarchyActive=active;
  $('libraryBody').hidden=active;
  $('hierarchyBody').hidden=!active;
  pressed('libraryTab',!active);
  pressed('hierarchyTab',active);
  inspectSelection();
}

function inspectSelection() {
  const joint=hierarchyActive && preview?.rig.selected;
  $('clearJoint').hidden=!joint;
  $('inspectedName').textContent=joint?joint.name:'Zoraban Girl';
  if(joint)writeRows(jointDetails(joint));
  else if(lastStatus)rows(lastStatus.asset,lastStatus.current);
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
  showHierarchy(true);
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
  showHierarchy(hierarchyActive && joints.length>0);
}

$('libraryTab').onclick=()=>showHierarchy(false);
$('hierarchyTab').onclick=()=>showHierarchy(true);
$('skeletonMode').onchange=()=>changeMode($('skeletonMode').value);
$('clearJoint').onclick=()=>selectJoint(null);

async function request(path,options){const response=await fetch(path,{cache:'no-store',...options});if(!response.ok&&response.status!==409)throw Error('HTTP '+response.status);return response.json();}
function render(status){
  lastStatus=status;const {asset,current,building,stale,error}=status;
  const meta=current?.generation||null;
  if(metadataGeneration!==meta){inspectSelection();metadataGeneration=meta;}
  const warning=current?.warning;
  $('rebuild').disabled=building;
  $('cacheState').textContent=building?'Converting source…':error?'Build error':stale?'Source changed — rebuild':'Cache '+(current?(warning?'ready · warning':'ready'):'empty');
  state(building?'Converting asset':error?'Conversion error':loadingError?'Preview unavailable':stale?'Source changed':current&&loaded!==current.generation?'Loading preview':loaded?'Ready':'Waiting for preview',error||loadingError?'error':(loaded&&!building&&!stale&&loaded===current?.generation?'ready':''));
  const failure=error||loadingError;
  $('diagnostic').hidden=!(failure||warning);
  $('diagnostic').classList.toggle('warning',!failure&&!!warning);
  $('diagnosticTitle').textContent=failure?'Conversion diagnostic':'Backend warning';
  $('errorText').textContent=failure||warning||'';
  for(const id of controls)$(id).disabled=!preview||!loaded;
  $('textured').disabled=!loaded||!preview?.hasMaterials;
  updateShading();
  if(!loaded&&!pending&&!loadingError)message(building?'Importing Zoraban Girl…':error?'Conversion failed. See Inspector.':current?'Loading model…':'No cached model. Rebuild Asset.');
  if(current&&preview&&current.generation!==loaded&&(!pending||pending!==current.generation)&&(!loadingError||retry)){
    const generation=current.generation;pending=generation;retry=false;
    if(!loaded)message('Loading Zoraban Girl…');
    preview.load('/api/model.glb?generation='+generation).then(ok=>{
      if(pending!==generation)return;
      pending=null;if(ok){loaded=generation;rebuildHierarchy();$('viewport').dataset.generation=generation;loadingError=null;message('');render(lastStatus);}
    }).catch(e=>{if(pending!==generation)return;pending=null;loadingError='Model load failed: '+e.message;message(loadingError);render(lastStatus);});
  }
}
$('asset').onclick=()=>{if(loaded)preview?.frame();else if(lastStatus?.current){retry=true;render(lastStatus);}else if(!lastStatus?.building)$('rebuild').click();};
$('rebuild').onclick=async()=>{
  $('rebuild').disabled=true;loadingError=preview?null:loadingError;retry=true;
  try{render(await request('/api/rebuild',{method:'POST'}));}catch(e){state(e.message,'error');$('rebuild').disabled=false;}
};
async function poll(){try{render(await request('/api/status'));}catch(e){state('Server unavailable','error');if(!loaded)message(e.message);}finally{setTimeout(poll,lastStatus?.building?500:2500);}}
poll();
