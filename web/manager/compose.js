// SPDX-License-Identifier: GPL-3.0-only
// Drafts never replace the library. The engine auditions an isolated virtual M01.
let draft=null,canCreate=false,canEdit=false,canSections=false,canLengths=false,canOrder=false,canVariants=false;
// Keep these indices in step with the firmware length codes. Zero is legacy.
const lengthOptions=[
  ['Default','Off',2,4,8,16],['Default','Auto',4,8,12,16,24,32],
  ['Default','Off',2,4,8],['Default',4,8,12,16],
  ['Default','Off',4,8,12,16],['Default','Off',1,2],
  ['Default',2,3,4,8],['Default','Off',4,8,12,16,24,32]
];
const factory=catalogue(mod,new Map()),builder=engine(mod,new Map());
const genres=[...new Set(factory.map(r=>r.genre))];
const readMem=(ptr,n)=>new Uint8Array(builder.memory.buffer,ptr,n).slice();
const emptyBanks=[0,1].map(i=>readMem(builder.empty_bank(i),builder.bank_size()));
const defaults=src=>Array.from(readMem(builder.draft_default(src),builder.draft_size()));
const defaultOrder=[0,1,2,3,1,2,3,7,4,5,3,6],maxOrder=24;
const orderOffsets=Array.from({length:12},(_,i)=>builder.order_byte(i));
function readOrder(record){
  const b=orderOffsets.map(i=>record[i]);
  if(b[0]!==0x52||b[1]!==0xb2||!b[2]||b[2]>maxOrder)return [];
  return Array.from({length:b[2]},(_,i)=>{
    const j=3+(3*i>>3);
    return ((b[j]|b[j+1]<<8)>>(3*i%8))&7;
  });
}
function writeOrder(record,order){
  const b=new Uint8Array(12);
  if(order.length)b.set([0x52,0xb2,order.length]);
  order.forEach((p,i)=>{
    const j=3+(3*i>>3),bits=p<<(3*i%8);
    b[j]|=bits;if(j<11)b[j+1]|=bits>>8;
  });
  orderOffsets.forEach((off,i)=>record[off]=b[i]);
}
function enabledPart(src,lengths,p){
  const k=lengths?.[p]||0;
  return lengthOptions[p][k]!=='Off'&&(k!==0||factory[src].genre!=='BLUES'||(p!==2&&p!==4));
}
function labelOptions(field){
  const names=[];
  for(let i=0;i<32;i++){
    const p=builder.draft_label(field,i);
    if(!p)break;
    if (field===7 && i===6) { names.length++; continue; } // Keep old draft IDs after Bridge.
    names.push(textAt(builder,p));
  }
  return names;
}
// The original record is immutable. Each edit overlays only fields that differ
// from the decoded baseline. A file or backup can never authorize Update.
// Twelve bytes for 24 signed transpositions, then variable-length
// [one-based step, count, chord cells...] records. Mirrors variant_io.
function encodeVariants(v=[],order=[]){
  const list=order?.length?order:defaultOrder,bytes=Array(12).fill(0);
  if(!Array.isArray(v)||v.length>maxOrder)throw Error('Invalid variations.');
  v.forEach((item,i)=>{
    if(item===null)return;
    const {shift,notes}=item;
    if(i>=list.length||!Number.isInteger(shift)||Math.abs(shift)>6)throw Error('Invalid step key.');
    bytes[i>>1]|=(shift&15)<<(4*(i%2));
    if(!notes)return;
    const verse=list[i]===1;
    if(!Array.isArray(notes)||!(notes[0]&7)||notes.length>16||(verse&&notes.length!==8)||
       notes.some(x=>!Number.isInteger(x)||x<0||x>(verse?255:63)))throw Error('Invalid unique chords.');
    bytes.push(i+1,notes.length,...notes);
  });
  if(bytes.length>58)throw Error('Unique chord memory full. Switch another step to shared chords first.');
  return bytes;
}
function decodeVariants(e){
  const b=new Uint8Array(e.memory.buffer,e.variant_buffer(),58),v=[];
  for(let i=0;i<24;i++){
    const shift=(b[i>>1]>>(4*(i%2))&15);
    if(shift)v[i]={shift:shift>7?shift-16:shift};
  }
  for(let j=12;j<58&&b[j];){
    const i=b[j++]-1,n=b[j++];
    v[i]={shift:v[i]?.shift||0,notes:Array.from(b.slice(j,j+n))};
    j+=n;
  }
  return Array.from(v,x=>x||null);
}
function editingBase(base,voice=0){
  if(base.length!==builder.row_size()||!Number.isInteger(voice)||voice<0||voice>7)
    throw Error('Invalid source record.');
  const editor=engine(mod,new Map());
  new Uint8Array(editor.memory.buffer,editor.edit_buffer(),base.length).set(base);
  if(!editor.edit_decode(voice))throw Error('Cannot edit this song format.');
  const initial=Array.from(new Uint8Array(editor.memory.buffer,editor.draft_data(),editor.draft_size()));
  const variants=decodeVariants(editor);
  return {base,voice,editor,initial,variants,originalVariants:structuredClone(variants)};
}
function readArrangement(r,data){
  const e=engine(mod,data);
  if(!e.edit_source(r.id))throw Error('Could not read this arrangement.');
  const base=new Uint8Array(e.memory.buffer,e.edit_buffer(),e.row_size()).slice();
  if(base[0]!==r.src+1)throw Error('Invalid source piece.');
  const source=editingBase(base,e.edit_voice());
  source.globals=data.get(4);
  if(r.m){
    source.order=readOrder(base);source.originalOrder=source.order.slice();
    source.chart=readChart(data.get(r.m<=9?28:29),(r.m-1)%9);
    source.originalChart=source.chart.slice();
    source.lengths=readLengths(data.get(r.m<=9?28:29),(r.m-1)%9);
    source.originalLengths=source.lengths.slice();
  }
  source.jamPages=new Map();
  if(r.jam){
    for(const id of [30,33]){
      const h=data.get(id);
      if(!h||h[10]!==r.src||h[11]!==r.m||!(h[8]||h[9]))continue;
      const ids=[id];
      if(r.jam.notes.length>700)ids.push(id+1+h[14]);
      for(const key of ids){
        const page=data.get(key).slice();
        page[11]=1; // Only the isolated preview is mapped to M01.
        source.jamPages.set(key,page);
      }
    }
    source.jam=r.jam;
  }
  return source;
}
function packDraft(values,source){
  if(!Array.isArray(values)||values.length!==builder.draft_size()||values.some(n=>!Number.isInteger(n)||n<0||n>255))throw Error('Invalid song parameters.');
  const e=source?.editor||builder;
  new Uint8Array(e.memory.buffer,e.draft_data(),values.length).set(values);
  const ptr=source?.editor?e.edit_pack():e.draft_pack();
  if(!ptr)throw Error('Check tempo, seed, band settings and first chord.');
  const data=encodeVariants(source?.variants,source?.order);
  const buf=new Uint8Array(e.memory.buffer,e.variant_buffer(),58);
  buf.fill(0);buf.set(data);
  if(!e.variant_apply())throw Error('Cannot store these variations safely.');
  const bank=new Uint8Array(e.memory.buffer,ptr,e.bank_size()).slice();
  if(source?.order){
    const list=source.order;
    if(!Array.isArray(list)||list.length>maxOrder||list.some(p=>!Number.isInteger(p)||p<0||p>=8))throw Error('Invalid song order.');
    if(list.length&&!list.some(p=>enabledPart(values[0],source.lengths,p)))throw Error('Keep at least one section enabled.');
    const record=bank.subarray(8,8+e.row_size());
    if(list.length||readOrder(record).length)writeOrder(record,list);
  }
  const preview=new Map(source?.jamPages);
  preview.set(28,(source?.chart?.some(Boolean)||source?.lengths?.some(Boolean))?putChart(bank,0,chartBytes(source.chart||[]),source.lengths):bank);
  if(source?.globals)preview.set(4,source.globals);
  return {preview,record:bank.slice(8,8+e.row_size()),empty:emptyBanks};
}
function checkTitle(title){
  if(typeof title!=='string'||!title.trim()||!/^[ -~]{1,12}$/.test(title))throw Error('Enter a name of 1–12 printable ASCII characters.');
  return title.trim();
}
const snapshot=()=>JSON.stringify([draft.title,draft.values,draft.chart,draft.lengths,draft.order,draft.variants]);
const draftDirty=()=>draft&&draft.saved!==snapshot();
const seedValue=v=>v[16]+256*v[17];
function setSeed(v,n){v[16]=n&255;v[17]=n>>8}
function draftControls(){
  $('newSong').disabled=$('openSong').disabled=busy;
  $('open').disabled=busy||!!draft;
  $('backup').hidden=$('sync').hidden=!!draft;
  $('studio').inert=$('chords').inert=busy;
  if(!draft)return;
  const sel=$('destination'),previous=sel.value;
  sel.replaceChildren();
  if(connected&&canCreate)for(let i=1;i<=18;i++)if(slotFree(objects,i))sel.add(new Option('M'+pad2(i)+' · Empty',i));
  if([...sel.options].some(o=>o.value===previous))sel.value=previous;
  const why=!connected?'Connect FM-1 to send this song.':needsVariants()&&!canVariants?'Unique chords and step keys require v0.9.8 firmware.':needsOrder()&&!canOrder?'Custom order requires the updated FM-1 firmware.':needsLengths()&&!canLengths?'Section lengths require the updated FM-1 firmware.':needsSections()&&!canSections?'Custom sections need the section-enabled FM-1 firmware.':draft.base&&!canEdit?'Editing requires v0.9.8 firmware.':!canCreate?'Send requires compatible firmware.':changed?'Sync pending names first.':'';
  const target=draft.target;
  const update=$('updateSong');
  update.hidden=!target;
  update.disabled=busy||!!why||!draftDirtyComparedToSlot();
  update.textContent='Update M'+pad2(target);
  sel.hidden=!!why||!sel.length;
  $('sendSong').textContent=draft.base?'Save As · New M slot':'Send to FM-1';
  $('sendSong').className=target?'dark':'gold';
  $('sendSong').disabled=busy||!!why||!sel.length;
  $('sendHint').textContent=why||(!sel.length?'No free slots for a copy. ':'')+'Stop the FM-1. A backup downloads before writing.';
  $('jamWarning').hidden=!draft.jam;
  $('jamWarning').textContent=(timingChanged()?'JAM notes keep their original times and may no longer line up. ':'')+(target?'Update keeps your JAM. ':'')+'Save As copies the arrangement only. '+(harmonyChanged()?'Check the recorded notes against the new chords and key.':'Your recording stays with the original song.');
}
function needsVariants(){return draft.variants.some(Boolean)||draft.originalVariants.some(Boolean)}
function needsOrder(){return draft.order.length||draft.originalOrder.length}
function needsLengths(){return draft.lengths.some(Boolean)||draft.originalLengths.some(Boolean)}
function timingChanged(){
  return !sameBytes(draft.order,draft.originalOrder)||!sameBytes(draft.lengths,draft.originalLengths)||(draft.lengths[1]===1&&draft.initial&&draft.values.some((v,i)=>((i>=34&&i<42)||(i>=18&&i<26))&&v!==draft.initial[i]));
}
function needsSections(){return draft.chart.some(Boolean)||draft.originalChart.some(Boolean)}
function harmonyChanged(){
  return JSON.stringify(draft.variants)!==JSON.stringify(draft.originalVariants)||!sameBytes(draft.chart,draft.originalChart)||draft.initial&&draft.values.some((v,i)=>(i===1||i===2||(i>=18&&i<42))&&v!==draft.initial[i]);
}
function draftDirtyComparedToSlot(){
  return draft.target&&(draft.title!==draft.originalName||!sameBytes(draft.lengths,draft.originalLengths)||!sameBytes(draft.chart,draft.originalChart)||!sameBytes(draft.base,draft.record));
}
function invalidateDraft(){
  stopPreview();clearRender();
  $('generate').textContent='Load Song';
  $('empty').textContent='Load Song to hear the full arrangement and export MIDI or chords.';
  $('empty').hidden=false;$('sheet').hidden=true;
}
function edit(change){
  const prev=snapshot(),cursor=[draft.step,draft.part,draft.slot];
  change(draft.values);
  if(snapshot()===prev)return;
  try{packDraft(draft.values,draft)}
  catch(e){[draft.title,draft.values,draft.chart,draft.lengths,draft.order,draft.variants]=JSON.parse(prev);[draft.step,draft.part,draft.slot]=cursor;status(e.message,true);paintDraft();return}
  draft.past.push({prev,cursor});if(draft.past.length>80)draft.past.shift();
  draft.future=[];paintDraft();
}
function historyStep(from,to){
  if(!from.length)return;
  to.push({prev:snapshot(),cursor:[draft.step,draft.part,draft.slot]});
  const {prev,cursor}=from.pop();
  [draft.title,draft.values,draft.chart,draft.lengths,draft.order,draft.variants]=JSON.parse(prev);
  [draft.step,draft.part,draft.slot]=cursor;
  paintDraft();
}
function field(parent,id,title,value,choices,change,wide=false){
  const l=node('label',title,wide?'wide':'');
  const input=node(Array.isArray(choices)?'select':'input');input.id=id;
  if(Array.isArray(choices))choices.forEach((s,i)=>input.add(new Option(s,i)));
  else Object.assign(input,choices);
  input.value=value;
  input.onchange=()=>{
    if(!input.checkValidity()||input.value===''){input.value=value;status('Check '+title+' and enter a valid value.',true);return}
    try{change(input.type==='text'?checkTitle(input.value):Number(input.value))}
    catch(e){input.value=value;status(e.message,true)}
  };
  l.append(input);$(parent).append(l);return input;
}
function newStyle(src){
  edit(v=>{
    const updated=defaults(src);
    setSeed(updated,seedValue(v));
    draft.values=updated;draft.slot=0;draft.chart.fill(0);draft.lengths.fill(0);draft.order=[];draft.variants=[];draft.step=1;draft.part=1;
  });
}
function renderFields(v){
  $('mainFields').replaceChildren();$('bandFields').replaceChildren();
  field('mainFields','draftTitle','Song name',draft.title,{type:'text',maxLength:12,required:true},t=>edit(()=>draft.title=t),true);
  const g=Math.floor(v[0]/10);
  field('mainFields','draftGenre','Genre',g,genres,i=>newStyle(i*10));
  field('mainFields','draftStyle',draft.base?'Source style':'Style · resets edits',v[0]%10,factory.slice(g*10,g*10+10).map(r=>r.base),i=>newStyle(g*10+i));
  $('draftGenre').disabled=$('draftStyle').disabled=!!draft.base;
  function param(i,name,options,main=false){
    field(main?'mainFields':'bandFields','param'+i,name,i===7&&v[i]===6?2:v[i],options||labelOptions(i),val=>edit(a=>{
      a[i]=val;
      if(i===2&&val>=6)draft.chart=draft.chart.map(x=>(x&7)>5?x-5:x);
      if(i===2&&val>=6)for(let j=18;j<26;j++)if(a[j]>5)a[j]=(a[j]-1)%5+1;
    }));
  }
  const number=(min=0,max=100)=>({type:'number',min,max,required:true});
  param(1,'Key',labelOptions(1),true);
  param(2,'Mode',['Ionian','Dorian','Phrygian','Lydian','Mixolydian','Aeolian','Major pent.','Minor pent.'],true);
  param(3,'Tempo · BPM',number(70,190),true);
  field('mainFields','seed',seedValue(v)?'Seed':'Seed · automatic',seedValue(v),number(draft.initial&&!seedValue(draft.initial)?0:1,9999),n=>edit(a=>setSeed(a,n)));
  param(4,'Drum kit');param(5,'Drums',number());param(6,'Humanize',number());param(12,'Motion',number());
  param(44,'Ghost notes',number());param(45,'Swing',number());
  param(42,'Bass line');param(43,'Bass movement',number());
  // Display old Bridge drafts as Pick without mutating the original row.
  param(7,'Bass sound');param(8,'Bass',number());param(9,'Keys sound');param(11,'Keys',number());
  param(10,'Comp');param(15,'VOX',['Off','On']);param(13,'Singer');param(14,'VOX level',number());
}
// Each non-Verse section uses one cell per bar. Edits detach only that
// section from the automatic arrangement. Repeated sections share the chart.
const sectionStart=[0,0,4,8,20,28,29,32];
function localStep(){return draft.variants[orderStep()]}
function setLocal(shift,notes){
  const i=orderStep();
  if(i<0)return;
  draft.variants[i]=notes?{shift,notes}:shift?{shift}:null;
  while(draft.variants.length&&!draft.variants.at(-1))draft.variants.pop();
}
function verseValues(){
  const v=draft.values.slice();
  if(draft.part===1)localStep()?.notes?.forEach((x,j)=>{
    v[18+j]=x&7;v[26+j]=(x>>3)&7;v[34+j]=x>>6;
  });
  return v;
}
function verseCells(v){
  return Array.from({length:8},(_,j)=>v[18+j]|(v[26+j]<<3)|(v[34+j]<<6));
}
function editVerse(fn){
  if(!localStep()?.notes)return edit(fn);
  edit(()=>{
    const v=verseValues();fn(v);
    setLocal(localStep().shift,verseCells(v));
  });
}
function sectionBars(){
  const {part:p,chart,chordEngine:e}=draft,start=sectionStart[p],len=e.chart_span(p);
  const notes=localStep()?.notes;
  if(notes)return Array.from({length:len},(_,i)=>notes[i%notes.length]);
  return chart[start]?chart.slice(start,start+len):Array.from({length:len},(_,i)=>e.section_default(p,i));
}
function changeBars(fn){
  const bars=sectionBars(),start=sectionStart[draft.part];
  fn(bars);
  if(!bars[0])return;
  edit(()=>localStep()?.notes?setLocal(localStep().shift,bars):draft.chart.splice(start,bars.length,...bars));
}
const currentOrder=()=>draft.order.length?draft.order:defaultOrder;
const orderStep=()=>currentOrder()[draft.step]===draft.part?draft.step:currentOrder().indexOf(draft.part);
function selectStep(i){
  if(previewSession?.loopTicks)stopPreview();
  draft.step=i;draft.part=currentOrder()[i];draft.slot=0;
  renderSlots();
}
function changeOrder(fn){
  const keys=currentOrder().map((_,i)=>i);
  const index=fn(keys),list=keys.map(i=>currentOrder()[i]);
  const variants=keys.map(i=>structuredClone(draft.variants[i]||null));
  if(!list.length||list.length>maxOrder||index<0||index>=list.length)return;
  if(!list.some(p=>draft.chordEngine.form_length(p))){
    status('Keep at least one enabled step in the song.',true);return;
  }
  edit(()=>{draft.variants=variants;draft.order=list;draft.step=index;draft.part=list[index];draft.slot=0});
  if(draft.order===list)selectStep(index);
}
function moveStep(from,to){
  if(from===to||from<0||to<0||to>=currentOrder().length)return;
  changeOrder(list=>{list.splice(to,0,list.splice(from,1)[0]);return to});
}
for(const p of [0,1,2,3,7,4,5,6])$('addPart').add(new Option(parts[p],p));
$('addPart').value='1';
$('insertPart').onclick=()=>{
  const p=Number($('addPart').value),list=currentOrder().slice();
  if(list.length>=maxOrder)return;
  const i=orderStep()<0?list.length:orderStep()+1;
  list.splice(i,0,p);
  edit(()=>{
    if(!draft.chordEngine.form_length(p)){
      const bars=draft.chordEngine.section_length(p);
      draft.lengths[p]=lengthOptions[p].indexOf(bars);
    }
    if(i<draft.variants.length)draft.variants.splice(i,0,null);
    draft.order=list;draft.step=i;draft.part=p;draft.slot=0;
  });
};
$('earlier').onclick=()=>moveStep(orderStep(),orderStep()-1);
$('later').onclick=()=>moveStep(orderStep(),orderStep()+1);
$('duplicatePart').onclick=()=>changeOrder(list=>{
  const i=orderStep();list.splice(i+1,0,list[i]);return i+1;
});
$('removePart').onclick=()=>changeOrder(list=>{
  const i=orderStep();list.splice(i,1);return Math.min(i,list.length-1);
});
$('defaultOrder').onclick=()=>{
  if(draft.variants.some(Boolean)&&!confirm('Restore the default order and clear all step keys and unique chords?'))return;
  edit(()=>{
    draft.order=[];draft.variants=[];draft.step=defaultOrder.indexOf(draft.part);
  });
};
let draggingStep=-1;
function occurrence(i){
  const list=currentOrder(),p=list[i];
  return parts[p]+(list.filter(x=>x===p).length>1?' '+list.slice(0,i+1).filter(x=>x===p).length:'');
}
function signed(x){return (x>0?'+':'')+x}
$('uniqueStep').onclick=()=>edit(()=>{
  const v=localStep();
  if(v?.notes)return setLocal(v.shift);
  const notes=draft.part===1?verseCells(draft.values):sectionBars();
  if(!(notes[0]&7))notes[0]=1;
  setLocal(v?.shift||0,notes);
});
$('stepKey').onchange=()=>edit(()=>setLocal(Number($('stepKey').value),localStep()?.notes));
for(let i=-6;i<=6;i++)$('stepKey').add(new Option(i?signed(i)+' st':'Original',i));
function renderOrder(){
  const list=currentOrder(),selected=orderStep(),e=draft.chordEngine;
  $('orderList').replaceChildren();
  let bar=1;
  list.forEach((p,i)=>{
    const n=e.form_length(p),btn=node('button');
    btn.append(node('small',pad2(i+1)+' · '+(n?'Bar '+bar:'Off')),node('b',occurrence(i)));
    const v=draft.variants[i];
    if(v)btn.append(node('small',[v.notes?'Unique':'',v.shift?signed(v.shift)+' st':''].filter(Boolean).join(' · ')));
    btn.classList.toggle('skip',!n);
    btn.setAttribute('aria-pressed',String(selected===i));
    btn.onclick=()=>selectStep(i);
    btn.draggable=true;
    btn.ondragstart=ev=>{draggingStep=i;ev.dataTransfer.setData('text/plain',parts[p]);ev.dataTransfer.effectAllowed='move'};
    btn.ondragover=ev=>{if(draggingStep>=0){ev.preventDefault();btn.classList.add('over')}};
    btn.ondragleave=()=>btn.classList.remove('over');
    btn.ondragend=()=>{draggingStep=-1;btn.classList.remove('over')};
    btn.ondrop=ev=>{ev.preventDefault();btn.classList.remove('over');moveStep(draggingStep,i);draggingStep=-1};
    $('orderList').append(btn);bar+=n;
  });
  $('orderSummary').textContent=(draft.order.length?'Custom':'Default')+' · '+list.length+' / '+maxOrder+' steps';
  $('earlier').disabled=selected<=0;
  $('later').disabled=selected<0||selected===list.length-1;
  $('insertPart').disabled=list.length>=maxOrder;
  $('duplicatePart').disabled=selected<0||list.length>=maxOrder;
  $('removePart').disabled=selected<0||list.length===1;
  $('defaultOrder').disabled=!draft.order.length&&!draft.variants.some(Boolean);
  const v=localStep(),shift=v?.shift||0;
  e.preview_shift(shift);
  $('stepOptions').hidden=selected<0;
  $('stepTitle').textContent=selected<0?'':occurrence(selected)+(v?.notes?' · Unique':' · Shared');
  $('stepKey').value=shift;
  $('uniqueStep').textContent=v?.notes?'Use shared chords':'Make unique';
  $('variantSpace').textContent='Unique chord memory · '+(encodeVariants(draft.variants,draft.order).length-12)+' / 46 bytes';
}
function renderSections(){
  renderOrder();
  const {part:p,chart,chordEngine:e}=draft;
  const order=[0,1,2,3,7,4,5,6];
  $('sectionTabs').replaceChildren();
  for(const j of order){
    const btn=node('button',parts[j]+(j!==1&&chart[sectionStart[j]]?' •':''));
    const n=e.form_length(j);
    btn.append(node('small',n?n+(n===1?' bar':' bars'):'Off'));
    btn.classList.toggle('skipped',!n);
    btn.id='section'+j;
    btn.setAttribute('aria-pressed',String(j===p));
    btn.onclick=()=>{if(previewSession?.loopTicks)stopPreview();draft.part=j;draft.step=currentOrder().indexOf(j);draft.slot=0;$('addPart').value=j;renderSlots()};
    $('sectionTabs').append(btn);
  }
  const manual=!e.form_length(p)||orderStep()<0;
  const picker=$('sectionLength');
  picker.replaceChildren();
  lengthOptions[p].forEach((v,i)=>{
    const label=typeof v==='number'?v+(v===1?' bar':' bars'):v==='Auto'?'Auto · match slots':v;
    picker.add(new Option(label,i));
  });
  picker.value=draft.lengths[p];
  picker.onchange=()=>edit(()=>{draft.lengths[p]=Number(picker.value);draft.slot=0});
  const total=e.form_bars(),[num,den]=meters[e.meter_id()].split('/').map(Number);
  const seconds=Math.round(total*240*num/(den*draft.values[3]));
  $('formTime').textContent='Full song · '+total+' bars · ~'+Math.floor(seconds/60)+':'+pad2(seconds%60);
  $('formTime').title='One full pass, excluding count-in. Repeated sections are included.';
  if(total*384*num/den>=65535)$('formTime').textContent+=' · JAM recording limit '+Math.floor(65535*den/(384*num))+' full bars';
  if(p!==1)draft.slot=Math.min(draft.slot,e.chart_span(p)-1);
  const custom=p!==1&&chart[sectionStart[p]];
  $('sectionInfo').textContent=(orderStep()<0?parts[p]:occurrence(orderStep()))+(localStep()?.notes?' · Unique':p===1?' · Loop':custom?' · Custom':' · Auto')+(manual?' · Outside full song':'');
  $('resetPart').hidden=!custom||!!localStep()?.notes;
  $('loopVerse').textContent='↻ Loop '+parts[p];
  $('loopVerse').disabled=busy||manual;
  $('slotHelp').textContent=p===1?'Click a slot to edit. Hold extends the previous chord. Trailing empty slots are skipped.':'Each cell is one bar. Hold extends the previous chord. Restore Auto follows the style and Verse again.';
}
$('resetPart').onclick=()=>edit(()=>{
  const start=sectionStart[draft.part];
  draft.chart.fill(0,start,start+[4,0,4,12,8,1,3,16][draft.part]);
});
function renderBars(){
  const bars=sectionBars(),i=draft.slot,e=draft.chordEngine;
  const chord=x=>textAt(e,e.draft_chord(x&7,x>>3));
  $('slots').replaceChildren();$('slotFields').replaceChildren();
  let current=0;
  bars.forEach((x,j)=>{
    current=x||current;
    const btn=node('button');btn.setAttribute('aria-pressed',String(i===j));
    btn.append(node('small','Bar '+pad2(j+1)),node('b',chord(current)),node('small',x?['I','II','III','IV','V','VI','VII'][(x&7)-1]:'Hold'));
    btn.onclick=()=>{draft.slot=j;renderSlots()};$('slots').append(btn);
  });
  const length=e.form_length(draft.part);
  $('barInfo').textContent=!length?'Skipped in the full song. Your chords are kept.':
    length>bars.length?(draft.part===6?'The opening chord holds until the final two bars.':bars.length+'-bar pattern repeats to fill '+length+' bars.'):
    length+(length===1?' bar':' bars')+(localStep()?.notes?' · This step only.':' · Shared chords.');
  const degrees=['Hold',...['I','II','III','IV','V','VI','VII'].slice(0,draft.values[2]>=6?5:7).map((s,j)=>s+' · '+chord((bars[i]&56)|(j+1)))];
  field('slotFields','degree','Bar '+(i+1)+' · Chord',bars[i]&7,degrees,n=>changeBars(a=>a[i]=n?(a[i]&56)|n:0)).options[0].disabled=!i;
  field('slotFields','kind','Chord type',bars[i]>>3,labelOptions(26),k=>changeBars(a=>a[i]=(a[i]&7)|(k<<3))).disabled=!bars[i];
  $('leftSlot').disabled=!i||(i===1&&!bars[i]);
  $('rightSlot').disabled=i===bars.length-1||(!i&&!bars[1]);
  $('copyNext').disabled=i===bars.length-1;
  $('audition').disabled=!bars[i];
  $('undo').disabled=!draft.past.length;$('redo').disabled=!draft.future.length;
}
// Fit without dropping a chord or lengthening any slot. Prefer the fullest
// loop, then the smallest total squared reduction in bar counts.
$('fitVerse').onclick=()=>editVerse(v=>{
  const limit=draft.chordEngine.section_length(1);
  let last=7;
  while(last&&!v[18+last])last--;
  let states=new Map([[0,{cost:0,slots:[]}]]);
  for(let j=0;j<=last;j++){
    const options=new Map(),power=v[34+j];
    for(const [used,state] of states)for(let k=power;k>=0;k--){
      const total=used+(1<<k),cost=state.cost+((1<<power)-(1<<k))**2;
      if(total<=limit&&(!options.has(total)||cost<options.get(total).cost))
        options.set(total,{cost,slots:[...state.slots,k]});
    }
    states=options;
  }
  const best=states.get(Math.max(...states.keys()));
  if(best)v.splice(34,best.slots.length,...best.slots);
});
function renderSlots(){
  renderSections();
  $('fitVerse').hidden=true;
  if(draft.part!==1)return renderBars();
  const v=verseValues(),{slot:i,chordEngine:e}=draft;
  const degree=['I','II','III','IV','V','VI','VII'],count=v[2]>=6?5:7;
  const chord=(d,k)=>textAt(e,e.draft_chord(d,k));
  const length=e.section_length(1);
  let last=7,bars=0;
  while(last>0&&!v[18+last])last--;
  $('slots').replaceChildren();$('slotFields').replaceChildren();
  for(let j=0;j<8;j++){
    const d=v[18+j],n=1<<v[34+j],k=v[26+j];
    const b=node('button');b.setAttribute('aria-pressed',String(j===i));
    const played=Math.min(n,Math.max(0,length-bars));
    const clipped=j<=last&&played<n;
    if(clipped)b.classList.add('clipped');
    const duration=clipped?(played?played+' of '+n+' bars':'Outside Verse'):n+(n===1?' bar':' bars');
    b.append(node('small',pad2(j+1)+'   '+(d?degree[d-1]:'')),node('b',d?chord(d,k):j>last?'—':'Hold'),node('small',j>last?'Unused':duration));
    b.onclick=()=>{draft.slot=j;renderSlots()};$('slots').append(b);
    if(j<=last)bars+=n;
  }
  $('fitVerse').hidden=bars<=length||!localStep()?.notes&&!(draft.record[6]&1);
  $('barInfo').textContent=bars+' programmed bars · '+length+' bars per Verse'+(bars<length?' · repeats to fill the Verse':bars>length?' · only the first '+length+' bars play in each Verse':'');
  if(!localStep()?.notes&&!(draft.record[6]&1))$('barInfo').textContent='Walk generates the chords. Editing a slot enables the displayed loop and Auto can then follow its length.';
  const values=['Hold / empty',...degree.slice(0,count).map((r,j)=>r+' · '+chord(j+1,v[26+i]))];
  field('slotFields','degree','Slot '+(i+1)+' · Chord',v[18+i],values,n=>editVerse(a=>a[18+i]=n)).options[0].disabled=i===0;
  field('slotFields','kind','Chord type',v[26+i],labelOptions(26),n=>editVerse(a=>a[26+i]=n)).disabled=!v[18+i];
  field('slotFields','bars','Bars',v[34+i],[1,2,4,8],n=>editVerse(a=>a[34+i]=n));
  $('leftSlot').disabled=!i||(i===1&&!v[19]);
  $('rightSlot').disabled=i===7||(!i&&!v[19]);
  $('copyNext').disabled=i===7;
  $('audition').disabled=!v[18+i];
  $('undo').disabled=!draft.past.length;$('redo').disabled=!draft.future.length;
}
function paintDraft(refresh=!!(song||worker||reloadTimer)){
  invalidateDraft();
  Object.assign(draft,packDraft(draft.values,draft));
  row={...factory[draft.values[0]],id:220,title:draft.title,jam:draft.jam};
  const e=draft.chordEngine=engine(mod,draft.preview);
  if(e.setup_song(220)<=0)throw Error('Cannot preview this arrangement.');
  heading();
  renderFields(draft.values);renderSlots();controls();
  if(refresh)queueReload();
}
function beginDraft(title,values,saved=false,source={}){
  packDraft(values,source);
  if(!draft)studioReturn=row;
  draft={variants:[],originalVariants:[],order:[],originalOrder:[],step:1,lengths:Array(8).fill(0),originalLengths:Array(8).fill(0),chart:Array(48).fill(0),originalChart:Array(48).fill(0),...source,title,values,part:1,slot:0,past:[],future:[]};
  if(draft.order.length){
    draft.step=draft.order.findIndex(p=>enabledPart(values[0],draft.lengths,p));
    draft.part=draft.order[draft.step];
  }
  if(saved)draft.saved=snapshot();
  document.body.classList.add('composing');
  document.querySelector('aside').hidden=$('welcome').hidden=$('editor').hidden=$('rename').hidden=true;
  $('studio').hidden=$('selection').hidden=$('chords').hidden=false;
  paintDraft(!!(source.editor&&song));status('Choose a section to edit, then click Load Song to build the full track.');
  window.scrollTo(0,0);
}
let studioReturn;
const canLeave=()=>!draftDirty()||confirm('Discard unsaved changes to this song?');
function closeDraft(target){
  draft=null;document.body.classList.remove('composing');
  document.querySelector('aside').hidden=$('rename').hidden=false;
  $('studio').hidden=$('chords').hidden=true;
  select(target||rows.find(r=>r.id===studioReturn?.id)||rows.find(r=>r.saved));
}
$('leave').onclick=()=>{if(canLeave()){closeDraft();status('Library ready.')}};
$('editSong').onclick=()=>{
  if(!row||busy||draft)return;
  if(changed){status('Sync or save your pending names before editing.',true);return}
  try{
    const source=readArrangement(row,objects);
    source.target=connected&&online?row.m:0;
    source.originalName=row.title;
    const title=checkTitle(row.title.slice(0,12));
    beginDraft(title,source.initial.slice(),true,source);
    status(source.target?'Editing M'+pad2(source.target)+'. Update the original or save a separate copy.':'Editing a copy. The original stays in your library.');
  }catch(e){status(e.message,true)}
};
$('newSong').onclick=()=>{
  if(changed){status('Save or sync pending names before starting a song.',true);return}
  if(canLeave())beginDraft('New Song',defaults(row?.src??90));
};
$('undo').onclick=()=>historyStep(draft.past,draft.future);
$('redo').onclick=()=>historyStep(draft.future,draft.past);
$('newTake').onclick=()=>{
  edit(v=>setSeed(v,(seedValue(v)+crypto.getRandomValues(new Uint16Array(1))[0]%9998)%9999+1));
};
function moveSlot(delta,copy=false){
  const a=draft.slot,b=a+delta;
  if(draft.part!==1){
    if(b<0||b>=sectionBars().length)return;
    changeBars(x=>{const old=x[b];x[b]=x[a];if(!copy)x[a]=old});
    draft.slot=b;renderSlots();return;
  }
  if(b<0||b>7)return;
  editVerse(v=>{
    for(const offset of [18,26,34]){
      const old=v[offset+b];v[offset+b]=v[offset+a];if(!copy)v[offset+a]=old;
    }
  });
  draft.slot=b;renderSlots();
}
$('copyNext').onclick=()=>moveSlot(1,true);
$('leftSlot').onclick=()=>moveSlot(-1);
$('rightSlot').onclick=()=>moveSlot(1);
$('audition').onclick=()=>{
  stopPreview();
  const v=verseValues(),{slot:i,chordEngine:e}=draft;
  const cell=draft.part===1?v[18+i]|(v[26+i]<<3):sectionBars()[i];
  const ctx=new AudioContext(),t=ctx.currentTime;
  let previous=-1;
  for(let j=0;j<4;j++){
    let pc=e.draft_pitch(cell&7,cell>>3,j);
    if(pc<0)break;
    while(pc<=previous)pc+=12;
    previous=pc;
    const osc=ctx.createOscillator(),gain=ctx.createGain();
    osc.type='triangle';osc.frequency.value=440*2**((pc%24-21)/12);
    gain.gain.setValueAtTime(0,t);gain.gain.linearRampToValueAtTime(.085,t+.018);
    gain.gain.exponentialRampToValueAtTime(.0001,t+1.25);
    osc.connect(gain).connect(ctx.destination);osc.start();osc.stop(t+1.3);
  }
  setTimeout(()=>ctx.close(),1450);
};
// A portable document carries both editable settings and a packed reference.
// Do not silently reinterpret an old style when the catalogue changes.
function songDocument(d){
  if(d.variants?.some(Boolean)||d.originalVariants?.some(Boolean)||d.order?.length||d.base&&readOrder(d.base).length&&d.order){
    return {format:'ROCK-1',...(d.variants?.some(Boolean)||d.originalVariants?.some(Boolean)?{schema:6,variants:d.variants}:{schema:5}),engine:'0.9.8',catalog:1,title:checkTitle(d.title),
      ...(d.base?{base:Array.from(d.base),voice:d.voice}:{}),values:d.values,record:Array.from(d.record),
      order:d.order,chart:d.chart||Array(48).fill(0),lengths:d.lengths||Array(8).fill(0)};
  }
  if(d.lengths?.some(Boolean)){
    const basic=songDocument({...d,lengths:null});
    return {...basic,schema:4,chart:d.chart||Array(48).fill(0),lengths:d.lengths};
  }
  if(d.chart?.some(Boolean)){
    const basic=songDocument({...d,chart:null});
    return {...basic,schema:3,chart:d.chart};
  }
  if(d.base)return {format:'ROCK-1',schema:2,engine:'0.9.8',catalog:1,title:checkTitle(d.title),
    base:Array.from(d.base),voice:d.voice,values:d.values,record:Array.from(d.record)};
  return {format:'ROCK-1',schema:1,engine:'0.9.8',catalog:1,title:checkTitle(d.title),
    values:d.values,record:Array.from(d.record)};
}
function parseSongFile(text){
  const file=JSON.parse(text);
  if(file?.format!=='ROCK-1'||![1,2,3,4,5,6].includes(file.schema)||file.catalog!==1||file.engine!=='0.9.8')throw Error('Unsupported song format or engine version.');
  let source;
  if(file.schema===2||(file.schema>=3&&file.base)){
    if(!Array.isArray(file.base)||file.base.some(v=>!Number.isInteger(v)||v<0||v>255))throw Error('Invalid source data.');
    source=editingBase(Uint8Array.from(file.base),file.voice);
  }
  if(file.schema>=3){
    const a=file.chart;
    if(!Array.isArray(a)||a.length!==48||a.some(n=>!Number.isInteger(n)||n<0||n>63||(n&&!(n&7))))throw Error('Invalid section chart.');
    source={...source,chart:a};
    if(file.schema>=5){
      if(file.schema===6){if(!Array.isArray(file.variants))throw Error("Invalid variations.");source.variants=file.variants}
      if(!Array.isArray(file.order))throw Error('Invalid song order.');
      source.order=file.order;
    }
    if(file.schema>=4){
      const codes=file.lengths;
      if(!Array.isArray(codes)||codes.length!==8||codes.some((v,i)=>!Number.isInteger(v)||v<0||v>=lengthOptions[i].length))throw Error('Invalid section lengths.');
      source.lengths=codes;
    }
  }
  const title=checkTitle(file.title),packed=packDraft(file.values,source);
  if(!Array.isArray(file.record)||!sameBytes(packed.record,file.record))throw Error('The file is damaged or uses a different style revision.');
  return source?{title,values:file.values,source}:{title,values:file.values};
}
$('loopVerse').onclick=()=>{
  const index=currentOrder().slice(0,orderStep()).filter(p=>draft.chordEngine.form_length(p)).length;
  const verse=song?.sections[index];
  const repeat=previewSession?.loopTicks;
  stopPreview();
  if(verse&&verse.part===parts[draft.part]&&!repeat){
    $('sound').value='rock';
    startPreview(song,(verse.bar-1)*song.span,verse.bars.length*song.span);
  }
};
$('saveSong').onclick=()=>{
  const doc=songDocument(draft);
  download(stem()+'.rock1song',new Blob([JSON.stringify(doc)],{type:'application/json'}));
  draft.saved=snapshot();$('tag').textContent=$('tag').textContent.replace('  ·  EDITED','');
  status('Song file prepared. Use Open song to continue editing.');
};
$('openSong').onclick=()=>{
  if(changed){status('Sync names or save a backup and reopen the library first.',true);return}
  if(canLeave())$('songFile').click();
};
$('songFile').onchange=async()=>{
  const file=$('songFile').files[0];$('songFile').value='';
  if(!file)return;
  try{
    if(file.size>16384)throw Error('Song file too large.');
    const doc=parseSongFile(await file.text());
    beginDraft(doc.title,doc.values,true,doc.source);
  }catch(e){status('Cannot open song. '+e.message,true)}
};
$('sendSong').onclick=()=>sendDraft(false);
$('updateSong').onclick=()=>sendDraft(true);
async function sendDraft(update){
  if(!draft||busy||!connected||!canCreate||changed||(needsVariants()&&!canVariants)||(needsOrder()&&!canOrder)||(needsLengths()&&!canLengths)||(needsSections()&&!canSections)||(draft.base&&!canEdit))return;
  const device=connected,m=update?draft.target:Number($('destination').value);
  if(update?!draftDirtyComparedToSlot():!slotFree(objects,m))return;
  const action=update?'Replace M'+pad2(m)+' “'+draft.originalName+'” with “'+draft.title+'”?':'Save “'+draft.title+'” to empty M'+pad2(m)+'?';
  const warning=!draft.jam?'':update?' Your JAM will stay linked.'+(timingChanged()?' Recorded notes keep their original times and may fall outside the new form.':'')+(harmonyChanged()?' The recorded notes may clash with the new harmony.':''):' The JAM stays on the original song only.';
  if(!confirm(action+warning+' A backup will download first. Keep the FM-1 stopped and connected.'))return;
  busy=true;stopPreview();controls();
  try{
    const {fresh,named}=await sendCopy(device,objects,draft,m,status,backup,update);
    if(connected!==device)throw Error('Device disconnected during verification.');
    library(fresh,'FM-1 USB',true,info);
    $('filter').value='my';$('genre').value='';$('search').value='';
    const saved=rows.find(r=>r.m===m);
    if(!saved)throw Error('Cannot locate new song. Reconnect and check My Songs.');
    const draftNameForRetry=draft.title;
    closeDraft(saved);
    if(!named){
      renameSong(objects,saved,draftNameForRetry);
      changed=true;heading();list();
    }
    status('M'+pad2(m)+(named?' saved and verified.':' saved. Click Sync FM-1 to retry the title.'),!named);
  }catch(e){
    status(e.message+' Reconnect and check My Songs before retrying.',true);
    canEdit=canCreate=false;
  }finally{busy=false;controls()}
};
library(new Map(),'Factory library');
