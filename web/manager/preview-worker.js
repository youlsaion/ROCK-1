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
