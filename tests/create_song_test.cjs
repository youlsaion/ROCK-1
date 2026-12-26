// SPDX-License-Identifier: GPL-3.0-only
// Run after tools/song_manager.py. Optional argument writes a SysEx fixture for the C host test.
const assert=require('node:assert/strict'),fs=require('node:fs');
const read=f=>fs.readFileSync(f,'utf8');
const mod=new WebAssembly.Module(fs.readFileSync('build/manager/engine.wasm'));
let packet,fixture,legacy=false,writes=0,backups=0;
const objects=new Map();
const input={state:'connected',name:'FM-1',open(){},close(){}};
const reply=bytes=>input.onmidimessage({data:Uint8Array.from(bytes)});
const out={...input,send(msg){
  const id=msg[5],op=msg[4];
  queueMicrotask(()=>{
    if(op===1){
      const data=id===120&&!legacy?[6]:id===121&&!legacy?[5]:id===122&&!legacy?[4]:id===123&&!legacy?[3]:id===124&&!legacy?[2]:id===125&&!legacy?[1]:objects.get(id)||[],len=data.length;
      for(let p=0;p<Math.max(1,len);p+=64){
        const part=data.slice(p,p+64),body=[id,0,p/64,len>>7,len&127,0,part.length];
        for(const x of part)body.push(x>>4,x&15);
        reply([240,125,80,67,...body,(-body.reduce((x,y)=>x+y))&127,247]);
      }
    }else if(op===3){
      assert.equal(id,125);assert.equal(msg[7],msg[7]?packet.length/api.BK_CHUNK:0);
      assert.ok(backups>writes);
      const values=msg[7]?[...packet]:[];
      for(let i=12;i<msg.length-2;i+=2)values.push(16*msg[i]+msg[i+1]);
      packet=Uint8Array.from(values);
      if(!fixture)fixture=Buffer.from(msg);
      reply([240,125,80,68,id,msg[7],0,247]);
    }else{
      const timed=packet[0]>=4,chart=packet[0]>=3,full=packet[0]>=2,len=timed?449:chart?446:full?410:69;assert.deepEqual(msg,[240,125,80,66,8,125,len>>7,len&127,247]);
      assert.equal(packet.length,len);
      const m=packet[1],bank=m<=9?28:29;
      const {empty,record}=full?{empty:api.emptyBanks,record:packet.slice(24,410)}:api.packDraft([...packet.slice(2,48)]);
      const bytes=(objects.get(bank)||empty[bank-28]).slice();
      assert.equal(api.fingerprint(bytes),new DataView(packet.buffer).getUint32(full?16:61,true));
      assert.equal(api.fingerprint(chart?packet.slice(24):record),new DataView(packet.buffer).getUint32(full?20:65,true));
      bytes.set(record,8+386*((m-1)%9));objects.set(bank,chart?api.putChart(bytes,(m-1)%9,packet.slice(410,446),timed?Array.from({length:8},(_,i)=>(packet[446+(i*3>>3)]|packet[447+(i*3>>3)]<<8)>>(i*3%8)&7):null):bytes);
      api.renameSong(objects,{id:m+219},Buffer.from(full?packet.slice(3,15):packet.slice(48,60)).toString().replace(/\0/g,''));
      writes++;reply([240,125,80,68,125,127,0,247]);
    }
  });
}};
const navigator={requestMIDIAccess:async()=>({inputs:new Map([[1,input]]),outputs:new Map([[1,out]])})};
const composer=read('web/manager/compose.js');
const api=new Function('navigator','mod',[
 read('web/fm1backup.js').replaceAll('export ',''),
 read('web/manager/library.js'),read('web/manager/usb.js'),
 composer.slice(0,composer.indexOf('function draftControls')),
 composer.slice(composer.indexOf('function songDocument'),composer.indexOf("$('loopVerse').onclick")),
 'return {putChart,BK_CHUNK,emptyBanks,readArrangement,packDraft,defaults,parseSongFile,songDocument,openDevice,sendCopy,slotFree,renameSong,fingerprint,renderSong,catalogue};'
].join('\n'))(navigator,mod);
(async()=>{
  for(let i=0;i<220;i++){
    const values=api.defaults(i),p=api.packDraft(values);
    assert.equal(p.record[0],i+1);
    assert.equal(p.record.length,386);
  }
  const d=await api.openDevice(),values=api.defaults(10);
  values[1]=9;values[13]=3;values[42]=5;
  const title='Midnight Run',a={title,values,...api.packDraft(values)};
  const file=api.songDocument(a);
  assert.deepEqual(api.parseSongFile(JSON.stringify(file)),{title,values});
  assert.throws(()=>api.parseSongFile(JSON.stringify({...file,schema:2})));
  assert.throws(()=>api.parseSongFile(JSON.stringify({...file,record:[]})));
  const send=(db,m)=>api.sendCopy(d,db,a,m,()=>{},()=>backups++);
  legacy=true;await assert.rejects(send(new Map(),1),/matching ROCK-1 firmware/);legacy=false;
  await assert.rejects(send(new Map([[4,new Uint8Array([5])]]),1),/changed/);
  assert.equal(writes,0);assert.equal(backups,0);
  let db=new Map();
  for(const m of [1,9,10,18]){
    db=(await send(db,m)).fresh;
    assert(!api.slotFree(db,m));
    await assert.rejects(send(db,m),/empty/);
    assert.equal(api.catalogue(mod,db).find(r=>r.m===m).title,title);
  }
  assert.equal(writes,4);
  const src=api.readArrangement(api.catalogue(mod,db).find(r=>r.m===10),db);
  assert.deepEqual(api.packDraft(src.initial,src).record,src.base);
  const edits=src.initial.slice();edits[3]=123;
  const update={...src,...api.packDraft(edits,src),target:10,title,values:edits};
  assert.equal(update.record.filter((v,i)=>v!==src.base[i]).length,1);
  const opened=api.parseSongFile(JSON.stringify(api.songDocument(update)));
  assert.deepEqual(api.packDraft(opened.values,opened.source).record,update.record);
  await assert.rejects(api.sendCopy(d,db,update,9,()=>{},()=>backups++,true),/original/);
  db=(await api.sendCopy(d,db,update,10,()=>{},()=>backups++,true)).fresh;
  db=(await api.sendCopy(d,db,update,11,()=>{},()=>backups++)).fresh;
  assert.equal(writes,6);
  const chart=Array.from({length:48},(_,i)=>1+i%7+8*(i%8));
  const sectioned={...a,chart,...api.packDraft(values,{chart})};
  db=(await api.sendCopy(d,db,sectioned,17,()=>{},()=>backups++)).fresh;
  const stored=api.readArrangement(api.catalogue(mod,db).find(r=>r.m===17),db);
  assert.deepEqual(stored.chart,chart);
  assert.deepEqual(api.parseSongFile(JSON.stringify(api.songDocument(sectioned))).source.chart,chart);
  const reset={...stored,chart:Array(48).fill(0),...api.packDraft(stored.initial,stored),title,values:stored.initial,target:17};
  db=(await api.sendCopy(d,db,reset,17,()=>{},()=>backups++,true)).fresh;
  assert.equal(db.get(29).length,3482);
  console.log('All 48 bars, 446-byte USB transfer, saved file and Auto reset passed');
  if(process.argv[2])fs.writeFileSync(process.argv[2],fixture);
  const render=map=>api.renderSong(mod,map,{id:220},()=>{});
  const lengths=[1,2,1,1,1,1,1,1];
  const shortened={...sectioned,lengths,...api.packDraft(values,{chart,lengths})};
  db=(await api.sendCopy(d,db,shortened,16,()=>{},()=>backups++)).fresh;
  const saved=api.readArrangement(api.catalogue(mod,db).find(r=>r.m===16),db);
  assert.deepEqual(saved.lengths,lengths);
  assert.deepEqual(api.parseSongFile(JSON.stringify(api.songDocument(shortened))).source.lengths,lengths);
  const short=render(shortened.preview);
  assert.deepEqual(short.sections.map(s=>s.part),['Verse','Chorus','Verse','Chorus','Chorus','Outro']);
  assert.equal(short.end/short.span,22);
  const order=[3,3,6,1,3,1];
  const arranged={...shortened,order,...api.packDraft(values,{chart,lengths,order})};
  db=(await api.sendCopy(d,db,arranged,15,()=>{},()=>backups++)).fresh;
  const loaded=api.readArrangement(api.catalogue(mod,db).find(r=>r.m===15),db);
  assert.deepEqual(loaded.order,order);
  assert.deepEqual(api.parseSongFile(JSON.stringify(api.songDocument(arranged))).source.order,order);
  assert.deepEqual(render(arranged.preview).sections.map(s=>s.part),['Chorus','Chorus','Outro','Verse','Chorus','Verse']);
  const variants=[null,{shift:2},null,{shift:0,notes:[65,4,5,0,0,0,0,0]},{shift:-1},{shift:0,notes:[5,4,1,0,0,0,0,0]}];
  const local={...arranged,variants,...api.packDraft(values,{chart,lengths,order,variants})};
  db=(await api.sendCopy(d,db,local,14,()=>{},()=>backups++)).fresh;
  assert.equal(packet[0],6);
  const restored=api.readArrangement(api.catalogue(mod,db).find(r=>r.m===14),db);
  assert.deepEqual(restored.variants,variants);
  assert.deepEqual(api.packDraft(restored.initial,restored).record,local.record);
  assert.deepEqual(api.parseSongFile(JSON.stringify(api.songDocument(local))).source.variants,variants);
  const music=render(local.preview);
  assert.deepEqual(music.sections.map(s=>s.shift||0),[0,2,0,0,-1,0]);
  assert.notEqual(music.sections[3].bars[0][0].chord,music.sections[5].bars[0][0].chord);
  assert.equal(music.sections[3].bars[0][0].chord,music.sections[3].bars[1][0].chord);
  assert.throws(()=>api.packDraft(values,{order:Array(5).fill(1),variants:Array(5).fill(variants[3])}),/memory full/);
  console.log('Independent Verses, adjacent Chorus modulation, reset, file and USB round trip passed');
  const all=Array.from({length:24},(_,i)=>i%8);
  const max={...sectioned,order:all,...api.packDraft(values,{chart,order:all})};
  assert.deepEqual(api.parseSongFile(JSON.stringify(api.songDocument(max))).source.order,all);
  const cleared={...loaded,order:[],values:loaded.initial,title,target:15,...api.packDraft(loaded.initial,{...loaded,order:[]})};
  db=(await api.sendCopy(d,db,cleared,15,()=>{},()=>backups++,true)).fresh;
  assert.deepEqual(api.readArrangement(api.catalogue(mod,db).find(r=>r.m===15),db).order,[]);
  assert.throws(()=>api.packDraft(values,{order:[0],lengths}),/enabled/);
  assert.throws(()=>api.packDraft(values,{order:[...all,2]}),/Invalid song order/);
  console.log('USB sequence, 24 entries, file, chart, reset and empty guard passed');
  const long=render(api.packDraft(values,{chart,lengths:[5,7,4,4,5,3,4,7]}).preview);
  assert.equal(long.end/long.span,202);
  assert.equal(long.sections.find(s=>s.part==='Solo').bars.length,32);
  console.log('Section lengths, new USB layout, file and long performance passed');
  const take=render(db);
  for(const blues of [false,true]){
    const src=api.catalogue(mod,new Map()).find(r=>(r.genre==='BLUES')===blues).src;
    const params=api.defaults(src),bars=Array(48).fill(0);
    for(const start of [0,4,8,20,28,29,32])bars[start]=1;
    bars[8+(blues?11:7)]=5;bars[32+(blues?11:15)]=5;
    const song=render(api.packDraft(params,{chart:bars}).preview);
    const choruses=song.sections.filter(s=>s.part==='Chorus');
    assert.equal(choruses.length,3);
    assert.equal(song.sections.some(s=>s.part==='Bridge'),!blues);
    for(const s of [...choruses,song.sections.find(s=>s.part==='Solo')]){
      assert.equal(s.bars.length,blues?12:s.part==='Solo'?16:8);
      const names=s.bars.map(b=>b[0].chord);
      assert.equal(new Set(names.slice(0,-1)).size,1);
      assert.notEqual(names.at(-1),names[0]);
    }
  }
  console.log('Full and blues forms, repeated Chorus, Hold and last Solo bar passed');
  assert.deepEqual(take.notes,render(a.preview).notes);
  values[16]++;
  const other=render(api.packDraft(values).preview);
  assert.notDeepEqual(other.notes.filter(n=>n.ch===1),take.notes.filter(n=>n.ch===1));
  assert.deepEqual(other.sections,take.sections);
  values[15]=0;
  assert(!render(api.packDraft(values).preview).notes.some(n=>n.ch===1));
  console.log('220 templates, file, USB, legacy rejection, slot protection, playback, seed and mute passed');
})().catch(e=>{console.error(e.message.slice(0,350),e.stack.split('\n').slice(-3));process.exitCode=1});
