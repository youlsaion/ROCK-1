// SPDX-License-Identifier: GPL-3.0-only
const $=id=>document.getElementById(id);
const mod=new WebAssembly.Module(wasmBytes);
let connected=null;
let objects,rows,row,song,original,changed=false,online=false,busy=false,worker,info={};
function status(msg,error=false){$('status').textContent=msg;$('status').classList.toggle('error',error)}
function node(type,text,cls){const el=document.createElement(type);if(text!=null)el.textContent=text;if(cls)el.className=cls;return el}
function controls(){
  for(const id of ['open','read','backup','rename','generate','search','filter','genre'])$(id).disabled=busy;
  $('results').inert=busy;
  $('setEdit').disabled=busy||!!draft;
  $('rehearse').hidden=!song||busy;
  $('toEmu').disabled=busy||!row;
  $('editSong').hidden=!!draft;
  $('editSong').disabled=busy;
  draftControls();
  $('loopVerse').hidden=!draft||!song;
  $('loopVerse').disabled=busy||!!(draft&&song&&!song.sections.some(s=>s.part===parts[draft.part]));
  $('generate').disabled=busy;
  for(const id of ['mid','wav','txt','pdf'])$(id).disabled=!song||busy;
  $('preview').disabled=busy||!song;
  $('sync').disabled=busy||!online||!changed||!connected;
  $('read').textContent=connected?'Disconnect':'Connect FM-1';
  $('backup').textContent=changed?'Save edited backup':'Save backup';
}
function download(name,data){
  const link=node('a');link.href=URL.createObjectURL(data);link.download=name;document.body.append(link);link.click();link.remove();
  setTimeout(()=>URL.revokeObjectURL(link.href),60000);
}
let librarySource;
let quickContext,quickRows=[];
const modeNames=['Ionian','Dorian','Phrygian','Lydian','Mixolydian','Aeolian','Major pentatonic','Minor pentatonic'];
const keyNames='C C#/Db D D#/Eb E F F#/Gb G G#/Ab A A#/Bb B'.split(' ');
keyNames.forEach((k,i)=>$('rootFilter').add(new Option(k,i)));
modeNames.slice(0,6).forEach(k=>$('flavor').add(new Option(k)));
const extraFields=['rootFilter','quality','minBpm','maxBpm','flavor','challenge','degrees'];
function resetExtra(){for(const id of extraFields)$(id).value=''}
function indexSongs(items,data){
  const e=engine(mod,data);
  for(const r of items){
    if(!e.edit_source(r.id)||!e.edit_decode(0))continue;
    const v=new Uint8Array(e.memory.buffer,e.draft_data(),e.draft_size());
    r.keyPc=v[1];r.mode=v[2];r.tempo=v[3];
    r.steps=Array.from(v.slice(18,26)).filter(Boolean).join('');
    const n=new Set(r.steps).size;
    // Many modal pieces use a pentatonic Verse even when their mode has seven notes.
    const allowed=[1,2,5].includes(r.mode)?'13457':'12356';
    r.pentatonic=r.mode>=6||!!r.steps&&[...r.steps].every(step=>allowed.includes(step));
    r.level=r.tempo<=110&&n<=4?'Easy':r.tempo<=145&&n<=5?'Moderate':'Fast / complex';
  }
}
function recentKey(r){return r.m?'M'+r.id+'-'+r.src:String(r.id)}
let historyKeys=[];
try{const a=JSON.parse(localStorage.getItem('rockRecentlyPlayed'));if(Array.isArray(a))historyKeys=a.slice(0,10)}catch{}
function rememberSong(r){
  if(!r||draft)return;
  const key=recentKey(r);
  historyKeys=[key,...historyKeys.filter(k=>k!==key)].slice(0,10);
  try{localStorage.setItem('rockRecentlyPlayed',JSON.stringify(historyKeys))}catch{}
}
function extraMatch(){
  const [key,quality,lo,hi,scale,level,steps]=extraFields.map(id=>$(id).value);
  const roman=['','I','II','III','IV','V','VI','VII'];
  const path=steps.trim().toUpperCase().replace(/[IV]+/g,s=>String(Math.max(0,roman.indexOf(s)))).replace(/[\s,–→-]/g,'');
  return r=>(!key||+key===r.keyPc)&&(!quality||quality===([1,2,5,7].includes(r.mode)?'Minor':'Major'))&&
    (!lo||r.tempo>=+lo)&&(!hi||r.tempo<=+hi)&&(!level||level===r.level)&&(!path||r.steps?.includes(path))&&
    (!scale||(scale==='Blues'?/blues/i.test(r.genre):scale==='Pentatonic'?r.pentatonic:scale===modeNames[r.mode]));
}
function quickPlay(r){
  if(!r||busy||draft)return;
  select(r);loadSong({quick:true});
}
$('moreFilters').onclick=()=>{
  $('refine').hidden=!$('refine').hidden;
  $('moreFilters').setAttribute('aria-expanded',String(!$('refine').hidden));
};
$('clearExtra').onclick=()=>{resetExtra();list()};
for(const id of extraFields)$(id).oninput=list;
$('randomPlay').onclick=()=>quickPlay(quickRows[Math.floor(Math.random()*quickRows.length)]);
function showSource(source,suffix=''){
  resetExtra();librarySource=source;
  $('origin').textContent=source+suffix;
  const savedLabel={'FM-1 USB':'Saved on FM-1','Backup file':'Saved in backup','Local copy':'Saved in copy','Emulator':'Saved in emulator'};
  $('filter').querySelector('[value="saved"]').textContent=savedLabel[source]||'Saved';
  $('search').value='';$('genre').value='';
  $('filter').value=source==='Factory library'||source==='Local copy'?'all':'saved';
}
function library(data,label,live=false,metadata={}){
  const items=catalogue(mod,data);indexSongs(items,data);
  const ignored=[...data].filter(([id,b])=>bkUnrelated(id,b,data)).map(([id])=>bkName(id));
  const suffix=ignored.length?' · Using defaults for '+ignored.join(', '):'';
  objects=data;rows=items;original=data.get(36)?.slice();online=live;changed=false;info=metadata;
  showSource(label,suffix);
  if($('genre').length===1)for(const genre of new Set(rows.map(r=>r.genre)))$('genre').add(new Option(genre,genre));
  if(draft){draftControls();return}
  select($('filter').value==='all'?rows[0]:rows.find(r=>r.jam)||rows.find(r=>r.saved));
  $('results').querySelector('[aria-pressed=true]')?.scrollIntoView({block:'nearest'});
}
function list(){
  const q=$('search').value.trim().toLowerCase(),g=$('genre').value,f=$('filter').value;
  const matches=extraMatch();
  const hits=rows.filter(r=>matches(r)&&(!g||r.genre===g)&&[r.title,r.base,r.genre,r.number].join(' ').toLowerCase().includes(q)&&
    ({all:true,recent:historyKeys.includes(recentKey(r)),saved:r.saved||r.jam,my:r.m,jam:r.jam,fav:r.fav,set:r.sets.length})[f]);
  if(f==='recent')hits.sort((a,b)=>historyKeys.indexOf(recentKey(a))-historyKeys.indexOf(recentKey(b)));
  quickRows=hits;$('randomPlay').disabled=!hits.length;
  $('moreFilters').textContent=extraFields.some(id=>$(id).value)?'Filters •':'Filters';
  const shown=f==='set'?hits.flatMap(r=>r.sets.map(s=>({r,s}))).sort((a,b)=>a.s-b.s):hits.map(r=>({r}));
  $('results').replaceChildren();$('count').textContent=shown.length+' / '+rows.length;
  $('legend').hidden=!shown.some(item=>item.r.jam);
  $('selection').hidden=!shown.length;
  $('welcome').hidden=!!shown.length;
  if(!shown.length){
    stopPreview();if(worker)clearRender();
    const empty=f==='saved'&&!q&&!g;
    $('welcomeTitle').textContent=empty?$('filter').selectedOptions[0].textContent:'No matching songs';
    $('welcomeHint').textContent=!empty?'Try a different search or collection.':
      librarySource==='FM-1 USB'?'No saved arrangements or JAM recordings on this FM-1 yet. Browse all songs to start.':
      librarySource==='Factory library'?'Connect your FM-1 or open a backup to see saved arrangements and JAM recordings.':
      'This library has no saved arrangements or JAM recordings. Browse all songs to start.';
    $('results').append(node('div',empty?'No saved songs in this library.':'No matching songs.','tools'));
    return;
  }
  if(shown.length&&!shown.some(item=>item.r===row)){
    select(shown[0].r);
    return;
  }

  for(const {r,s} of shown){
    const b=node('button',null,'song');b.setAttribute('aria-pressed',String(r===row));
    const label=node('div');label.append(node('strong',(r.fav?'★ ':'')+r.title),node('small',r.genre+(s?' '+r.number:'')+(r.tempo?' · '+keyNames[r.keyPc].split('/')[0]+' · '+r.tempo+' BPM':'')+(r.saved?'  ·  Saved':'')));
    b.append(node('span',s?'S'+pad2(s):r.number,'code'),label);
    if(r.jam){
      const badge=node('span','♪ '+r.jam.notes.length,'jam');
      badge.title=r.jam.notes.length+' recorded JAM notes';
      b.append(badge);
    }
    b.onclick=()=>select(r);
    const line=node('div',null,'quickRow'),play=node('button','▶','quickPlay');
    play.setAttribute('aria-label','Play '+r.title);play.onclick=()=>quickPlay(r);
    line.append(b,play);$('results').append(line);
  }
}
function heading(){
  $('tag').textContent=[row.genre,row.number,row.m?'My Songs':row.saved?'Saved arrangement':'Factory',row.sets.map(s=>'S'+pad2(s)).join(' ')].filter(Boolean).join('   /   ');
  $('title').textContent=row.title;
  if(draft)$('tag').textContent='SONG STUDIO  /  '+(draft.target?'M'+pad2(draft.target)+'  /  ':'')+row.genre+'  /  '+row.base+(draftDirty()?'  ·  EDITED':'');
  $('summary').textContent=[!draft&&row.title!==row.base?'Original · '+row.base:'',row.jam?'JAM · '+row.jam.notes.length+' notes · '+['VOX','Keys','Bass'].filter((_,i)=>row.jam.mask&(1<<i)).join(' + '):'Automatic band',song?metrics():''].filter(Boolean).join('    /    ');
}
function metrics(){return song.key+'   ·   '+song.bpm+' BPM   ·   '+song.meter+'   ·   '+song.end/song.span+' bars'}
function select(r){
  stopPreview();
  clearRender();row=r;
  $('editor').hidden=true;$('sheet').hidden=true;
  if(!r){list();controls();return}
  $('empty').hidden=false;$('empty').textContent='Click Load Song to listen, view chords and export MIDI.';
  $('generate').textContent='Load Song';heading();list();controls();
}
$('browse').onclick=()=>{resetExtra();
  $('search').value='';$('genre').value='';$('filter').value='all';list();
};
for(const id of ['search','filter','genre'])$(id).oninput=list;
$('rename').onclick=()=>{$('editor').hidden=false;$('newTitle').value=row.title.slice(0,12);$('newTitle').select()};
$('cancel').onclick=()=>{$('editor').hidden=true};
$('resetTitle').onclick=()=>{$('newTitle').value='';$('newTitle').focus()};
$('editor').onsubmit=ev=>{
  ev.preventDefault();
  try{
    const t=$('newTitle').value.trim();
    renameSong(objects,row,t===row.base?'':t);
    const bank=objects.get(36);
    changed=original?!sameBytes(bank,original):bank.subarray(4).some(Boolean);
    if(!original&&!changed)objects.delete(36);
    $('editor').hidden=true;heading();list();controls();
    if(song)$('sheet').querySelector('h2').textContent=row.title;
    status(changed?'Title staged on this PC. '+(online?'Click Sync FM-1 to send names only.':'Save a backup to keep the change.'):'No pending title changes.');
  }catch(err){status(err.message,true)}
};
// Keep the guide directly below the controls when buttons wrap or fonts load.
const stickySizes=new ResizeObserver(entries=>{
  for(const {target} of entries){
    const key=target.classList.contains('guide')?'guide':'controls';
    $('sheet').style.setProperty('--'+key+'-height',target.offsetHeight+'px');
  }
});
function chart(){
  stickySizes.disconnect();
  const el=$('sheet');el.replaceChildren();el.hidden=false;$('empty').hidden=true;
  const head=node('div',null,'top');head.append(node('h2',row.title),node('span',row.genre+'  /  '+row.number+'   ·   '+metrics()));el.append(head);
  el.append(soloGuide(song));initPractice();
  stickySizes.observe(document.querySelector('.exports'));
  stickySizes.observe(el.querySelector('.guide'));
  for(const s of song.sections){
    const block=node('section',null,'group'),grid=node('div',null,'bars');
    block.append(node('h3',sectionLabel(s)+'   /   '+s.bars.length+(s.bars.length===1?' bar':' bars')),grid);
    const label=block.firstChild;
    const jump=node('button',label.textContent);
    jump.title='Loop this section';jump.setAttribute('aria-label','Loop '+label.textContent+' from bar '+s.bar);
    jump.onclick=()=>practiceRange(s.bar,s.bar+s.bars.length-1,true);
    label.replaceChildren(jump);
    s.bars.forEach((bar,i)=>{
      const box=node('div',null,'bar');box.append(node('small',s.bar+i));
      box.dataset.part=sectionLabel(s);
      const number=s.bar+i;
      box.tabIndex=0;
      box.setAttribute('role','button');
      box.title='Play from bar '+number;
      box.setAttribute('aria-label',box.title+' · '+s.part+' · '+bar.map(c=>c.chord).join(', '));
      box.onclick=event=>{
        if(selectPracticeBar(number,event.shiftKey))return;
        stopPreview();
        startPreview(song,(number-1)*song.span);
      };
      box.onkeydown=event=>{
        if(event.key==='Enter'||event.key===' '){
          event.preventDefault();
          if(!event.repeat)box.click();
        }
      };
      for(const c of bar){
        const b=node('b',c.chord);
        b.dataset.offset=c.offset;
        if(c.offset)b.append(node('i','@'+beat(c.offset)));
        box.append(b);
      }
      grid.append(box);
    });
    el.append(block);
  }
}
function beat(t){return 1+t/(song.meter.endsWith('/8')?48:96)}
function chartText(){
  let lines=[row.title,row.genre+'  /  '+row.number+'    '+metrics(),''];
  for(const s of song.sections){
    lines.push('['+sectionLabel(s)+']');
    for(let i=0;i<s.bars.length;i+=4)lines.push(String(s.bar+i).padStart(3)+'  | '+s.bars.slice(i,i+4).map(b=>b.map(c=>c.chord+(c.offset?'@'+beat(c.offset):'')).join(' ').padEnd(12)).join(' | ')+' |');
    lines.push('');
  }
  return lines.join('\r\n');
}
// Only the latest render may publish its chart, audio and export data.
let reloadTimer;
let wavJob;
function cancelWav(){
  wavJob?.terminate();
  wavJob=null;
  $('wav').textContent='Download WAV ↓';
}
$('wav').onclick=()=>{
  if(wavJob){cancelWav();status('WAV export cancelled.');return}
  if(!song||busy)return;
  stopPreview();
  const name=stem()+'.wav';
  const url=URL.createObjectURL(new Blob([$('workerSource').textContent],{type:'text/javascript'}));
  try{
    const job=wavJob=new Worker(url);
    $('wav').textContent='Cancel WAV · 0%';
    job.onerror=e=>{if(job===wavJob){cancelWav();status(e.message||'WAV export failed.',true)}};
    job.onmessage=({data})=>{
      if(job!==wavJob)return;
      if(data.error){cancelWav();status(data.error,true);return}
      if(data.file){
        cancelWav();
        download(name,data.file);
        status('WAV ready · ROCK-1 stereo · 44.1 kHz / 16-bit');
      }else $('wav').textContent='Cancel WAV · '+data.percent+'%';
    };
    job.postMessage({wav:true,mod,objects:draft?.preview||objects,id:row.id,ticks:song.length,mix:monitorMix()});
  }catch(e){cancelWav();status(e.message,true)}
  finally{URL.revokeObjectURL(url)}
};
function clearRender(){
  quickContext?.close();quickContext=null;
  cancelWav();
  clearTimeout(reloadTimer);reloadTimer=null;
  worker?.terminate();worker=null;song=null;
  stickySizes.disconnect();
  $('sheet').hidden=true;$('sheet').replaceChildren();
}
function queueReload(){
  $('empty').textContent='Updating the arrangement…';
  $('generate').textContent='Reload Song';
  status('Updating the chart and MIDI…');
  reloadTimer=setTimeout(()=>{reloadTimer=null;loadSong()},450);
}
function loadSong(shared=null){
  if(!row)return;
  stopPreview();clearRender();
  if(shared?.quick){quickContext=new AudioContext();quickContext.resume()}
  $('empty').hidden=false;
  heading();controls();
  const url=URL.createObjectURL(new Blob([$('workerSource').textContent],{type:'text/javascript'}));
  const job=worker=new Worker(url);URL.revokeObjectURL(url);
  $('generate').textContent='Cancel';$('empty').textContent='Loading song…';
  function done(error){
    job.terminate();worker=null;$('generate').textContent='Load Song';
    if(error){quickContext?.close();quickContext=null;$('empty').textContent=error;status(error,true);controls()}
  }
  job.onerror=e=>{if(worker===job)done(e.message||'Could not load song.')};
  job.onmessage=({data})=>{
    if(worker!==job)return;
    if(data.error){done(data.error);return}
    if(!data.song){$('empty').textContent='Loading song… '+data.bars+' bars';return}
    song=data.song;done();$('generate').textContent='Reload Song';
    heading();chart();controls();
    if(shared?.quick){const ctx=quickContext;quickContext=null;startPreview(song,0,0,null,ctx)}
    if(shared?.doc && typeof guitarLoaded==="function")guitarLoaded(shared);
    if(draft&&!busy)status('Chart and MIDI ready. Play the song or loop the selected section.');
  };
  job.postMessage({mod,objects:draft?.preview||objects,row});
}
$('generate').onclick=()=>{
  if(worker){
    if(!draft)return select(row);
    invalidateDraft();controls();status('Loading cancelled. Click Load Song to try again.');return;
  }
  loadSong();
};
const stem=()=>row.genre+'-'+row.number+'-'+row.title.replace(/[^A-Za-z0-9_-]+/g,'-');
$('mid').onclick=()=>{
  try{download(stem()+'.mid',midiFile(row.title,mixedSong(song)))}
  catch(e){status(e.message,true)}
};
$('preview').onclick=()=>previewSession?stopPreview():startPreview(song);
$('pause').onclick=togglePause;
$('follow').onchange=()=>revealBar(previewSession?.activeBar);
$('sound').onchange=()=>{
  if(previewSession){stopPreview();startPreview(song)}
};
window.addEventListener('pagehide',stopPreview);
// Chromium can retain the sticky chart's scroll offset when paginating.
// Reset for both the toolbar and Ctrl+P, then restore the rehearsal position.
let printPosition,printGuide;
window.addEventListener('beforeprint',()=>{
  if ($('sheet').hidden || printPosition) return;
  printPosition=[window.scrollX,window.scrollY];
  // A live modulation must not change the printed song's opening key.
  if(song?.guides){
    printGuide=$('sheet').querySelector('.solo');
    printGuide?.replaceWith(soloGuide(song));
  }
  window.scrollTo(0,0);
});
window.addEventListener('afterprint',()=>{
  if(printGuide){
    $('sheet').querySelector('.solo')?.replaceWith(printGuide);
    printGuide=null;
  }
  if (printPosition) window.scrollTo(...printPosition);
  printPosition=null;
});
$('pdf').onclick=()=>window.print();
$('txt').onclick=()=>download(stem()+'-chords.txt',new Blob([chartText()],{type:'text/plain;charset=utf-8'}));
function backup(){
  const records=BK_OBJECTS.filter(o=>objects.has(o.id)).map(({id})=>({id,data:objects.get(id)}));
  download('ROCK-1-Songs-'+new Date().toISOString().replace(/[:.]/g,'-')+'.p1bak',new Blob([bkEncode(records,{...info,created:new Date().toISOString()})]));
}
$('backup').onclick=backup;
const replaceOK=()=>!changed||confirm('Replace this library? Save an edited backup first if you want to keep your local changes.');
$('open').onclick=()=>{if(replaceOK())$('file').click()};
$('file').onchange=async()=>{
  const f=$('file').files[0];$('file').value='';if(!f)return;
  try{
    if(f.size>2e6)throw Error('Backup too large.');
    const data=bkDecode(new Uint8Array(await f.arrayBuffer())),map=new Map(data.objs.map(o=>[o.id,o.data]));
    if(map.size!==data.objs.length)throw Error('Duplicate backup records.');
    catalogue(mod,map);await disconnect();library(map,'Backup file',false,data.info);status('Opened '+f.name+' locally.');
  }catch(e){status(e.message,true)}
};
async function disconnect(){
  const device=connected;
  if(draft)draft.target=0;
  canVariants=canOrder=canLengths=canSections=canEdit=canCreate=false;connected=null;online=false;controls();
  // A disconnected device's data can still contain unsynced edits.
  if(librarySource==='FM-1 USB'){
    showSource('Local copy');
    if(!draft)list();
  }
  if(device)await device.close();
}
async function usb(write){
  if(!write&&connected){
    await disconnect();status('Disconnected. Save a backup to keep local edits.');return;
  }
  if(write?(!connected||!online||!changed):!replaceOK())return;
  busy=true;$('editor').hidden=true;controls();
  try{
    if(write){
      await writeNames(connected,objects,original,status);
      original=objects.get(36).slice();changed=false;status('✓ Synced');
    }else{
      status('Opening MIDI…');
      const device=await openDevice();
      connected=device;
      device.onDisconnect(()=>{
        if(connected!==device)return;
        disconnect();status('FM-1 disconnected. Save local edits before reconnecting.',true);
      });
      const data=await readLibrary(device,status),supported=await canWrite(device);
      canCreate=supported&&await supportsSongs(device);
      canEdit=canCreate&&await supportsEdits(device);
      canSections=canEdit&&await supportsSections(device);
      canLengths=canSections&&await supportsLengths(device);
      canOrder=canLengths&&await supportsOrder(device);
      canVariants=canOrder&&await supportsVariants(device);
      if(connected!==device)throw Error('FM-1 disconnected.');
      library(data,'FM-1 USB',supported,{id:'FM-1_821'});
      status(canEdit?'Connected. Edit a song or create a new one.':canCreate?'Connected. Send a copy to an empty My Songs slot.':supported?'Connected. Sync FM-1 sends edited names only.':'Read only. Live sync requires v0.9.7 or later. Export and local backups are available.');
    }
  }catch(e){if(!write)await disconnect();status(e.message,true)}
  finally{busy=false;controls()}
}
$('read').onclick=()=>usb(false);$('sync').onclick=()=>usb(true);
window.addEventListener('beforeunload',e=>{if(changed||busy||draftDirty()){e.preventDefault();e.returnValue=''}});
