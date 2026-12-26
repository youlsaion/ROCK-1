// SPDX-License-Identifier: GPL-3.0-only
// Run from the project root after tools/song_manager.py.
const fs=require('node:fs'),assert=require('node:assert/strict');
const mod=new WebAssembly.Module(fs.readFileSync('build/manager/engine.wasm'));
const objects=new Map();
let file,last=-1;
const {catalogue,renderSong,renderWav,engine}=new Function('postMessage',
  fs.readFileSync('web/manager/library.js','utf8')+'\n'+fs.readFileSync('web/manager/preview-worker.js','utf8')+
  '\nreturn {catalogue,renderSong,renderWav,engine};')(m=>{
    if(m.file)file=m.file;
    else {assert(m.percent>last);last=m.percent}
  });
(async()=>{
 const row=catalogue(mod,objects)[0];
 const song=renderSong(mod,objects,row,()=>{});
 renderWav({mod,objects,id:row.id,ticks:song.length});
 const buf=Buffer.from(await file.arrayBuffer());
 assert.equal(last,100);assert.equal(file.type,'audio/wav');
 assert.equal(buf.toString('ascii',0,4),'RIFF');
 assert.equal(buf.toString('ascii',8,16),'WAVEfmt ');
 assert.equal(buf.readUInt32LE(4),buf.length-8);
 assert.equal(buf.readUInt16LE(22),2);assert.equal(buf.readUInt32LE(24),44100);
 assert.equal(buf.readUInt16LE(34),16);assert.equal(buf.readUInt32LE(40),buf.length-44);
 assert.equal(buf.length,44+4*Math.ceil(44100*(song.length*60/(96*song.bpm)+1)));
 const e=engine(mod,objects);e.setup_song(row.id);e.preview_render();
 const samples=[0,1].map(i=>new Float32Array(e.memory.buffer,e.preview_channel(i),8192));
 let audible=false;
 for(let i=0;i<8192;i++)for(let c=0;c<2;c++){
   const v=buf.readInt16LE(44+i*4+c*2);
   assert.equal(v,Math.max(-32768,Math.min(32767,Math.round(32768*samples[c][i])))||0);
   if(v)audible=true;
 }
 assert(audible);
 console.log(row.title,song.bpm,buf.length,'bytes: stereo PCM matches preview, complete duration OK');
})().catch(e=>{console.error(e);process.exitCode=1});
