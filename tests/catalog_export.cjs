// SPDX-License-Identifier: GPL-3.0-only
// Feed the native catalog_audit passes into the real Song Manager exporter.
// Keep the WASM setup for key spelling, meter and section lengths.
const fs=require('node:fs'),assert=require('node:assert/strict');
const dir=process.argv[2], mod=new WebAssembly.Module(fs.readFileSync('build/manager/engine.wasm'));
const api=new Function(fs.readFileSync('web/manager/library.js','utf8')+
  '\nreturn {renderSong,midiFile,attach(f){const orig=engine;engine=(...args)=>f(orig(...args))}}')();
let stat,ev,cc;
api.attach(e=>({...e,render_pass(){
  const data=new DataView(e.memory.buffer);
  assert.equal(e.change_stride(),40);
  cc.forEach(([_,t,p,name],i)=>{
    const off=e.change_data()+i*40;
    data.setUint32(off,+t,true);data.setUint32(off+4,+p,true);
    new Uint8Array(e.memory.buffer,off+8,24).set(Buffer.from(name+'\0'));
  });
  new Uint32Array(e.memory.buffer,e.event_data(),ev.length*2).set(ev.flatMap(([_,t,v])=>[+t,+v]));
  return 1;
},time_now:()=>+stat[10],change_count:()=>cc.length,event_count:()=>ev.length}));
(async()=>{
for(let id=0;id<220;id++){
 const raw=fs.readFileSync(dir+'/'+id+'.csv','utf8').trim().split(/\r?\n/).map(x=>x.split(','));
 stat=raw.shift();assert.equal(+stat[0],id);ev=raw.filter(a=>a[0]==='E');cc=raw.filter(a=>a[0]==='C');
 const s=api.renderSong(mod,new Map(),{id},()=>{});
 assert.equal(s.bpm,+stat[2]);assert.equal(s.sections.at(-1).part,'Outro');
 assert.ok(s.notes.every(n=>n.start<n.end&&n.end<=s.length));
 const save=async (name,song)=>{
   fs.writeFileSync(dir+'/'+name+'.mid',Buffer.from(await api.midiFile(stat[1],song).arrayBuffer()));
   const {notes,changes,sections,bpm,meter,length}=song;
   fs.writeFileSync(dir+'/'+name+'.json',JSON.stringify({notes,changes,sections,bpm,meter,length}));
 };
 await save(id,s);
 if(!id){
   const jam={mask:7,notes:[{vc:0,key:64,vel:88,start:117,length:65},{vc:1,key:68,vel:98,start:220,length:202},{vc:2,key:60,vel:78,start:s.end-20,length:160}]};
   const j=api.renderSong(mod,new Map(),{id,jam},()=>{});
   assert.equal(j.length,s.end+140);
   for(const n of jam.notes)assert.ok(j.notes.some(x=>x.ch===4+n.vc&&x.start===n.start&&x.end===n.start+n.length));
   await save('jam',j);
 }
}
console.log('220 factory MIDI files and one JAM fixture exported');
})().catch(e=>{console.error(stat,e);process.exitCode=1});
