// SPDX-License-Identifier: GPL-3.0-only
// The chart clock, mixer and trainer are shared with the main transport.
let guitarPainted='',guitarFrame=0,guitarFullscreen=false;
// Match the FM-1. Prefer thirds and sevenths, then a nearby chord tone.
// Only use pitch classes present in the next voicing, including altered keys.
function landingMask(current,next){
  const root=pitchIndex(next.name.match(/^[A-G][#b]?/)?.[0]||'C');
  let targets=0;
  for(const interval of [3,4,10,11])targets|=next.tones&(1<<((root+interval)%12));
  if(targets)return targets;
  for(let distance=0;distance<=6;distance++){
    for(let offset=0;offset<12;offset++){
      const pc=(root+offset)%12;
      if((next.tones>>pc&1)&&((current>>((pc+distance)%12)|current>>((pc+12-distance)%12))&1))return 1<<pc;
    }
  }
  return next.tones&-next.tones;
}
const boardPrefs=['noteSet','noteLabel','tuning','capo','leftHand'];
for(let n=0;n<=12;n++)$('capo').add(new Option(n?'Capo '+n:'No capo',n));
for(const id of boardPrefs){
  const el=$(id),key='rockBoard.'+id;
  try{
    const value=Number(localStorage.getItem(key));
    if(id==='leftHand')el.checked=value===1;
    else if(Number.isInteger(value)&&value>=0&&value<el.length)el.selectedIndex=value;
  }catch{}
  el.onchange=()=>{
    try{localStorage.setItem(key,id==='leftHand'?Number(el.checked):el.selectedIndex)}catch{}
    guitarPainted='';guitarUpdate(previewSession?.chartTick||0);
  };
}
function boardMask(g,c,targets,mode){
  if(mode===5)return c.tones;
  if(mode===4)return g.scale;
  if(!mode)return g.pool|g.scale|g.blue|c.tones|targets;
  return [[],[0,2,4,7,9],[0,3,5,7,10],[0,3,5,6,7,10]][mode]
    .reduce((mask,i)=>mask|(1<<((g.root+i)%12)),0);
}
function guitarBoard(c,box,targets,next){
  const g=song.guides?.[c.shift||0]||song.guide;
  const capo=+$('capo').value,tuning=$('tuning').selectedIndex,mirror=$('leftHand').checked;
  const mode=$('noteSet').selectedIndex,mask=boardMask(g,c,targets,mode);
  const strings=[[4,11,7,2,9,4],[4,11,7,2,9,2],[3,10,6,1,8,3]][tuning];
  const degree=['R','♭2','2','♭3','3','4','♭5','5','♭6','6','♭7','7'];
  const {first:start,last:end,pairs}=box===5?{first:0,last:24}:guitarPosition(g,box);
  // Fret labels are absolute. Move a covered box up an octave, staying on the neck.
  const shift=box===5?capo:start<capo?Math.min(12,24-end):0;
  const first=start+shift,last=box===5?24:end+shift;
  const column=f=>mirror?last-f:f-first;
  const root=pitchIndex(c.name.match(/^[A-G][#b]?/)?.[0]||g.names[g.root]);
  $('gKey').textContent=g.names[g.root]+' '+g.mode;
  const names=(song.guides?.[next?.shift||0]||song.guide).names;
  $('gTargets').textContent=names.filter((_,pc)=>targets>>pc&1).join(' · ');
  const svg=document.createElementNS('http://www.w3.org/2000/svg','svg');
  const step=box===5?49:142,w=48+(last-first+1)*step;
  svg.setAttribute('viewBox','0 0 '+w+' 304');
  svg.style.minWidth=box===5?'970px':'320px';
  const draw=(tag,attrs,label)=>{
    const el=document.createElementNS(svg.namespaceURI,tag);
    for(const [key,val] of Object.entries(attrs))el.setAttribute(key,val);
    if(label!=null)el.textContent=label;
    svg.append(el);
  };
  const label=(x,y,str,color)=>draw('text',{x,y:y+6,fill:color,'text-anchor':'middle','font-size':18,'font-family':'sans-serif'},str);
  for(let f=first;f<=last;f++){
    const x=40+column(f)*step;
    draw('rect',{x,y:32,width:step,height:264,fill:[3,5,7,9,0].includes(f%12)?'#202e32':'#172125',stroke:'#4c6064'});
    label(x+step/2,15,f,'#cfdddd');
  }
  strings.forEach((open,i)=>{
    const y=54+i*44;
    label(18,y,capo||tuning?g.names[(open+capo)%12]:'eBGDAE'[i],'#c7d5d7');
    draw('line',{x1:40,y1:y,x2:w-8,y2:y,stroke:'#546369','stroke-width':1+i*.32});
    for(let f=first;f<=last;f++){
      const pc=(open+f)%12,bit=1<<pc,x=40+(column(f)+.5)*step;
      if(!(mask&bit))continue;
      const passing=!mode&&(c.avoid&bit)&&!(c.tones&bit);
      const color=pc===root?'#ff9463':c.tones&bit?'#70e7db':passing?'#ffa9aa':
        (mode||tuning||!pairs?g.pattern&bit:pairs[i].includes(f-shift))?'#f7f5e9':'#9dabb3';
      if(pc===g.root)draw('circle',{cx:x,cy:y,r:21,stroke:'#ffda65','stroke-width':2,fill:'none'});
      if(targets&bit)draw('circle',{cx:x,cy:y,r:18.5,stroke:'#7bf89b','stroke-width':3,fill:'none','data-target':names[pc]});
      if(!passing)draw('circle',{cx:x,cy:y,r:17,fill:color});
      label(x,y,passing?'×':$('noteLabel').selectedIndex?degree[(pc+12-g.root)%12]:g.names[pc],passing?color:'#111b20');
    }
  });
  $('gBoard').replaceChildren(svg);
}
function guitarUpdate(tick,i){
  if(!$('guitar').open||!song)return;
  const seq=song.changes,s=previewSession;
  if(i==null)i=seq.findLastIndex(c=>c.at<=tick);
  i=Math.max(0,i);
  const c=seq[i],box=$('gBox').selectedIndex;
  if(!c)return;
  let next=seq[i+1];
  if(s?.loopTicks&&(!next||next.at>=s.from+s.loopTicks))next=seq.findLast(v=>v.at<=s.from);
  const stamp=c.part.toUpperCase()+'  /  BAR '+Math.min(song.end/song.span,1+Math.floor(tick/song.span))+'  ·  '+(s?.bpm||song.bpm)+' BPM';
  if($('gBar').textContent!==stamp)$('gBar').textContent=stamp;
  if($('gNow').textContent!==c.name)$('gNow').textContent=c.name;
  if($('gNext').textContent!==(next?.name||'—'))$('gNext').textContent=next?.name||'—';
  const at=Math.min(seq[i+1]?.at??song.end,s?.loopTicks?s.from+s.loopTicks:song.end);
  const clicks={'6/8':2,'12/8':4}[song.meter]||parseInt(song.meter,10);
  const beats=+$('gLand').value;
  const targets=s&&next&&beats&&tick<at&&at-tick<=beats*song.span/clicks&&next.tones!==c.tones
    ?landingMask(c.tones,next):0;
  const key=i+'-'+box+'-'+targets+'-'+(next?.shift||0);
  if(guitarPainted!==key){guitarBoard(c,box,targets,next);guitarPainted=key}
}
function refreshGuitar(){
  if(!$('guitar').open)return;
  const s=previewSession;
  $('gPlay').textContent=!s?'▶ Play':s.paused?'▶ Resume':'Ⅱ Pause';
  $('gPlay').disabled=!!s&&$('pause').disabled;
  $('gStop').disabled=$('gMarkA').disabled=$('gMarkB').disabled=!s;
  $('gLoop').textContent=$('loopAB').textContent;
  $('gNote').textContent=$('status').classList.contains('error')?$('status').textContent:$('tempoNow').textContent;
  mixer.forEach((t,i)=>$('gMutes').children[i].setAttribute('aria-pressed',t.mute));
  if(!s)guitarUpdate(0,0);
}
$('gOpen').onclick=()=>{
  if(!song)return;
  $('gTitle').textContent='GUITAR PRACTICE   /   '+row.title;
  $('gSolo').disabled=!song.sections.some(s=>s.part==='Solo');
  guitarPainted='';
  $('guitar').showModal();
  guitarUpdate(previewSession?.chartTick||0);
  refreshGuitar();guitarFrame=setInterval(refreshGuitar,200);
};
$('gFull').onclick=async()=>{
  try{
    if(document.fullscreenElement)await document.exitFullscreen();
    else{await document.documentElement.requestFullscreen();guitarFullscreen=true}
  }catch{$('gFull').textContent='Use F11'}
};
document.addEventListener('fullscreenchange',()=>{
  $('gFull').textContent=document.fullscreenElement?'Window':'Full screen';
  if(!document.fullscreenElement)guitarFullscreen=false;
});
$('guitar').onclose=()=>{
  clearInterval(guitarFrame);
  if(guitarFullscreen&&document.fullscreenElement)document.exitFullscreen().catch(()=>{});
};
$('gLand').onchange=$('gBox').onchange=()=>guitarUpdate(previewSession?.chartTick||0);
$('gPlay').onclick=()=>previewSession?togglePause():startPreview(song,0);
$('gStop').onclick=()=>stopPreview();
function guitarMark(first){
  const bar=Math.min(song.end/song.span,1+Math.floor((previewSession?.chartTick||0)/song.span));
  if(first)practiceRange(bar,bar,false);
  else practiceRange(+$('barA').value,bar,true);
  refreshGuitar();
}
$('gMarkA').onclick=()=>guitarMark(true);
$('gMarkB').onclick=()=>guitarMark(false);
$('gLoop').onclick=()=>runPractice();
$('gSolo').onclick=()=>{
  const s=song.sections.find(v=>v.part==='Solo');
  if(s)practiceRange(s.bar,s.bar+s.bars.length-1,true);
};
$('gTrainer').onclick=()=>$('practiceEdit').click();
$('gMixer').onclick=()=>$('mixEdit').click();
for(const t of mixer){
  const b=node('button',t.name);
  b.onclick=()=>{t.mute=!t.mute;applyMix();refreshGuitar()};
  $('gMutes').append(b);
}

// One portable arrangement, never the backup, USB state, recorded notes or file path.
const guitarFields=['barA','barB','bpmA','bpmB','bpmStep','passes'];
function backingDocument(){
  if(draft)return songDocument(draft);
  const src=readArrangement(row,objects),values=src.initial;
  return songDocument({...src,title:row.title.slice(0,12),values,record:packDraft(values,src).record});
}
function backingURL(){
  const fields=guitarFields.map(id=>{
    if(!$(id).checkValidity())throw Error('Check the Tempo Trainer settings first.');
    return Number($(id).value);
  });
  const d=backingDocument();
  parseSongFile(JSON.stringify(d));
  // Compact the two byte arrays to keep links short even with a full edited record.
  for(const key of ['base','record'])if(d[key])d[key]=btoa(String.fromCharCode(...d[key]));
  const bytes=new TextEncoder().encode(JSON.stringify({v:1,d,fields,box:$('gBox').selectedIndex,
    count:$('leadIn').checked,mix:mixer.map(t=>[t.level,t.mute,t.solo])}));
  if(bytes.length>12000)throw Error('This song is too large for a link. Save a song file instead.');
  const encoded=btoa(String.fromCharCode(...bytes)).replaceAll('+','-').replaceAll('/','_').replace(/=+$/,'');
  const url=new URL(location.protocol==='file:'?'https://youlsaion.github.io/ROCK-1/manager/':location.href);
  url.search='';url.hash='jam='+encoded+'.'+bkCrc32(bytes).toString(16);
  return url.href;
}
function readBacking(text){
  const bad=()=>{throw Error('Invalid or incomplete ROCK-1 backing link.')};
  if(text.length>16500)bad();
  const m=text.trim().match(/#jam=([A-Za-z0-9_-]{1,16000})\.([0-9a-f]{1,8})$/);
  if(!m)bad();
  const bytes=Uint8Array.from(atob(m[1].replaceAll('-','+').replaceAll('_','/')),c=>c.charCodeAt(0));
  if(bkCrc32(bytes).toString(16)!==m[2])bad();
  const data=JSON.parse(new TextDecoder('utf-8',{fatal:true}).decode(bytes));
  const {fields,box,count,mix}=data;
  const int=(x,min,max)=>Number.isInteger(x)&&x>=min&&x<=max;
  if(data.v!==1||!int(box,0,5)||typeof count!=='boolean'||!Array.isArray(fields)||fields.length!==6||
    !fields.every((n,i)=>int(n,[1,1,70,70,1,1][i],[65535,65535,190,190,30,32][i]))||
    !Array.isArray(mix)||mix.length!==5||!mix.every(t=>Array.isArray(t)&&t.length===3&&int(t[0],0,100)&&
      typeof t[1]==='boolean'&&typeof t[2]==='boolean'))bad();
  for(const key of ['base','record']){
    const field=data.d?.[key];
    if(key==='base'&&field===undefined)continue;
    if(typeof field!=='string')bad();
    data.d[key]=Array.from(atob(field),c=>c.charCodeAt(0));
  }
  return {doc:parseSongFile(JSON.stringify(data.d)),fields,box,count,mix};
}
function openBacking(text,fromLink=false){
  if(busy||changed||worker)throw Error('Finish loading or save pending names first.');
  const data=readBacking(text);
  if(!canLeave())return;
  const {doc}=data;
  stopPreview();
  $('sharePanel').close();$('guitar').close();
  beginDraft(doc.title,doc.values,true,doc.source);
  loadSong({...data,fromLink});
}
function guitarLoaded({fields,box,count,mix,fromLink}){
  guitarFields.forEach((id,i)=>$(id).value=Math.min(fields[i],+$(id).max));
  practiceRange(+$('barA').value,+$('barB').value,false);
  $('leadIn').checked=count;$('gBox').selectedIndex=box;
  mix.forEach(([level,mute,solo],i)=>Object.assign(mixer[i],{level,mute,solo}));
  applyMix();
  if(!fromLink){$('gOpen').click();return}
  $('launchTitle').textContent=row.title;
  $('launchInfo').textContent=song.key+' · '+$('bpmA').value+' BPM · Bars '+$('barA').value+'–'+$('barB').value;
  $('launch').showModal();
}
$('launchGuitar').onclick=()=>{$('launch').close();$('gOpen').click()};
$('playAlong').onclick=()=>{$('launch').close();$('gOpen').click();runPractice()};
// Keep copied links compatible with 1.0.1. Shorten only the QR payload.
async function qrLink(url){
  if(!window.CompressionStream)return url;
  const [base,fragment]=url.split('#jam=');
  const stream=new Blob([fragment]).stream().pipeThrough(new CompressionStream('deflate'));
  const packed=new Uint8Array(await new Response(stream).arrayBuffer());
  return base+'#jamz='+btoa(String.fromCharCode(...packed)).replaceAll('+','-').replaceAll('/','_').replace(/=+$/,'');
}
async function qrFragment(hash){
  if(!/^#jamz=[A-Za-z0-9_-]{1,2953}$/.test(hash))throw Error('Invalid ROCK-1 QR code.');
  const bytes=Uint8Array.from(atob(hash.slice(6).replaceAll('-','+').replaceAll('_','/')),c=>c.charCodeAt(0));
  const reader=new Blob([bytes]).stream().pipeThrough(new DecompressionStream('deflate')).getReader();
  let raw='';
  for(;;){
    const {done,value}=await reader.read();
    if(done)return '#jam='+raw;
    if(raw.length+value.length>16009){await reader.cancel();throw Error('Invalid backing size.')}
    raw+=new TextDecoder('utf-8',{fatal:true}).decode(value);
  }
}
function drawBackingQR(url){
  const qr=qrcode(0,'L');qr.addData(url,'Byte');qr.make();
  $('qrCode').src=qr.createDataURL(4,16);$('qrCode').hidden=false;
}
function sharePanel(copy){
  $('qrCode').hidden=true;
  $('gURL').value='';
  $('gCopy').hidden=!copy;
  $('gImport').hidden=copy;
  $('gURL').readOnly=copy;
  $('gMessage').textContent=copy?'Scan with Song Manager 1.0.5 or later. Copied links also open in 1.0.1 and later.':'Paste a ROCK-1 backing link into the text box.';
  $('sharePanel').showModal();
  if(copy)try{$('gURL').value=backingURL()}catch(e){$('gMessage').textContent=e.message;$('gCopy').hidden=true}
  const original=$('gURL').value;
  if(copy&&original)qrLink(original).then(link=>{
    if($('gURL').value===original)drawBackingQR(link);
  }).catch(()=>{$('gMessage').textContent='QR unavailable for this arrangement. Copy the full link instead.'});
  $('gURL').focus();$('gURL').select();
}
$('gCopy').onclick=async()=>{
  $('gURL').select();
  try{await navigator.clipboard.writeText($('gURL').value);$('gMessage').textContent='Link copied.'}
  catch{$('gMessage').textContent='Use Ctrl+C or ⌘C to copy the selected link.'}
};
$('gShare').onclick=$('gShare2').onclick=()=>sharePanel(true);
$('gPaste').onclick=()=>sharePanel(false);
$('gImport').onclick=async()=>{try{
  const text=$('gURL').value.trim();
  openBacking(text.includes('#jamz=')?await qrFragment(text.slice(text.indexOf('#'))):text)}catch(e){$('gMessage').textContent=e.message}};
async function openFragment(){
  const hash=location.hash;
  if(!/^#jamz?=/.test(hash))return;
  try{
    const fragment=hash.startsWith('#jamz=')?await qrFragment(hash):hash;
    if(hash===location.hash)openBacking(fragment,true);
  }catch(e){status(e.message,true)}
}
window.addEventListener('hashchange',openFragment);
openFragment();
