// SPDX-License-Identifier: GPL-3.0-only
// node tests/jam_roundtrip.js build
const fs=require('node:fs'), assert=require('node:assert/strict');
const root=process.argv[2]||'build';
const wasm=p=>new WebAssembly.Module(fs.readFileSync(root+'/'+p));
const manager=wasm('manager/engine.wasm'), browser=wasm('emu/amb.wasm');
const lib=new Function(fs.readFileSync('web/fm1backup.js','utf8').replace(/^export /gm,'')+'\n'+
  fs.readFileSync('web/manager/library.js','utf8')+
  '\nreturn {bkRestorePlan,bkDecode,bkEncode,catalogue,renderSong,midiFile}')();
function make(base,total,legacy){
  const entries=[],cap=legacy?700:734;
  for(let page=0;page*cap<total;page++){
    const data=new Uint8Array(legacy?3516:3688), v=new DataView(data.buffer);
    data.set([74,65,77,legacy?49:50,7,0,0,0,total&255,total>>8,base===30?0:1,0,0,0,legacy?1:0,7]);
    for(let j=0;j<cap && j+page*cap<total;j++){
      const i=page*cap+j,t=legacy?i*40:i===2199?131071:i*59,k=16+5*j;
      if(t>=65536&&!v.getUint16(3686,true))v.setUint16(3686,j+1,true);
      v.setUint16(k,t,true);data[k+2]=100;data[k+3]=(i%3)<<6;data[k+4]=60+(i%10);
    }
    entries.push({id:base+page+(legacy&&page?1:0),data});
  }
  return entries;
}
for(const [count,legacy] of [[1400,true],[734,false],[735,false],[1468,false],[1469,false],[2200,false]]){
  const entries=[...make(30,count,legacy),...make(33,count,legacy)];
  const e=new WebAssembly.Instance(browser).exports;
  const {plan}=lib.bkRestorePlan(lib.bkDecode(lib.bkEncode(entries)).objs,(id,data)=>{
    new Uint8Array(e.memory.buffer,e.web_buffer(),data.length).set(data);
    return e.web_valid(id,data.length);
  });
  for(const {id,data} of plan){
    new Uint8Array(e.memory.buffer,e.web_store(id),data.length).set(data);
    e.web_store_set_len(id,data.length);
  }
  e.web_boot();
  const saved=plan.map(({id})=>({id,data:new Uint8Array(e.memory.buffer,e.web_store(id),e.web_store_len(id)).slice()}));
  const objects=new Map(lib.bkDecode(lib.bkEncode(saved)).objs.map(({id,data})=>[id,data]));
  const rows=lib.catalogue(manager,objects);
  for(const row of rows.slice(0,2)){
    assert.equal(row.jam.notes.length,count);
    row.jam.notes.forEach((n,i)=>assert.equal(n.start,legacy?i*40:i===2199?131071:i*59));
  }
  if(count===2200){
    assert.throws(()=>lib.bkRestorePlan(entries.filter(o=>o.id!==32),()=>true),/tail/);
    const song=lib.renderSong(manager,objects,rows[0],()=>{});
    assert.equal(song.notes.filter(n=>n.ch>=4&&n.ch<=6).length,2200);
    assert.ok(lib.midiFile('roundtrip',song).size>10000);
  }
  console.log('Backup → emulator → backup → manager, both slots:',count,legacy?'JAM1':'JAM2');
}
