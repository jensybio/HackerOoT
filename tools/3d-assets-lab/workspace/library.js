const $ = id => document.getElementById(id);
export const reference = 'object_zoraban_girl/gZorabanGirlSkel';
const fallback = {key:reference, package:'object_zoraban_girl', name:'Zoraban Girl',
  category:'NPCs', symbol:'gZorabanGirlSkel', kind:'Skeleton', related:['object_zoraban_girl']};

function node(tag, cls, text) {
  const el=document.createElement(tag);
  el.className=cls;
  if(text!==undefined)el.textContent=text;
  return el;
}
function button(cls, text, click) {
  const el=node('button',cls,text);
  el.onclick=click;
  return el;
}
function persist(id) {
  const input=$(id), key='hob.3dassetslab.'+id;
  try {
    const saved=localStorage.getItem(key);
    if(saved!==null)input.value=saved;
    if((id==='category'||id==='modelType') && !input.value)input.value='All';
  }catch{}
  input.addEventListener('input',()=>{try{localStorage.setItem(key,input.value);}catch{}});
}
function matches(query,...fields) {
  return fields.join(' ').toLowerCase().includes(query);
}
function hasSource(pkg) {
  return pkg.sources.some(f=>f.endsWith('.c'));
}
function sourceRows(pkg) {
  return [
    ['Package',pkg.name],['Object ID',pkg.id || 'Unregistered'],['Enum',pkg.enum],
    ['Source',hasSource(pkg)?'C file found':pkg.xml?'XML only · no C file':'No C file found'],
    ...Object.entries(pkg.counts),['PNG files',pkg.images.length],
    ...pkg.sources.map(path=>['Source file',path]),
    ...(pkg.xml?[['Description','assets/xml/objects/'+pkg.name+'.xml']]:[]),
    ...pkg.issues.map(issue=>['Warning',issue])
  ];
}

export function createLibrary(inspect, openModel) {
  let index, packages=new Map(), active=fallback, selected, resource, mode='models';
  let selectedButton, resourceButton, busy=false, displayed=null;
  const states=new Map(), marks=new Map();
  const favoriteKey='hob.3dassetslab.favorites.v1';
  const favorites=new Set();
  const filter=$('favoritesOnly');
  try{
    const saved=JSON.parse(localStorage.getItem(favoriteKey));
    if(Array.isArray(saved))for(const key of saved)if(typeof key==='string')favorites.add(key);
  }catch{}
  const favoritesOnly=()=>filter.getAttribute('aria-pressed')==='true';
  filter.onclick=()=>{
    filter.setAttribute('aria-pressed',String(!favoritesOnly()));
    drawModels();
  };
  const expanded=new Set(), groups=new Set();
  for(const id of ['modelSearch','objectSearch','category','modelType'])persist(id);

  function highlight(old, next) {
    old?.setAttribute('aria-pressed','false');
    next.setAttribute('aria-pressed','true');
    return next;
  }
  const supported=model=>model.key===reference || model.previewable;
  function paint(model){
    const entry=marks.get(model.key);
    if(!entry)return;
    const {row,mark}=entry;
    row.classList.toggle('on-monitor',displayed===model.key);
    const state=states.get(model.key)??{};
    const issue=state.error || state.warning ||
      packages.get(model.package)?.issues[0] || (model.blocked?.startsWith('Missing')?model.blocked:'');
    const icon=!supported(model)?'—':state.building?'◌':state.stale?'◐':state.cached?'●':'○';
    const title=model.blocked || (state.building?'Converting':state.stale?'Source changed · reopen to refresh':state.cached?'Cached':'Not cached');
    mark.replaceChildren(node('span',state.cached&&!state.stale?'cached':'',icon));
    if(issue)mark.append(node('span','issue','⚠'));
    mark.title=[title,issue].filter(Boolean).join(' · ');
    mark.setAttribute('aria-label',mark.title);
  }
  function footer(){
    const state=states.get(active.key)??{};
    $('openModel').disabled=$('rebuild').disabled=busy || !supported(active);
    $('cacheState').textContent=active.blocked || (state.building?'Converting…':state.error?'Preview failed':
      state.stale?'Source changed':state.cached?(state.warning?'Cached · warning':'Cached'):'Not cached');
  }
  function status(state, shown, locked){
    const key=state.key??reference;
    const previous=displayed;
    displayed=shown;
    busy=locked;
    // A custom head cache is separate from the base model.
    if(!state.geometry || state.geometry===key)states.set(key,{cached:!!state.current,warning:state.current?.warning,
                    error:state.error,building:state.building,stale:state.stale});
    for(const id of new Set([previous,displayed,key])){
      const entry=marks.get(id);
      if(entry)paint(entry.model);
    }
    footer();
  }
  $('openModel').onclick=()=>openModel(active.key);
  $('rebuild').onclick=()=>openModel(active.key,true);
  function drawModels() {
    const query=$('modelSearch').value.trim().toLowerCase(), category=$('category').value;
    const list=$('models'), fragment=document.createDocumentFragment();
    marks.clear();
    let count=0;
    const type=$('modelType').value;
    const models=index?.models ?? [];
    const entries=models.some(m=>m.key===reference)?models:[fallback,...models];
    for(const model of entries){
      if(favoritesOnly() && !favorites.has(model.key))continue;
      if(type==='Static preview'){
        if(model.kind!=='Display list' || !supported(model))continue;
      }else if(type!=='All' && type!==model.kind)continue;
      if(category!=='All' && model.category!==category)continue;
      if(!matches(query,model.name,model.symbol,model.package,packages.get(model.package)?.id,model.alias))continue;
      const isRef=model.key===reference;
      const row=button('asset-row',undefined,()=>{
        active=model;
        selectedButton=highlight(selectedButton,row);
        inspect();
      });
      if(isRef)row.id='asset';
      const open=()=>{if(!busy && supported(model))openModel(model.key);};
      row.ondblclick=open;
      row.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();if(!e.repeat){row.click();open();}}};
      const title=node('span','asset-title',model.name);
      title.append(node('small','',model.package));
      const mark=node('span','cache-mark');
      if(isRef)mark.id='referenceCache';
      marks.set(model.key,{model,row,mark});
      paint(model);
      row.title=model.symbol+' · '+(model.blocked || 'Double-click or Enter to open');
      row.append(title,node('span','asset-type',model.category),mark);
      row.setAttribute('aria-pressed',String(model===active));
      if(model===active)selectedButton=row;
      const line=node('div','model-line');
      const star=button('favorite','',()=>{
        if(favorites.has(model.key))favorites.delete(model.key);
        else favorites.add(model.key);
        try{localStorage.setItem(favoriteKey,JSON.stringify([...favorites]));}catch{}
        if(favoritesOnly())drawModels();else paintStar();
      });
      function paintStar(){
        const on=favorites.has(model.key);
        star.textContent=on?'★':'☆';
        star.title=on?'Remove from favorites':'Add to favorites';
        star.setAttribute('aria-label','Favorite '+model.name);
        star.setAttribute('aria-pressed',String(on));
      }
      paintStar();
      line.append(star,row);
      fragment.append(line);
      count++;
    }
    $('modelCount').textContent=count+(count===1?' model':' models');
    if(!count)fragment.append(node('div','library-empty',favoritesOnly()?'No matching favorites · turn off ★ to see all matches':'No matching models'));
    list.replaceChildren(fragment);
    footer();
  }

  function drawObjects(reveal=false) {
    const query=$('objectSearch').value.trim().toLowerCase();
    const list=$('objects'), fragment=document.createDocumentFragment();
    let count=0, anchor;
    $('relation').textContent=active.name;
    $('relation').title='Related to '+active.name;
    for(const pkg of packages.values()){
      const related=active.related.includes(pkg.name);
      if($('related').checked && !related)continue;
      const byName=matches(query,pkg.name,pkg.id,pkg.enum);
      const items=byName?pkg.resources:pkg.resources.filter(i=>matches(query,i.name));
      if(!byName && !items.length)continue;
      count++;
      const head=node('div','object-row'+(related?' related':''));
      const children=node('div','children');
      function choose(btn,item){
        selected=pkg;
        resource=item;
        resourceButton=highlight(resourceButton,btn);
        inspect();
      }
      const name=button('name',undefined,()=>choose(name,null));
      name.append(node('small','',pkg.id||'—'),document.createTextNode(pkg.name));
      name.title=related?'Related to '+active.name:pkg.enum||pkg.name;
      if(pkg===selected && !resource)resourceButton=highlight(resourceButton,name);
      if(pkg.name===active.package)anchor=head;
      function populate(){
        if(children.childElementCount)return;
        for(const group of Object.keys(pkg.counts)){
          const members=items.filter(i=>i.group===group);
          if(!members.length)continue;
          const key=pkg.name+'/'+group;
          const details=node('details','');
          details.append(node('summary','',group+' · '+members.length));
          function fill(){
            if(details.childElementCount>1)return;
            for(const item of members){
              const btn=button('resource',item.name,()=>choose(btn,item));
              if(resource===item)resourceButton=highlight(resourceButton,btn);
              details.append(btn);
            }
          }
          if(!byName || groups.has(key)){fill();details.open=true;}
          details.ontoggle=()=>{
            if(!details.isConnected)return;
            if(details.open){fill();if(byName)groups.add(key);}
            else groups.delete(key);
          };
          children.append(details);
        }
      }
      function expand(on){
        children.hidden=!on;
        toggle.textContent=on?'▾':'▸';
        toggle.setAttribute('aria-expanded',String(on));
        if(on)populate();
      }
      const toggle=button('expand','',()=>{
        if(children.hidden)expanded.add(pkg.name);else expanded.delete(pkg.name);
        expand(children.hidden);
      });
      toggle.setAttribute('aria-label','Expand '+pkg.name);
      toggle.disabled=!items.length;
      expand(items.length>0 && (!byName || expanded.has(pkg.name)));
      head.append(toggle,name);
      if(pkg.issues.length || !hasSource(pkg)){
        const warning=node('span','issue','⚠');
        warning.title=pkg.issues[0] || 'No local C source found';
        head.append(warning);
      }
      fragment.append(head,children);
    }
    $('objectCount').textContent=count+' packages';
    if(!count)fragment.append(node('div','library-empty','No matches · check search and Related only'));
    list.replaceChildren(fragment);
    if(reveal && anchor)anchor.scrollIntoView({block:'nearest'});
  }

  function details(){
    if(mode==='models' && active.key===(displayed??reference))return null;
    if(mode==='objects'){
      if(!selected)return {title:'Objects',rows:[['Index','No package selected']]};
      if(resource)return {title:resource.name,rows:[
        ['Package',selected.name],['Type',resource.type],['Definition',resource.defined?'C initializer found':'Not verified'],
        ...resource.files.map(file=>['Declared in',file])
      ]};
      return {title:selected.name,rows:sourceRows(selected)};
    }
    const pkg=packages.get(active.package);
    return {title:active.name,rows:[
      ['Preview',active.blocked || (states.get(active.key)?.cached?'Cached':'Double-click or Enter to open')],
      ...[states.get(active.key)?.error].filter(Boolean).map(e=>['Error',e]),
      ['Category',active.category],[active.kind,active.symbol],
      ...active.related.slice(1).map(name=>['Associated package',name]),
      ...(pkg?sourceRows(pkg):[])
    ]};
  }
  function show(next){
    const changed=mode!==next;
    mode=next;
    $('indexNote').hidden=mode==='hierarchy';
    footer();
    if(next==='objects' && changed){
      selected=packages.get(active.package);
      resource=null;
      drawObjects(true);
    }
  }
  async function scan(){
    $('rescan').disabled=true;
    $('indexNote').textContent='Scanning sources…';
    try {
      const response=await fetch('/api/library',{cache:'no-store'});
      const data=await response.json();
      if(!response.ok)throw Error(data.error||'HTTP '+response.status);
      index=data;
      for(const model of index.models)if(model.cache)states.set(model.key,model.cache);
      packages=new Map(index.objects.map(p=>[p.name,p]));
      active=index.models.find(m=>m.key===active.key)??fallback;

      selected=packages.get(selected?.name)??packages.get(active.package);
      resource=null;
      const s=index.summary;
      $('indexNote').textContent=s.registered+' registered · '+s.with_c+' packages with C · '+s.candidates+' candidates'+
        (s.issues?' · ⚠ '+s.issues+' packages with issues':'')+
        (index.warnings.length?' · ⚠ '+index.warnings.join(' · '):'');
      $('report').disabled=false;
      drawModels();
      drawObjects(mode==='objects');
      inspect();
    }catch(error){$('indexNote').textContent='⚠ Index unavailable · '+error.message;}
    finally{$('rescan').disabled=false;}
  }
  $('report').onclick=()=>{
    const link=document.createElement('a');
    link.href=URL.createObjectURL(new Blob([JSON.stringify(index,null,2)],{type:'application/json'}));
    link.download='asset-index.json';
    link.click();
    setTimeout(()=>URL.revokeObjectURL(link.href),1000);
  };
  $('modelType').onchange=$('modelSearch').oninput=$('category').onchange=drawModels;
  $('objectSearch').oninput=$('related').onchange=()=>drawObjects();
  $('rescan').onclick=scan;
  drawModels();
  scan();
  return {details,show,status, selectBody(key){
    const model=index?.models.find(m=>m.key===key);
    if(model && active!==model){active=model;drawModels();}
  }, selectedKey:()=>mode==='models'?active.key:null};
}
