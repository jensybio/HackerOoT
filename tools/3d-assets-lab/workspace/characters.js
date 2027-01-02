// Only geometry changes go through the conversion cache.
export function geometryKey(rows, body, head){
  const base=rows.find(row=>row.key===body);
  return head===base.head.dl?body:body+'@'+head;
}

export function paint(materials, dyes, colors){
  for(const material of materials){
    const channel=dyes[material.name];
    if(channel)material.color.set(colors[channel-8]??'#ffffff');
  }
}

export function characterPanel($, open){
  let current, requested;
  const controls=$('characterControls');
  function bind(status,materials){
    const spec=status.asset.character;
    $('characterView').disabled=!spec;
    const pending=requested;
    requested=null;
    controls.replaceChildren();
    current=null;
    if(!spec)return;
    const rows=spec.presets, body=status.asset.id, head=spec.head.dl;
    const dyes=status.current.preview_materials?.dyes??{};
    const channels=new Set([...materials].map(m=>dyes[m.name]).filter(Boolean));
    const original=rows.find(r=>r.key===body && r.head.dl===head);
    const state=pending?.key===status.geometry?pending:{
      key:status.geometry, linked:!!original, preset:original??rows.find(r=>r.key===body)
    };
    state.colors??=[...state.preset.colors];
    function change(next){
      if(next.key===status.geometry){
        requested=next;
        bind(status,materials);
      }else if(open(next.key)){
        requested=next;
        controls.disabled=true;
      }
    }
    function choose(row){
      change({key:state.linked?geometryKey(rows,row.key,row.head.dl):state.key,
              linked:state.linked,preset:row});
    }
    function select(label,entries,value,fn){
      const field=document.createElement('label'), picker=document.createElement('select');
      for(const [id,title] of entries)picker.add(new Option(title,id));
      picker.value=value;
      picker.onchange=()=>fn(picker.value);
      field.append(label,picker);
      controls.append(field);
      return picker;
    }
    const link=document.createElement('input'), caption=document.createElement('label');
    link.type='checkbox';
    link.checked=state.linked;
    link.onchange=()=>{
      const preset=state.preset;
      change({linked:link.checked,preset,colors:link.checked?[...preset.colors]:state.colors,
              key:link.checked?geometryKey(rows,preset.key,preset.head.dl):state.key});
    };
    caption.className='character-link';
    caption.append(link,'Link Character Assets');
    controls.append(caption);
    select('Character',rows.map(r=>[r.label,r.label]),state.preset.label,
      label=>choose(rows.find(r=>r.label===label)));
    const bodies=new Map(rows.map(r=>[r.key,r.body.replace('object_','')+' · '+r.key.split('/')[1].replace(/^g|Skel$/g,'')]));
    const heads=new Map(rows.map(r=>[r.head.dl,r.head.label]));
    select('Body',bodies,body,key=>change({...state,key:geometryKey(rows,key,head)})).disabled=state.linked;
    select('Head',heads,head,dl=>change({...state,key:geometryKey(rows,body,dl)})).disabled=state.linked;
    const bar=document.createElement('div');
    bar.className='color-mixer';
    if(channels.size)bar.append('Color Mixer');
    const apply=()=>paint(materials,dyes,state.colors);
    apply();
    for(const segment of [...channels].sort((a,b)=>a-b)){
      const i=segment-8;
      const label=document.createElement('label'), input=document.createElement('input');
      input.type='color';
      input.value=state.colors[i]??'#ffffff';
      input.oninput=()=>{state.colors[i]=input.value;apply();};
      label.append(spec.family==='Ko'?['Tunic','Boots'][i]:'Env 0'+segment.toString(16).toUpperCase(),input);
      bar.append(label);
    }
    if(channels.size){
      const reset=document.createElement('button');
      reset.textContent='Reset colors';
      reset.onclick=()=>choose(state.preset);
      bar.append(reset);
    }else bar.append('No costume color segments on this model.');
    controls.append(bar);
    const note=document.createElement('small');
    note.textContent=(state.linked?'':'Character changes colors only while unlinked. ')+
      'Preview only · '+spec.head.dl;
    controls.append(note);
    current=()=>{requested=state;bind(status,materials);};
    controls.disabled=false;
  }
  return {bind, busy(value){
    controls.disabled=value;
    if(!value && requested && current)current();
  }};
}
