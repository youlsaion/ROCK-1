// SPDX-License-Identifier: GPL-3.0-only
let dsp, channels,frame,interval;
function renderBlock(){
  dsp.preview_render();
  frame+=8192;
  if(frame%interval===0){
    // The freestanding engine keeps all persistent state in linear memory.
    const memory=dsp.memory.buffer.slice(0);
    postMessage({checkpoint:{frame,memory}},[memory]);
  }
}
function renderAudio(data){
  if(data.mod){
    dsp=engine(data.mod,data.objects);
    if(data.bpm)dsp.rehearsal_tempo(data.bpm);
    if(data.mix)dsp.monitor_mix(...data.mix);
    if(dsp.setup_song(data.id)<=0)throw Error('Cannot load ROCK-1 sounds.');
    channels=[0,1].map(i=>new Float32Array(dsp.memory.buffer,dsp.preview_channel(i),8192));
    interval=data.interval;
    frame=data.checkpoint?.frame||0;
    if(frame)new Uint8Array(dsp.memory.buffer).set(new Uint8Array(data.checkpoint.memory));
    // Advance silently from the nearest checkpoint, keeping effects and JAM intact.
    while(frame+8192<=data.skip)renderBlock();
  }
  renderBlock();
  const block=channels.map(c=>c.slice((data.skip||0)%8192));
  postMessage({block},block.map(c=>c.buffer));
}

// Render one full arrangement, including the same release tail as preview.
// Chunked PCM keeps the JS heap independent of song length.
function renderWav({mod,objects,id,ticks,mix}){
  const e=engine(mod,objects);
  if(mix)e.monitor_mix(...mix);
  const bpm=e.setup_song(id), rate=44100;
  if(!(bpm>0 && ticks>0))throw Error('Cannot load ROCK-1 audio.');
  const frames=Math.ceil(rate*(ticks*60/(96*bpm)+1)), size=frames*4;
  if(!Number.isSafeInteger(size)||size>0xffffffff-36)throw Error('Song exceeds the WAV file size limit.');
  const h=new DataView(new ArrayBuffer(44));
  function tag(i,s){for(let j=0;j<s.length;j++)h.setUint8(i+j,s.charCodeAt(j))}
  tag(0,'RIFF'); h.setUint32(4,size+36,true); tag(8,'WAVEfmt ');
  h.setUint32(16,16,true); h.setUint16(20,1,true); h.setUint16(22,2,true);
  h.setUint32(24,rate,true); h.setUint32(28,rate*4,true);
  h.setUint16(32,4,true); h.setUint16(34,16,true); tag(36,'data'); h.setUint32(40,size,true);
  const parts=[h], channels=[0,1].map(c=>new Float32Array(e.memory.buffer,e.preview_channel(c),8192));
  let last=-1;
  for(let start=0;start<frames;start+=8192){
    e.preview_render();
    const n=Math.min(8192,frames-start), pcm=new DataView(new ArrayBuffer(n*4));
    for(let i=0;i<n;i++)for(let c=0;c<2;c++){
      const v=Math.round(channels[c][i]*32768);
      pcm.setInt16(i*4+c*2,Math.max(-32768,Math.min(32767,v)),true);
    }
    parts.push(new Blob([pcm]));
    const percent=Math.floor(100*(start+n)/frames);
    if(percent!==last){last=percent;postMessage({percent})}
  }
  postMessage({file:new Blob(parts,{type:'audio/wav'})});
}
