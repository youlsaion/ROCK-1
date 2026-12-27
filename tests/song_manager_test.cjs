// SPDX-License-Identifier: GPL-3.0-only
// Run from the repository root after tools/song_manager.py.
const fs=require('node:fs'),assert=require('node:assert/strict');
const read=path=>fs.readFileSync(path,'utf8');
const mod=new WebAssembly.Module(fs.readFileSync('build/manager/engine.wasm'));
const deviceObjects=new Map();
let written=0, restarted=false, pending=[], busy=false;
const input={state:'connected',name:'HYP-1 FM-1',open(){},close(){}};
const reply=data=>input.onmidimessage({data:Uint8Array.from(data)});
const out={...input,send(m){
  const id=m[5],op=m[4];
  queueMicrotask(()=>{
    if(op===1){
      assert.notEqual(id,127);
      const b=deviceObjects.get(id)||[], len=b.length;
      for(let p=0;p<Math.max(len,1);p+=64){
        const part=b.slice(p,p+64),bytes=[id,0,p/64,len>>7,len&127,0,part.length];
        for(const v of part)bytes.push(v>>4,v&15);
        reply([240,125,80,67,...bytes,(-bytes.reduce((x,y)=>x+y))&127,247]);
      }
    }else if(op===3){
      assert.equal(id,36);
      for(let i=12;i<m.length-2;i+=2)pending.push(m[i]*16+m[i+1]);
      reply([240,125,80,68,id,m[7],0,247]);
    }else if(op===7){
      assert.equal(id,36);assert.equal(pending.length,3100);
      assert.equal(m[6]*128+m[7],pending.length);
      if(busy){pending=[];reply([240,125,80,68,id,127,4,247]);return}
      deviceObjects.set(id,Uint8Array.from(pending));written++;pending=[];
      reply([240,125,80,68,id,127,0,247]);
    }else if(op===5)restarted=true;
    else assert.fail('Unknown operation');
  });
}};
const mock={requestMIDIAccess:async()=>({inputs:[input],outputs:[out]})};
const api=new Function('navigator',read('web/fm1backup.js').replace(/^export /gm,'')+'\n'+
  read('web/manager/library.js')+'\n'+read('web/manager/usb.js')+'\n'+read('web/manager/solo.js')+
  '\nreturn {openDevice,writeNames,readLibrary,catalogue,renameSong,renderSong,midiFile,engine,spellGuide,spellChord,pitchIndex,textAt,guitarPosition};')(mock);
(async()=>{
  const d=await api.openDevice(),noop=()=>{},objects=await api.readLibrary(d,noop);
  const rows=api.catalogue(mod,objects);
  assert.equal(rows.length,220);
  const row=rows[90];
  api.renameSong(objects,row,'Studio Take');
  assert.throws(()=>api.renameSong(objects,row,'More than twelve'));
  deviceObjects.set(4,new Uint8Array([1]));
  await assert.rejects(api.writeNames(d,objects,null,noop),/changed/);
  assert.equal(written,0);
  deviceObjects.delete(4);
  await api.writeNames(d,objects,null,noop);
  assert.equal(written,1);assert.ok(!restarted);
  const back=await api.readLibrary(d,noop);
  assert.equal(api.catalogue(mod,back)[90].title,'Studio Take');
  const original=back.get(36).slice();
  api.renameSong(objects,row,'Second Take');
  busy=true;
  await assert.rejects(api.writeNames(d,objects,original,noop),/busy/);
  assert.equal(written,1);
  busy=false;
  await api.writeNames(d,objects,original,noop);
  assert.equal(written,2);assert.ok(!restarted);
  assert.equal(api.catalogue(mod,await api.readLibrary(d,noop))[90].title,'Second Take');
  await d.close();
  const s=api.renderSong(mod,back,row,noop);
  assert.ok(s.guide.first>=1&&s.guide.first<=12);
  assert.ok(s.guide.scale&(1<<s.guide.root));
  for(const c of s.changes){
    assert.ok(c.tones);
    assert.equal(c.avoid&c.tones,0);
    assert.equal(c.avoid&~s.guide.scale,0);
  }
  const classic=api.renderSong(mod,new Map(),rows[0],noop);
  assert.equal(classic.guide.mode,'Mixolydian');
  assert.equal(api.spellChord('Abm7/Eb',classic.guide.names),'G#m7/D#');
  const dorian=api.spellGuide({root:3,mode:'Dorian',pool:0x56b},'Eb');
  assert.equal(api.spellChord('C#M7/G#',dorian),'DbM7/Ab');
  assert.equal(api.spellChord('Ebm7',dorian),'Ebm7');
  assert.equal(classic.guide.first,9);
  // The two core notes stay in Pattern A even when the mode adds passing notes.
  for(const r of rows){
    const g=api.engine(mod,new Map());
    assert.ok(g.setup_song(r.id)>0);
    const names=api.spellGuide({root:g.guide_root(),pool:g.song_pool(),blue:g.guide_blue(),
      mode:api.textAt(g,g.guide_mode())},api.textAt(g,g.root_name()));
    assert.ok(names.every((n,i)=>api.pitchIndex(n)===i));
    assert.deepEqual(names,names.map((_,i)=>api.textAt(g,g.display_note(i))));
    let previous;
    for(let k=0;k<5;k++){
      const pos=api.guitarPosition({first:g.guide_fret(),pattern:g.guide_pattern(),
        scale:g.guide_pool(),windowStart:g.guide_window()},k);
      assert.equal(pos.last-pos.first,4);
      assert.ok(pos.first>=1&&pos.last<=17);
      pos.pairs.forEach(([a,b],i)=>{
        assert.ok(a>=pos.first&&b<=pos.last);
        if(previous)assert.equal(a%12,previous[i][1]%12);
        assert.ok(b-a===2||b-a===3);
      });
      previous=pos.pairs;
    }
    const frets=[4,11,7,2,9,4].map(open=>{
      const start=open+g.guide_fret();
      return [0,1,2,3].filter(i=>g.guide_pattern()&(1<<((start+i)%12)));
    });
    assert.deepEqual(frets,[[0,3],[0,3],[0,2],[0,2],[0,2],[0,3]]);
    assert.equal((4+g.guide_fret()+(g.guide_minor()?0:3))%12,g.guide_root());
    assert.equal(g.guide_pattern()&~g.guide_pool(),0);
    if(r.genre==='BLUES')assert.equal(g.guide_blue(),1<<((g.guide_root()+6)%12));
  }
  const solo=classic.changes.filter(c=>c.part==='Solo');
  assert.ok(solo.some(c=>c.name==='E'&&(c.avoid&512)));
  assert.ok(solo.some(c=>c.name==='D'&&(c.tones&512)));
  const dsp=api.engine(mod,back);
  assert.equal(dsp.setup_song(row.id),s.bpm);
  const pcm=[0,1].map(side=>new Float32Array(dsp.memory.buffer,dsp.preview_channel(side),8192));
  const audible=[false,false];
  for(let i=0;i<12;i++){
    dsp.preview_render();
    pcm.forEach((samples,side)=>{
      assert.ok(samples.every(Number.isFinite));
      audible[side] ||= samples.some(x=>Math.abs(x)>0.001);
    });
  }
  assert.ok(audible.every(Boolean));
  assert.equal(s.sections[0].part,'Intro');
  assert.equal(s.sections.at(-1).part,'Outro');
  assert.equal(s.sections.reduce((n,p)=>n+p.bars.length,0)*s.span,s.end);
  for(const ch of [0,1,2,9])assert.ok(s.notes.some(n=>n.ch===ch));
  assert.ok(s.notes.every(n=>n.start>=0 && n.end>n.start && n.end<=s.length));
  const gates=new Map();
  for(const n of s.notes.filter(n=>n.ch===9)){
    assert((gates.get(n.key)||0)<=n.start,'Drum retrigger before note-off');
    gates.set(n.key,n.end);
  }
  const midi=Buffer.from(await api.midiFile(row.title,s).arrayBuffer());
  assert.equal(midi.toString('ascii',0,4),'MThd');
  assert.equal(midi.readUInt16BE(10),5);
  assert.equal(midi.readUInt16BE(12),96);
  console.log('Factory library, safe USB title sync, readback, chart and MIDI passed');
})().catch(e=>{console.error(e);process.exitCode=1});
