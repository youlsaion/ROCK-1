// SPDX-License-Identifier: GPL-3.0-only
// Practice is local to this chart. Never rewrite the saved tempo or the exported form.
for(const b of document.querySelectorAll('[data-close]'))b.onclick=()=>b.closest('dialog').close();
let anchor=1,marking=0;
function practiceField(id,text,min,max,value){
  const label=node('label',text),input=node('input');
  Object.assign(input,{id,type:'number',min,max,value,required:true});
  label.append(input);$('practiceFields').append(label);
}
practiceField('barA','First bar',1,1,1);practiceField('barB','Last bar',1,1,1);
practiceField('bpmA','Start BPM',70,190,100);practiceField('bpmB','Goal BPM',70,190,100);
practiceField('bpmStep','Add BPM',1,30,5);practiceField('passes','Every N loops',1,32,1);
function initPractice(){
  anchor=marking=0;
  $('markAB').setAttribute('aria-pressed','false');
  $('barA').max=$('barB').max=song.end/song.span;
  $('barA').value=1;$('barB').value=song.sections[0].bars.length;
  $('bpmA').value=$('bpmB').value=song.bpm;
  $('tempoNow').textContent='';$('loopAB').textContent='↻ Loop 1–'+$('barB').value;
}
function practiceRange(a,b,play){
  marking=0;$('markAB').setAttribute('aria-pressed','false');
  const lo=Math.min(a,b),hi=Math.max(a,b);
  $('barA').value=lo;$('barB').value=hi;
  $('loopAB').textContent='↻ Loop '+lo+'–'+hi;
  document.querySelectorAll('#sheet .bar').forEach((el,i)=>el.classList.toggle('inRange',i>=lo-1&&i<hi));
  if(play)runPractice();
}
$('markAB').onclick=()=>{
  marking=marking?0:1;stopPreview();
  $('markAB').setAttribute('aria-pressed',String(!!marking));
  $('tempoNow').textContent=marking?'Select first bar':'';
};
function selectPracticeBar(n,shift){
  if(marking===2||shift&&anchor){practiceRange(anchor,n,true);return true}
  anchor=n;
  if(marking){practiceRange(n,n,false);marking=2;$('markAB').setAttribute('aria-pressed','true');$('tempoNow').textContent='Select last bar';return true}
  return false;
}
function runPractice(){
  for(const el of $('practiceFields').querySelectorAll('input')){
    if(!el.checkValidity()){$('practicePanel').showModal();el.reportValidity();return}
  }
  const val=id=>+$(id).value;
  if(val('bpmB')<val('bpmA')){$('bpmB').value=val('bpmA')}
  const a=val('barA'),b=val('barB');
  // Limit the stereo loop buffer on long custom forms.
  if((Math.abs(a-b)+1)*song.span*60/(96*val('bpmA'))>300){
    $('practicePanel').close();status('Choose a loop of five minutes or less.',true);return;
  }
  $('practicePanel').close();stopPreview();practiceRange(a,b,false);
  $('sound').value='rock';
  startPreview(song,(val('barA')-1)*song.span,(val('barB')-val('barA')+1)*song.span,
    {bpm:val('bpmA'),goal:val('bpmB'),step:val('bpmStep'),every:val('passes'),count:$('leadIn').checked});
}
$('practiceEdit').onclick=()=>$('practicePanel').showModal();
$('runTrainer').onclick=$('loopAB').onclick=runPractice;
// Queue the next BPM in the same AudioContext. If the renderer is slow,
// keep playing this tempo until the next complete loop boundary.
function queueFasterLoop(s,take,start){
  if(s.bpm>=s.training.goal)return;
  const bpm=Math.min(s.training.goal,s.bpm+s.training.step);
  streamRock(s,take,{bpm,start});
}
function playPracticeBuffer(s,take,buffer,nextTempo){
  const ctx=s.ctx,source=ctx.createBufferSource();
  source.buffer=buffer;source.loop=true;source.connect(ctx.destination);
  let at=ctx.currentTime+.06;
  if(nextTempo){
    const period=s.source.buffer.duration;
    const n=Math.max(s.training.every,Math.ceil((at-nextTempo.start)/period));
    at=nextTempo.start+n*period;
    s.source.stop(at);source.start(at);
    s.upcoming={source,at,bpm:nextTempo.bpm};
    return;
  }
  s.source=source;
  if(s.training.count){
    const [beats,unit]=take.meter.split('/').map(Number);
    for(let i=0;i<beats;i++){
      const click=ctx.createOscillator(),gain=ctx.createGain();
      click.frequency.value=i?880:1320;
      gain.gain.setValueAtTime(.13,at);gain.gain.exponentialRampToValueAtTime(.001,at+.06);
      click.connect(gain).connect(ctx.destination);click.start(at);click.stop(at+.07);
      at+=60*4/(s.bpm*unit);
    }
  }
  source.start(at);followChords(s,take,at);queueFasterLoop(s,take,at);
}

// A JAM replaces its instrument on the FM-1. Keep the same routing in both engines.
const mixer=['Drums','Bass','Keys','VOX','JAM'].map(name=>({name,level:100,mute:false,solo:false}));
function monitorMix(){
  const solo=mixer.some(t=>t.solo);
  return [...mixer.map(t=>t.mute||solo&&!t.solo?0:t.level),row?.jam?.mask||0];
}
function trackOf(ch){return ch===9?0:ch===2?1:ch===0?2:ch===1?3:4}
function mixedSong(take){
  const mix=monitorMix();
  return {...take,notes:take.notes.filter(n=>mix[trackOf(n.ch)]).map(n=>({...n,vel:Math.max(1,Math.round(n.vel*mix[trackOf(n.ch)]/100))}))};
}
function paintMixer(){
  $('mixRows').replaceChildren();
  for(const t of mixer){
    const line=node('div',null,'liveRow');
    line.append(node('strong',t.name));
    for(const key of ['mute','solo']){
      const b=node('button',key[0].toUpperCase());
      b.title=key+' '+t.name;b.setAttribute('aria-label',b.title);b.setAttribute('aria-pressed',t[key]);
      b.onclick=()=>{t[key]=!t[key];b.setAttribute('aria-pressed',t[key]);applyMix()};
      line.append(b);
    }
    const slider=node('input'),level=node('output',t.level+'%');
    slider.type='range';slider.value=t.level;slider.setAttribute('aria-label',t.name+' volume');
    slider.oninput=()=>{t.level=+slider.value;level.textContent=t.level+'%'};
    slider.onchange=applyMix;
    line.append(slider,level);$('mixRows').append(line);
  }
}
function applyMix(){
  $('mixEdit').textContent=mixer.some(t=>t.mute||t.solo||t.level!==100)?'Mixer •':'Mixer';
  const s=previewSession;
  if(!s)return;
  const from=s.loopTicks?s.from:Math.max(0,[...s.bars].indexOf(s.activeBar))*song.span;
  stopPreview();
  if(!s.paused)startPreview(song,from,s.loopTicks,s.training?{...s.training,bpm:s.bpm,count:false}:null);
}
$('mixEdit').onclick=()=>{paintMixer();$('mixPanel').showModal()};
$('mixReset').onclick=()=>{for(const t of mixer)Object.assign(t,{mute:false,solo:false,level:100});paintMixer();applyMix()};

// Store aligned stereo WAVs without a second copy of the full ZIP in RAM.
const crcTable=Uint32Array.from({length:256},(_,v)=>{
  for(let j=0;j<8;j++)v=(v>>>1)^((v&1)?0xedb88320:0);
  return v;
});
async function stemArchive(files){
  const payload=[],directory=[];
  let offset=0;
  function header(...fields){
    const bytes=[];
    for(const [n,width] of fields)for(let i=0;i<width;i++)bytes.push(n>>>(8*i)&255);
    return Uint8Array.from(bytes);
  }
  for(const [name,file] of files){
    let crc=-1;
    for(let i=0;i<file.size;i+=1048576){
      const bytes=new Uint8Array(await file.slice(i,i+1048576).arrayBuffer());
      for(const v of bytes)crc=crcTable[(crc^v)&255]^(crc>>>8);
    }
    const label=utf8.encode(name+'.wav');
    const info=[[20,2],[0,2],[0,2],[0,2],[33,2],[~crc,4],[file.size,4],[file.size,4],[label.length,2],[0,2]];
    const local=header([0x04034b50,4],...info);
    payload.push(local,label,file);
    directory.push(header([0x02014b50,4],[20,2],...info,[0,2],[0,2],[0,2],[0,4],[offset,4]),label);
    offset+=local.length+label.length+file.size;
  }
  const size=directory.reduce((n,b)=>n+b.length,0);
  if(offset+size>0xffffffff)throw Error('ZIP too large. Solo fewer tracks.');
  return new Blob([...payload,...directory,header([0x06054b50,4],[0,4],[files.length,2],[files.length,2],[size,4],[offset,4],[0,2])],{type:'application/zip'});
}
let stemJob;
$('stems').onclick=async()=>{
  if(stemJob){stemJob.cancel();return}
  stopPreview();
  const mix=monitorMix(),files=[],name=stem();
  const tracks=mixer.map((_,i)=>i).filter(i=>mix[i]&&song.notes.some(n=>trackOf(n.ch)===i));
  const url=URL.createObjectURL(new Blob([$('workerSource').textContent],{type:'text/javascript'}));
  try{
    if(!tracks.length)throw Error('No audible tracks selected.');
    $('stems').textContent='Cancel ZIP';$('mixRows').inert=$('mixReset').disabled=true;
    for(const i of tracks){
      const file=await new Promise((resolve,reject)=>{
        const job=new Worker(url);
        function finish(file,error){job.terminate();if(error)reject(Error(error));else resolve(file)}
        stemJob={cancel:()=>finish(null,'Export cancelled.')};
        job.onerror=e=>finish(null,e.message);
        job.onmessage=({data})=>{
          if(data.file||data.error)finish(data.file,data.error);
          else $('stemProgress').textContent=mixer[i].name+' · '+data.percent+'%';
        };
        job.postMessage({wav:true,mod,objects:draft?.preview||objects,id:row.id,ticks:song.length,mix:mix.map((v,k)=>k===5||i===k?v:0)});
      });
      files.push([mixer[i].name,file]);
    }
    $('stemProgress').textContent='Packaging…';
    $('stems').disabled=true;
    download(name+'-stems.zip',await stemArchive(files));
    $('stemProgress').textContent=files.length+' stereo tracks exported.';
  }catch(e){$('stemProgress').textContent=e.message}
  finally{
    URL.revokeObjectURL(url);stemJob=null;$('stems').textContent='Download stems ZIP ↓';
    $('mixRows').inert=$('mixReset').disabled=$('stems').disabled=false;
  }
};
$('mixPanel').onclose=()=>stemJob?.cancel();


// Setlist packet v7. Send only editable bytes, never a replacement global bank.
function setValues(g){
  return Uint8Array.from([...Array.from({length:17},(_,i)=>g?.[12+i]||0),g?.[61]||0,g?.[62]||0,g?.[63]||0]);
}
function djSelection(raw){
  const scope=raw&7,style=raw>>3;
  return scope<=4 && style<=2 ? [scope,style] : [0,0];
}
function setPacket(before,after,items){
  const packet=new Uint8Array(63);
  packet[0]=7;packet.set(before,1);packet.set(after,21);
  for(const r of items)if(r.m)packet[40+r.m]=r.src+1;
  new DataView(packet.buffer).setUint32(59,fingerprint(packet.subarray(0,59)),true);
  return packet;
}
function readSet(){
  const values=new Uint8Array(20);
  for(const [i,line] of [...$('setRows').children].entries()){
    values[i]=+line.querySelector('select').value;
    if(values[i]&&line.querySelector('input').checked)values[17+(i>>3)]|=1<<(i%8);
  }
  values[16]=+$('setOn').checked;
  values[19]=$('djRange').selectedIndex+8*$('djStyle').selectedIndex;
  return values;
}
$('setEdit').onclick=()=>{
  stopPreview();
  const v=setValues(objects.get(4));
  $('setOn').checked=!!v[16];
  [$('djRange').selectedIndex,$('djStyle').selectedIndex]=djSelection(v[19]);
  $('setRows').replaceChildren();
  const choices=node('select');
  choices.add(new Option('— Empty —','0'));
  for(const r of [...rows].sort((a,b)=>!!b.m-!!a.m))
    choices.add(new Option((r.m?'':r.genre+' ')+r.number+'  ·  '+r.title,r.id+1));
  for(let i=0;i<16;i++){
    const line=node('div',null,'liveRow'),sel=choices.cloneNode(true),wait=node('input');
    sel.value=String(v[i]);if(sel.selectedIndex<0)sel.value='0';
    sel.setAttribute('aria-label','Song '+(i+1));
    wait.type='checkbox';wait.checked=!!(v[17+(i>>3)]&(1<<(i%8)));
    const label=node('label',' Wait');label.prepend(wait);
    line.append(node('strong',pad2(i+1)),sel,label);
    for(const d of [-1,1]){
      const b=node('button',d<0?'↑':'↓');b.disabled=i+d<0||i+d>=16;
      b.onclick=()=>{
        const next=$('setRows').children[i+d],other=next.querySelector('select'),w=next.querySelector('input');
        [sel.value,other.value]=[other.value,sel.value];[wait.checked,w.checked]=[w.checked,wait.checked];
        other.focus();
      };
      line.append(b);
    }
    $('setRows').append(line);
  }
  $('sendSet').disabled=!connected||!online||changed;
  $('setBackup').disabled=!objects.get(4);
  $('setNote').textContent=changed?'Sync pending titles first.':!connected?'Connect FM-1 to send, or open a backup containing settings to export.':'Stop playback before sending. A backup will download first.';
  $('setPanel').showModal();
};
$('setBackup').onclick=()=>{
  const v=readSet(),g=new Uint8Array(64);
  g.set(objects.get(4));g.set(v.slice(0,17),12);g.set(v.slice(17),61);
  const items=new Map(objects);items.set(4,g);
  catalogue(mod,items);
  download('ROCK-1-Setlist.p1bak',new Blob([bkEncode([...items].map(([id,data])=>({id,data})),info)]));
  $('setNote').textContent='Backup downloaded. Your original library is unchanged.';
};
$('sendSet').onclick=async()=>{
  if(busy||changed||!online||!connected)return;
  const device=connected,after=readSet(),note=text=>$('setNote').textContent=text;
  busy=true;controls();$('setPanel').inert=true;
  try{
    if(!sameBytes(await device.read(119,1200).catch(()=>[]),[7]))throw Error('Setlist sync requires a connected FM-1 running v0.9.9 or later.');
    const latest=await readLibrary(device,note);
    for(const k of [28,29,36])if(!sameBytes(objects.get(k)||[],latest.get(k)||[]))throw Error('Songs changed. Reconnect before editing.');
    const before=setValues(latest.get(4));
    if(!sameBytes(before,setValues(objects.get(4))))throw Error('Setlist changed. Reconnect first.');
    const items=catalogue(mod,latest);
    download('ROCK-1-before-setlist.p1bak',new Blob([bkEncode([...latest].map(([id,data])=>({id,data})),info)]));
    note('Writing and verifying…');
    if(!await device.create(setPacket(before,after,items)))throw Error('Setlist not confirmed.');
    const back=await device.read(4);
    if(!sameBytes(setValues(back),after))throw Error('Readback failed. Reconnect to verify.');
    objects.set(4,back);
    for(const r of rows)r.sets=Array.from({length:16},(_,i)=>i+1).filter(i=>after[i-1]===r.id+1);
    list();$('setPanel').close();status('Setlist synced and verified.');
  }catch(e){note(e.message);status(e.message,true)}
  finally{busy=false;$('setPanel').inert=false;controls()}
};

$('toEmu').onclick=()=>{
  try{
    let d=draft;
    if(!d){
      const base=readArrangement(row,objects);
      d={...base,values:base.initial,title:checkTitle(row.title.slice(0,12))};
      Object.assign(d,packDraft(d.values,d));
    }
    const path=location.protocol==='file:'?'../emu/ROCK-1.html':'../emu/';
    openRockTab(path,{song:songDocument(d)},msg=>status(msg,true));
  }catch(e){status(e.message,true)}
};
receiveRockTab(data=>{
  try{
    const map=new Map(Object.entries(data.library).map(([k,v])=>[+k,v]));
    library(map,'Emulator');
    const target=rows.find(r=>r.id===data.id);
    if(!target)throw Error('Save your arrangement on the emulator first.');
    $('filter').value=target.m?'my':'all';select(target);$('editSong').click();
  }catch(e){status(e.message,true)}
});
