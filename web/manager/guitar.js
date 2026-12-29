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
function guitarBoard(c,box,targets,next){
  const g=song.guides?.[c.shift||0]||song.guide;
  const {first,last,pairs}=box===5?{first:0,last:24}:guitarPosition(g,box);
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
    const x=40+(f-first)*step;
    draw('rect',{x,y:32,width:step,height:264,fill:[3,5,7,9,0].includes(f%12)?'#202e32':'#172125',stroke:'#4c6064'});
    label(x+step/2,15,f,'#cfdddd');
  }
  [4,11,7,2,9,4].forEach((open,i)=>{
    const y=54+i*44;
    label(16,y,'eBGDAE'[i],'#c7d5d7');
    draw('line',{x1:40,y1:y,x2:w-8,y2:y,stroke:'#546369','stroke-width':1+i*.32});
    for(let f=first;f<=last;f++){
      const pc=(open+f)%12,bit=1<<pc,x=40+(f-first+.5)*step;
      if(!((g.pool|g.scale|g.blue|c.tones|targets)&bit))continue;
      const passing=(c.avoid&bit)&&!(c.tones&bit);
      const color=pc===root?'#ff9463':c.tones&bit?'#70e7db':passing?'#ffa9aa':
        (pairs?pairs[i].includes(f):g.pattern&bit)?'#f7f5e9':'#9dabb3';
      if(pc===g.root)draw('circle',{cx:x,cy:y,r:21,stroke:'#ffda65','stroke-width':2,fill:'none'});
      if(targets&bit)draw('circle',{cx:x,cy:y,r:18.5,stroke:'#7bf89b','stroke-width':3,fill:'none','data-target':names[pc]});
      if(!passing)draw('circle',{cx:x,cy:y,r:17,fill:color});
      label(x,y,passing?'×':g.names[pc],passing?color:'#111b20');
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
function openBacking(text){
  if(busy||changed||worker)throw Error('Finish loading or save pending names first.');
  const data=readBacking(text);
  if(!canLeave())return;
  const {doc}=data;
  stopPreview();
  $('sharePanel').close();$('guitar').close();
  beginDraft(doc.title,doc.values,true,doc.source);
  loadSong(data);
}
function guitarLoaded({fields,box,count,mix}){
  guitarFields.forEach((id,i)=>$(id).value=Math.min(fields[i],+$(id).max));
  practiceRange(+$('barA').value,+$('barB').value,false);
  $('leadIn').checked=count;$('gBox').selectedIndex=box;
  mix.forEach(([level,mute,solo],i)=>Object.assign(mixer[i],{level,mute,solo}));
  applyMix();$('gOpen').click();
}
function sharePanel(copy){
  $('gURL').value='';
  $('gCopy').hidden=!copy;
  $('gImport').hidden=copy;
  $('gURL').readOnly=copy;
  $('gMessage').textContent=copy?'Requires Song Manager 1.0.1 or later. For offline builds, paste into Open link.':'Paste a ROCK-1 backing link into the text box.';
  $('sharePanel').showModal();
  if(copy)try{$('gURL').value=backingURL()}catch(e){$('gMessage').textContent=e.message;$('gCopy').hidden=true}
  $('gURL').focus();$('gURL').select();
}
$('gCopy').onclick=async()=>{
  $('gURL').select();
  try{await navigator.clipboard.writeText($('gURL').value);$('gMessage').textContent='Link copied.'}
  catch{$('gMessage').textContent='Use Ctrl+C or ⌘C to copy the selected link.'}
};
$('gShare').onclick=$('gShare2').onclick=()=>sharePanel(true);
$('gPaste').onclick=()=>sharePanel(false);
$('gImport').onclick=()=>{try{openBacking($('gURL').value)}catch(e){$('gMessage').textContent=e.message}};
function openFragment(){
  if(location.hash.startsWith('#jam='))try{openBacking(location.hash)}catch(e){status(e.message,true)}
}
window.addEventListener('hashchange',openFragment);
openFragment();
