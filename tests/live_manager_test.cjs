// SPDX-License-Identifier: GPL-3.0-only
// Run after building PC Song Manager.
const fs=require('node:fs'),assert=require('node:assert/strict');
const mod=new WebAssembly.Module(fs.readFileSync('build/manager/engine.wasm'));
const read=p=>fs.readFileSync('web/manager/'+p,'utf8');
const live=read('live.js');
const api=new Function(read('../fm1backup.js').replace(/^export /gm,'')+'\n'+read('library.js')+'\n'+read('usb.js')+'\n'+
  live.slice(live.indexOf('function setValues'),live.indexOf('function readSet'))+
  '\nreturn {catalogue,engine,setPacket,setValues,djSelection,fingerprint};')();
const g=new Uint8Array(64);
g.set([80,77,71,76]);g.set([1,0,5],12);g[28]=1;g[61]=4;g[63]=12;
const rows=api.catalogue(mod,new Map([[4,g]]));
assert.deepEqual(rows[4].sets,[3]);
const bytes=api.setPacket(api.setValues(null),api.setValues(g),rows);
assert.equal(bytes.length,63);assert.equal(bytes[21],1);assert.equal(bytes[23],5);
assert.equal(bytes[37],1);assert.equal(bytes[38],4);assert.equal(bytes[40],12);
assert.equal(new DataView(bytes.buffer).getUint32(59,true),api.fingerprint(bytes.slice(0,59)));
for(let style=0;style<3;style++)for(let scope=0;scope<5;scope++){
  g[63]=style*8+scope;
  const settings=api.setValues(g);
  assert.deepEqual(api.djSelection(settings[19]),[scope,style]);
  assert.equal(api.setPacket(api.setValues(null),settings,rows)[40],g[63]);
}
for(const raw of [5,13,21,24,255])assert.deepEqual(api.djSelection(raw),[0,0]);
const legacy=new Uint8Array(152),settings=new Uint8Array(208);
legacy.set([83,83,89,55]);legacy[8]=255;
settings.set([51,78,87,79]);
const mixed=new Map([[4,g],[0,legacy],[2,settings]]);
assert.equal(api.catalogue(mod,mixed)[0].saved,false);
assert(api.engine(mod,mixed).web_store_len(2)<=0);
assert.equal(mixed.get(0)[8],255);
settings[0]^=1;
assert.throws(()=>api.engine(mod,mixed),/incompatible data in settings/);
function render(mix){
  const e=api.engine(mod,new Map());
  e.monitor_mix(...mix);e.rehearsal_tempo(90);
  assert.equal(e.setup_song(0),90);
  const channel=new Float32Array(e.memory.buffer,e.preview_channel(0),8192);
  let sum=0;
  for(let j=0;j<70;j++){
    e.preview_render();
    for(const sample of channel)sum+=sample*sample;
  }
  return sum;
}
const off=render([0,0,0,0,0,0]),bass=render([0,100,0,0,0,0]),half=render([0,50,0,0,0,0]);
console.log({off,bass,half});
assert.equal(off,0);
assert(half>0&&bass>half);
assert.equal(render([0,100,0,0,0,4]),0);
assert.equal(render([0,0,0,0,100,4]),bass);
console.log('Setlist mapping, packet, mute, solo, level, JAM routing and tempo passed');
