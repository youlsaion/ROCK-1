// SPDX-License-Identifier: GPL-3.0-only
let previewSession=null;
const previewCache=new WeakMap();
function stopPreview(){
  const s=previewSession;
  if(!s)return;
  previewSession=null;
  $('tempoNow').textContent='';
  clearTimeout(s.timer);
  clearInterval(s.guideTimer);
  clearPlayhead(s);
  $('transport').hidden=true;
  $('hint').hidden=false;
  document.querySelector('#sheet .solo')?.update(null);
  s.worker?.terminate();
  if(s.gm)clearInterval(s.gm.schedulerId);
  s.ctx.close().catch(()=>{});
  $('loopVerse').setAttribute('aria-pressed','false');
  $('preview').textContent='▶ Play MIDI';
  $('preview').classList.remove('playing');
  $('pause').hidden=true;
  $('pause').classList.remove('resume');
  $('pause').textContent='Ⅱ Pause';
}
async function togglePause(){
  const s=previewSession;
  if(!s||$('pause').disabled)return;
  $('pause').disabled=true;
  try{
    if(!s.paused){
      // TinySynth can resume a suspended context when scheduling a new note.
      if(s.gm){s.wasPlaying=s.gm.playing;s.gm.playing=0}
      s.paused=true;
      await s.ctx.suspend();
    }else{
      await s.ctx.resume();
      if(s!==previewSession)return;
      if(s.gm)s.gm.playing=s.wasPlaying;
      s.paused=false;
      s.requestNext?.();
      s.requestNext=null;
    }
    if(s!==previewSession)return;
    $('pause').classList.toggle('resume',s.paused);
    $('pause').textContent=s.paused?'▶ Resume':'Ⅱ Pause';
    $('pause').disabled=false;
  }catch(e){previewError(s,e)}
}
function clearPlayhead(s){
  s.activeChord?.removeAttribute('aria-current');
  s.activeBar?.removeAttribute('aria-current');
  s.activeBar?.style.removeProperty('--elapsed');
  s.activeBar=s.activeChord=null;
}
function revealBar(bar){
  if(typeof guitarUpdate==="function"&&$("guitar").open)return;
  if(!bar||!$('follow').checked||matchMedia('print').matches)return;
  const rect=bar.getBoundingClientRect();
  const top=$('transport').closest('.exports').offsetHeight+$('sheet').querySelector('.guide').offsetHeight;
  if(rect.top<top+8||rect.bottom>innerHeight-20){
    const target=top+Math.max(8,(innerHeight-top-rect.height)*0.32);
    window.scrollBy({top:rect.top-target,behavior:matchMedia('(prefers-reduced-motion: reduce)').matches?'instant':'smooth'});
  }
}
function updatePlayhead(s,take,tick){
  if(tick<0)return;
  if(tick>=take.end){
    if(s.activeBar){
      clearPlayhead(s);
      $('position').textContent=take.length>take.end?'JAM · After Outro':'End';
    }
    return;
  }
  const index=Math.floor(tick/take.span),offset=tick-index*take.span;
  const bar=s.bars[index];
  if(!bar)return;
  if(bar!==s.activeBar){
    clearPlayhead(s);
    s.activeBar=bar;
    bar.setAttribute('aria-current','step');
    revealBar(bar);
  }
  bar.style.setProperty('--elapsed',100*offset/take.span+'%');
  let chord=bar.querySelector('b');
  while(chord?.nextElementSibling&&Number(chord.nextElementSibling.dataset.offset)<=offset)
    chord=chord.nextElementSibling;
  if(chord&&chord!==s.activeChord){
    s.activeChord?.removeAttribute('aria-current');
    s.activeChord=chord;
    chord.setAttribute('aria-current','true');
    $('position').textContent=bar.dataset.part+'  ·  Bar '+(index+1)+' / '+s.bars.length+'  ·  '+chord.firstChild.textContent;
  }
}
function followChords(s,take,start){
  let index=-1;
  $('pause').disabled=false;
  const update=()=>{
    if(s.paused||s!==previewSession)return;
    if(s.upcoming && s.ctx.currentTime>=s.upcoming.at){
      const next=s.upcoming;
      s.upcoming=null;
      start=next.at;s.source=next.source;s.bpm=next.bpm;
      s.tickSeconds=60/(96*s.bpm);
      queueFasterLoop(s,take,start);
    }
    const elapsed=Math.max(0,s.ctx.currentTime-start)/s.tickSeconds;
    if(s.training&&s.loopTicks){
      const pass=Math.floor(elapsed/s.loopTicks);
      $('tempoNow').textContent=s.bpm+' BPM · Pass '+(pass+1);
    }
    const tick=s.from+(s.loopTicks?elapsed%s.loopTicks:elapsed);
    if(index>=0&&take.changes[index].at>tick)index=-1;
    s.chartTick=tick;
    updatePlayhead(s,take,tick);
    while(index+1<take.changes.length&&take.changes[index+1].at<=tick)index++;
    if(typeof guitarUpdate==="function")guitarUpdate(tick,index);
    document.querySelector('#sheet .solo')?.update(tick<take.end?take.changes[index]:null);
  };
  update();
  s.guideTimer=setInterval(update,40);
}
function previewError(s,err){
  if(s && previewSession!==s)return;
  stopPreview();
  status('Audio preview unavailable. '+err.message,true);
}
function streamRock(s,take,nextTempo=null){
  const seconds=nextTempo ? 60/(96*nextTempo.bpm) : s.tickSeconds;
  const {ctx}=s;
  const url=URL.createObjectURL(new Blob([$('workerSource').textContent],{type:'text/javascript'}));
  try{s.worker=new Worker(url)}finally{URL.revokeObjectURL(url)}
  const rate=44100;
  const mix=monitorMix();
  const skip=Math.round(rate*s.from*seconds);
  const totalFrames=Math.ceil(rate*(take.length*seconds+1));
  let frames=totalFrames-skip,next=0;
  const loop=s.loopTicks?ctx.createBuffer(2,Math.round(rate*s.loopTicks*seconds),rate):null;
  if(loop)frames=loop.length;
  // Limit each loaded song to eight seek points. Selecting a new song
  // releases the previous take and its cached engine states.
  const interval=8192*Math.ceil(totalFrames/(8*8192));
  if(!previewCache.has(take))previewCache.set(take,new Map());
  const cache=previewCache.get(take);
  const key=mix.join()+':'+seconds;
  if(cache.key!==key){cache.clear();cache.key=key}
  let checkpoint;
  for(const point of cache.values()){
    if(point.frame<=skip&&(!checkpoint||point.frame>checkpoint.frame))checkpoint=point;
  }
  s.worker.onerror=e=>previewError(s,e);
  s.worker.onmessage=({data})=>{
    if(s!==previewSession)return;
    try{
      if(data.error)throw Error(data.error);
      if(data.checkpoint){
        cache.set(data.checkpoint.frame,data.checkpoint);
        return;
      }
      const count=Math.min(frames,data.block[0].length);
      if(loop){
        data.block.forEach((samples,i)=>loop.copyToChannel(samples.subarray(0,count),i,loop.length-frames));
        frames-=count;
        if(frames){s.worker.postMessage({audio:true});return}
        s.worker.terminate();
        if(s.training)return playPracticeBuffer(s,take,loop,nextTempo);
        const source=ctx.createBufferSource();
        source.buffer=loop;source.loop=true;source.connect(ctx.destination);
        const at=ctx.currentTime+.05;
        source.start(at);followChords(s,take,at);return;
      }
      const buf=ctx.createBuffer(2,count,rate);
      data.block.forEach((samples,i)=>buf.copyToChannel(samples,i));
      const src=ctx.createBufferSource();
      src.buffer=buf;
      src.connect(ctx.destination);
      if(!next)followChords(s,take,ctx.currentTime+0.15);
      next=Math.max(ctx.currentTime+0.015,next||ctx.currentTime+0.15);
      frames-=count;
      if(!frames)src.onended=()=>{if(s===previewSession)stopPreview()};
      src.start(next);
      next+=count/rate;
      // Keep a bounded queue. Only the worker runs the firmware DSP.
      if(frames){
        const request=()=>{
          if(s.paused)s.requestNext=request;
          else s.worker.postMessage({audio:true});
        };
        const wait=next-ctx.currentTime-2;
        if(wait>0)s.timer=setTimeout(request,wait*1000);
        else request();
      }
    }catch(e){previewError(s,e)}
  };
  s.worker.postMessage({audio:true,mod,objects:draft?.preview||objects,id:row.id,skip,checkpoint,interval,mix,bpm:nextTempo?.bpm||s.bpm});
}
async function startPreview(take,from=0,loopTicks=0,training=null,primed=null){
  if(!take||previewSession)return;
  let s;
  try{
    const ctx=primed||new AudioContext();
    rememberSong(row);
    const rock=$('sound').value==='rock';
    $('loopVerse').setAttribute('aria-pressed',String(!!loopTicks));
    s=previewSession={ctx,from,loopTicks,paused:false,tickSeconds:rock?60/(96*take.bpm):Math.round(60000000/take.bpm)/96000000};
    if(training){
      s.training=training;s.bpm=training.bpm;
      s.tickSeconds=60/(96*s.bpm);
    }
    s.bars=document.querySelectorAll('#sheet .bar');
    $('pause').hidden=false;
    $('pause').disabled=true;
    $('hint').hidden=true;
    $('transport').hidden=false;
    $('position').textContent='Starting at bar '+(1+from/take.span)+'…';
    $('preview').classList.add('playing');
    $('preview').textContent='■ Stop';
    await ctx.resume();
    if(s!==previewSession)return;
    if(rock)return streamRock(s,take);
    take=mixedSong(take);
    const bytes=await midiFile(row.title,take).arrayBuffer();
    if(s!==previewSession)return;
    const gm=s.gm=new WebAudioTinySynth({context:ctx,quality:1,voices:64});
    gm.loadMIDI(bytes);
    if(from){
      // Keep tempo/program messages. Anchor at the bar even if it starts with
      // rests, and retrigger pitched notes sustained across this boundary.
      const events=gm.song.ev.filter(e=>e.t>=from||e.m[0]===0xff51||(e.m[0]&240)===192);
      for(const e of events)e.t=Math.max(0,e.t-from);
      for(const n of take.notes){
        if(n.ch!==9&&n.start<from&&n.end>from)events.push({t:0,m:[144+n.ch,n.key,n.vel]});
      }
      gm.song.ev=events.sort((a,b)=>a.t-b.t);
    }
    gm.playMIDI();
    followChords(s,take,gm.playTime);
    const end=ctx.currentTime+(take.length-from)*s.tickSeconds+1.1;
    function checkEnd(){
      if(s!==previewSession)return;
      if(ctx.currentTime>=end)stopPreview();
      else s.timer=setTimeout(checkEnd,200);
    }
    checkEnd();
  }catch(e){previewError(s,e)}
}
