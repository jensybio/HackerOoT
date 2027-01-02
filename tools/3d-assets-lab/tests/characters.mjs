import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
const code=readFileSync(new URL('../workspace/characters.js',import.meta.url),'utf8');
const {characterPanel}=await import('data:text/javascript;base64,'+Buffer.from(code).toString('base64'));
function element(){
  return {children:[],append(...items){this.children.push(...items);},
    add(item){this.append(item);},replaceChildren(){this.children=[];}};
}
globalThis.document={createElement:element};
globalThis.Option=class {constructor(label,value){Object.assign(this,{label,value});}};
const ui={characterControls:element(),characterView:element()};
const requests=[];
const panel=characterPanel(id=>ui[id],key=>requests.push(key));
const presets=['red','blue','green'].map((label,i)=>({
  label,key:'body/rig',colors:['#'+['ff0000','0000ff','00ff00'][i]],
  body:'object_body',head:{dl:i===2?'other':'base',label:'head'}}));
const status={geometry:'body/rig',asset:{character:{presets,head:presets[0].head},id:'body/rig'},
  current:{preview_materials:{dyes:{cloth:8}}}};
let color;
const materials=[{name:'cloth',color:{set(value){color=value;}}},{name:'skin'}];
panel.bind(status,materials);
const field=i=>ui.characterControls.children[i].children.at(-1);
const change=(i,value)=>{const f=field(i);f.value=value;f.onchange();};
assert.equal(color,'#ff0000');
change(1,'blue');
assert.equal(color,'#0000ff');
assert.equal(requests.length,0);
const input=ui.characterControls.children[4].children[1].children[1];
input.value='#abcdef';input.oninput();
assert.equal(color,'#abcdef');
field(4).onclick();
assert.equal(color,'#0000ff');
const link=ui.characterControls.children[0].children[0];
link.checked=false;link.onchange();
change(1,'green');
assert.equal(requests.length,0);
assert.equal(color,'#00ff00');
change(3,'other');
assert.deepEqual(requests,['body/rig@other']);
status.asset.character.head=presets[2].head;
panel.bind({...status,geometry:requests[0]},materials);
assert.equal(color,'#00ff00');
assert.equal(field(3).disabled,false);
change(3,'base');
panel.busy(true);
panel.busy(false);
assert.equal(field(3).value,'other');
assert.equal(color,'#00ff00');
assert.equal(field(3).disabled,false);
console.log('Linked settings, color edits, reset and independent head selection passed');
