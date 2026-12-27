// SPDX-License-Identifier: GPL-3.0-only
// Build both WASMs first. Compare the same panel events, then preview and WAV.
const fs=require('node:fs'),assert=require('node:assert/strict');
const modules=['emu/amb','manager/engine'].map(path=>new WebAssembly.Module(fs.readFileSync('build/'+path+'.wasm')));
function panel(mod){
  const e=new WebAssembly.Instance(mod).exports;
  e.web_master(2800);e.web_seed(37);e.web_boot();
  const outputs=[e.web_out_l(),e.web_out_r()].map(p=>Buffer.from(e.memory.buffer,p,4096));
  return {e,outputs};
}
function compare(g){
  const [a,b]=modules.map(panel);
  for(let j=0;j<1200;j++){
    for(const {e} of [a,b]){
      if(j===220)e.web_select_genre(g);
      if(j===270){assert.equal(e.web_genre(),g);e.web_buttons(1<<10)}
      if(j===274)e.web_buttons(0);
      e.web_render(1024);
    }
    for(let c=0;c<2;c++)assert(a.outputs[c].equals(b.outputs[c]),'panel mismatch '+[g,j,c]);
  }
}
async function wav(id){
  const src=f=>fs.readFileSync('web/manager/'+f+'.js','utf8');
  let file,block;
  const api=new Function('postMessage',src('library')+'\n'+src('preview-worker')+'\nreturn {renderAudio,renderWav}')(m=>{
    if(m.file)file=m.file;
    if(m.block)block=m.block;
  });
  const input={id,mod:modules[1],objects:new Map(),ticks:3840,mix:[100,100,100,100,100,0]};
  api.renderWav(input);
  const pcm=Buffer.from(await file.arrayBuffer());
  assert.equal(pcm.readUInt32LE(24),44100);
  assert.equal(pcm.readUInt32LE(40),pcm.length-44);
  let peak=0;
  for(let p=44;p<pcm.length;){
    api.renderAudio(p===44?input:{});
    for(let i=0;i<8192&&p<pcm.length;i++)for(let c=0;c<2;c++,p+=2){
      const v=Math.round(block[c][i]*32768);
      peak=Math.max(peak,Math.abs(v));
      assert.equal(pcm.readInt16LE(p),Math.max(-32768,Math.min(32767,v))||0);
    }
  }
  assert(peak>0);
  console.log('WAV matches preview',id,(pcm.length-44)/4,'frames, peak',peak);
}
(async()=>{
  for(const g of [9,2,15,0]){
    compare(g);
    await wav(g*10);
  }
})().catch(e=>{console.error(e);process.exitCode=1});
