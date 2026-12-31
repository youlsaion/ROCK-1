// SPDX-License-Identifier: GPL-3.0-only
// node tests/human_touch.js build [previous-build-dir]
// Compare complete arrangements from independent Song Manager WASM instances.
const fs=require('node:fs'),assert=require('node:assert/strict');
const root=process.argv[2]||'build', previous=process.argv[3];
const wasm=dir=>new WebAssembly.Module(fs.readFileSync(dir+'/manager/engine.wasm'));
const mod=wasm(root), old=previous&&wasm(previous);
const {catalogue,renderSong,midiFile}=new Function(fs.readFileSync('web/fm1backup.js','utf8').replace(/^export /gm,'')+'\n'+fs.readFileSync('web/manager/library.js','utf8')+
 '\nreturn {catalogue,renderSong,midiFile}')();
const map=new Map(),rows=catalogue(mod,map);
const render=(module,id)=>renderSong(module,map,rows[id],()=>{});
function phrase(song,sec,ch){
 const start=(sec.bar-1)*song.span,end=start+sec.bars.length*song.span;
 return song.notes.filter(n=>n.ch===ch&&n.start>=start&&n.start<end).map(n=>[n.start-start,n.key,n.vel,n.end-n.start]);
}
for(const id of [0,10,20,110,180,190]){
 const song=render(mod,id);
 const verses=song.sections.filter(s=>s.part==='Verse'), cs=song.sections.filter(s=>s.part==='Chorus');
 assert.equal(verses.length,2);assert.equal(cs.length,3);
 assert.equal(song.sections.at(-1).part,'Outro');
 assert(song.notes.every(n=>n.key>=0&&n.key<128&&n.vel>0&&n.vel<=127&&n.end>n.start));
 const changed=[9,2,0].map(ch=>{
  const pair=verses.map(v=>phrase(song,v,ch));
  assert(pair.every(x=>x.length));assert.notDeepEqual(pair[0],pair[1]);
  return pair.map(x=>x.length).join('/');
 });
 assert(phrase(song,cs[2],9).some(n=>n[1]===49));
 const repeat=render(mod,id);
 assert.deepEqual(repeat.notes,song.notes);
 if(old){
  const prior=render(old,id);
  assert.equal(song.bpm,prior.bpm);
  assert.equal(song.end,prior.end);
  assert.deepEqual(song.sections,prior.sections);
  for(const ch of [9,2,0])assert.notDeepEqual(phrase(prior,verses[1],ch),phrase(song,verses[1],ch));
 }
 console.log(rows[id].genre,rows[id].title,song.bpm,'BPM',song.end/song.span,'bars',changed.join(' '),midiFile(rows[id].title,song).size);
}
