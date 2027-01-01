const $ = id => document.getElementById(id);
const reference = 'object_zoraban_girl/gZorabanGirlSkel';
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
    if(id==='category' && !input.value)input.value='All';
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

export function createLibrary(inspect, openReference) {
  let index, packages=new Map(), active=fallback, selected, resource, mode='models';
  let selectedButton, resourceButton, cache;
  const expanded=new Set(), groups=new Set();
  for(const id of ['modelSearch','objectSearch','category'])persist(id);

  function highlight(old, next) {
    old?.setAttribute('aria-pressed','false');
    next.setAttribute('aria-pressed','true');
    return next;
  }
  function status(state) {
    cache=state;
    const mark=$('referenceCache');
    if(!mark || !state)return;
    const {current,building,stale,error}=state;
    mark.replaceChildren(node('span',current&&!stale?'cached':'',building?'◌':current?'●':'○'));
    const alert=error || current?.warning || (stale?'Source changed':'');
    if(alert)mark.append(node('span','issue','⚠'));
    mark.title=[building?'Converting':current?'Cached':'Not cached',alert].filter(Boolean).join(' · ');
    mark.setAttribute('aria-label',mark.title);
  }
  function drawModels() {
    const query=$('modelSearch').value.trim().toLowerCase(), category=$('category').value;
    const list=$('models'), fragment=document.createDocumentFragment();
    let count=0;
    const models=index?.models ?? [];
    const entries=models.some(m=>m.key===reference)?models:[fallback,...models];
    for(const model of entries){
      if(category!=='All' && model.category!==category)continue;
      if(!matches(query,model.name,model.symbol,model.package,packages.get(model.package)?.id))continue;
      const isRef=model.key===reference;
      const row=button('asset-row',undefined,()=>{
        active=model;
        selectedButton=highlight(selectedButton,row);
        inspect();
      });
      if(isRef){
        row.id='asset';
        row.ondblclick=openReference;
        row.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();row.click();openReference();}};
      }
      const title=node('span','asset-title',model.name);
      title.append(node('small','',model.package));
      const mark=node('span','cache-mark',isRef?'○':'—');
      if(isRef)mark.id='referenceCache';
      else mark.title='Indexed only · preview unavailable';
      const pkg=packages.get(model.package);
      if(!isRef && pkg && (pkg.issues.length || !hasSource(pkg))){
        mark.append(node('span','issue','⚠'));
        mark.title=pkg.issues[0] || 'No local C source found';
      }
      row.title=model.symbol+' · '+(isRef?'Double-click or Enter to frame preview':'Inspect metadata only');
      row.append(title,node('span','asset-type',model.category),mark);
      row.setAttribute('aria-pressed',String(model===active));
      if(model===active)selectedButton=row;
      fragment.append(row);
      count++;
    }
    $('modelCount').textContent=count+' models';
    if(!count)fragment.append(node('div','library-empty','No matching models'));
    list.replaceChildren(fragment);
    status(cache);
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
    if(mode==='models' && active.key===reference)return null;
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
      ['Preview','Indexed only · monitor remains on Zoraban Girl'],
      ['Category',active.category],[active.kind,active.symbol],
      ...active.related.slice(1).map(name=>['Associated package',name]),
      ...(pkg?sourceRows(pkg):[])
    ]};
  }
  function show(next){
    const changed=mode!==next;
    mode=next;
    $('indexNote').hidden=mode==='hierarchy';
    $('cacheState').parentElement.hidden=active.key!==reference;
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
  $('modelSearch').oninput=$('category').onchange=drawModels;
  $('objectSearch').oninput=$('related').onchange=()=>drawObjects();
  $('rescan').onclick=scan;
  drawModels();
  scan();
  return {details,show,status, inspectingPreview:()=>mode==='hierarchy' || (mode==='models' && active.key===reference)};
}
