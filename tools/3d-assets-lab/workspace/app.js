import {Preview} from './preview.js';
const $=id=>document.getElementById(id);
AssetsWorkspace.initLayout($('workspace'));
let preview=null, loaded=null, pending=null, loadingError=null, retry=false, lastStatus=null, metadataGeneration=undefined;
const controls=['solid','wire','textured','persp','ortho','view','frame','resetCam','grid','axes','navMode','panHandle','zoomHandle'];
function message(text){$('viewMessage').textContent=text;$('viewMessage').hidden=!text;}
function pressed(id,value){$(id).setAttribute('aria-pressed',String(value));}
function state(text,kind){$('engineState').textContent=text;$('statusDot').className=kind||'';}
try {
  preview=new Preview($('viewport'),()=>{$('view').value='free';});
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
  $('viewInfo').textContent={solid:'Solid',wire:'Wireframe',textured:'Approximate materials'}[mode];
}
for(const id of ['solid','wire','textured'])$(id).onclick=()=>{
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
  $('metadata').replaceChildren(...values.flatMap(([label,value])=>{
    const dt=document.createElement('dt'),dd=document.createElement('dd');dt.textContent=label;dd.textContent=String(value??'—');return [dt,dd];
  }));
}
async function request(path,options){const response=await fetch(path,{cache:'no-store',...options});if(!response.ok&&response.status!==409)throw Error('HTTP '+response.status);return response.json();}
function render(status){
  lastStatus=status;const {asset,current,building,stale,error}=status;
  const meta=current?.generation||null;
  if(metadataGeneration!==meta){rows(asset,current);metadataGeneration=meta;}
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
      pending=null;if(ok){loaded=generation;$('viewport').dataset.generation=generation;loadingError=null;message('');render(lastStatus);}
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
