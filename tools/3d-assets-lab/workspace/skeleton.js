import {Vector3, MathUtils} from 'three';

// Keep skin indices separate from traversal order. Several mesh primitives
// can share one skin and a folded pose can put joints at the same pixel.
export function readJoints(model, parser) {
  const joints = [];
  const byBone = new Map();
  model.traverse(mesh => {
    if (!mesh.isSkinnedMesh) return;
    mesh.skeleton.bones.forEach((bone, index) => {
      if (byBone.has(bone)) return;
      const node = parser.associations.get(bone)?.nodes;
      const name = parser.json.nodes[node]?.name || bone.name || 'Joint ' + index;
      const joint = {bone, index, name, children: [], point: new Vector3()};
      joints.push(joint);
      byBone.set(bone, joint);
    });
  });
  for (const joint of joints) {
    let parent = joint.bone.parent;
    while (parent && !byBone.has(parent)) parent = parent.parent;
    joint.parent = byBone.get(parent);
    joint.parent?.children.push(joint);
  }
  return joints;
}

export class SkeletonView {
  constructor(viewport, onPick) {
    this.canvas = viewport.querySelector('#jointOverlay');
    this.ctx = this.canvas.getContext('2d');
    this.joints = [];
    this.mode = 'off';
    this.selected = null;
    const surface = viewport.querySelector('canvas:not(#jointOverlay)');
    let start = null;
    surface.addEventListener('pointerdown', e => {
      start = e.isPrimary && e.button === 0 && this.mode !== 'off' ? e : null;
    });
    surface.addEventListener('pointermove', e => {
      if (start && Math.hypot(e.clientX-start.clientX,e.clientY-start.clientY)>4) start=null;
    });
    surface.addEventListener('pointercancel', () => {start=null;});
    surface.addEventListener('pointerup', e => {
      if (!start || e.pointerId !== start.pointerId) return;
      start=null;
      const rect=surface.getBoundingClientRect();
      const joint=this.pick(e.clientX-rect.left,e.clientY-rect.top);
      if (joint) onPick(joint);
    });
  }
  bind(model, parser) {
    this.model=model;
    this.joints=readJoints(model,parser);
    this.selected=null;
    this.setMode(this.joints.length ? this.mode : 'off');
  }
  setMode(mode) {
    this.mode=mode;
    this.canvas.hidden=mode==='off';
    this.model.visible=mode!=='only';
  }
  pick(x,y) {
    const distance=j=>Math.hypot(j.x-x,j.y-y);
    const hits=this.joints.filter(j=>j.visible && distance(j)<=10)
      .sort((a,b)=>distance(a)-distance(b) || a.point.z-b.point.z);
    if (!hits.length) return null;
    const near=hits.filter(j=>distance(j)<=distance(hits[0])+2);
    return near[(near.indexOf(this.selected)+1)%near.length];
  }
  draw(camera) {
    if (this.mode==='off') return;
    const canvas=this.canvas, ctx=this.ctx;
    const w=canvas.clientWidth,h=canvas.clientHeight;
    if (!w || !h) return;
    const dpr=Math.min(window.devicePixelRatio || 1,2);
    const width=Math.round(w*dpr),height=Math.round(h*dpr);
    if (canvas.width!==width || canvas.height!==height) {
      canvas.width=width;
      canvas.height=height;
    }
    ctx.setTransform(dpr,0,0,dpr,0,0);
    ctx.clearRect(0,0,w,h);
    for (const j of this.joints) {
      j.point.setFromMatrixPosition(j.bone.matrixWorld).project(camera);
      j.visible=j.point.z>=-1 && j.point.z<=1;
      j.x=(1+j.point.x)*w/2;
      j.y=(1-j.point.y)*h/2;
    }
    ctx.lineCap='round';
    for (const j of this.joints) {
      if (!j.visible || !j.parent?.visible) continue;
      ctx.beginPath();
      ctx.moveTo(j.parent.x,j.parent.y);
      ctx.lineTo(j.x,j.y);
      ctx.lineWidth=5;
      ctx.strokeStyle='#101e29cc';
      ctx.stroke();
      ctx.lineWidth=2.5;
      ctx.strokeStyle=j===this.selected?'#ffbf57':'#7cead2';
      ctx.stroke();
    }
    for (const j of this.joints) if(j.visible && j!==this.selected)this.dot(j,false);
    if (this.selected?.visible) this.dot(this.selected,true);
  }
  dot(j, selected) {
    const ctx=this.ctx;
    ctx.beginPath();
    ctx.arc(j.x,j.y,selected?6:4,0,Math.PI*2);
    ctx.fillStyle=selected?'#ffbf57':'#baffee';
    ctx.fill();
    ctx.lineWidth=1.6;
    ctx.strokeStyle='#12212b';
    ctx.stroke();
  }
}

export function jointDetails(joint) {
  const format=(values,digits)=>values.map(n=>Number(n.toFixed(digits))).join(', ');
  const {bone,parent}=joint;
  return [
    ['GLB joint index',joint.index],
    ['Parent',parent?.name ?? 'Root'],
    ['Local position (XYZ)',format(bone.position.toArray(),5)],
    ['Local rotation (XYZ °)',format(bone.rotation.toArray().slice(0,3).map(MathUtils.radToDeg),2)]
  ];
}
