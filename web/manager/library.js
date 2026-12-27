// SPDX-License-Identifier: GPL-3.0-only
const utf8=new TextEncoder(), decodeUtf=new TextDecoder();
const meters=['4/4','3/4','6/8','12/8','5/4','7/8'];
const parts=['Intro','Verse','Pre-chorus','Chorus','Bridge','Fill','Outro','Solo','End'];
const pad2=n=>String(n).padStart(2,'0');
const textAt=(e,p)=>{const a=new Uint8Array(e.memory.buffer,p,64);return decodeUtf.decode(a.subarray(0,a.indexOf(0)))};
function engine(mod,objects){
  const e=new WebAssembly.Instance(mod).exports;
  for(const [id,data] of objects){
    if(!Number.isInteger(id)||id===1||id<0||id>=e.web_nobj()||!data.length||data.length>e.web_store_max())throw Error('Unsupported backup object '+id);
    if(bkUnrelated(id,data,objects))continue;
    new Uint8Array(e.memory.buffer,e.web_store(id),data.length).set(data);
    e.web_store_set_len(id,data.length);
    if(!e.valid_object(id))throw Error('Invalid or incompatible data in '+bkName(id));
  }
  e.web_seed(37);e.web_boot();
  return e;
}
function jamInfo(objects,src,m){
  for(const id of [30,33]){
    const h=objects.get(id);
    if(!h||h[10]!==src||h[11]!==m)continue;
    const count=h[8]+256*h[9];
    if(!count)continue;
    const tail=objects.get(id+1+h[14]);
    if(count>700&&(!tail||!h.slice(0,16).every((v,i)=>v===tail[i])))throw Error('Missing JAM data for song '+src);
    const notes=[];
    for(let i=0;i<count;i++){
      const b=i<700?h:tail,k=16+5*(i%700);
      notes.push({start:b[k]+256*b[k+1],length:b[k+2]+256*(b[k+3]&63),vc:b[k+3]>>6,key:b[k+4]&127,vel:b[k+4]&128?127:100});
    }
    return {notes,mask:h[15],meter:h[13]};
  }
}
function catalogue(mod,objects){
  const e=engine(mod,objects),rows=[];
  for(let id=0;id<238;id++){
    const src=e.source_id(id);
    if(src<0)continue;
    const g=Math.floor(src/10),p=src%10,m=id>=220?id-219:0;
    const bank=objects.get(!g?0:g<=18?g+4:g+6);
    const base=textAt(e,e.factory_title(src)), name=objects.get(36)?.subarray(4+13*id,16+13*id);
    const title=name?.[0]?decodeUtf.decode(name).split('\0')[0]:base;
    const sets=[];
    for(let i=0;i<16;i++)if(e.set_entry(i)===id)sets.push(i+1);
    rows.push({id,src,m,title,base,genre:textAt(e,e.web_genre_name(g)),number:m?'M'+pad2(m):pad2(p+1),sets,
      fav:!m&&!!e.starred(src),saved:!!m||!!(bank&&(g||!bkUnrelated(0,bank,objects))&&(bank[8]+256*bank[9])&(1<<p)),jam:jamInfo(objects,src,m)});
  }
  return rows;
}
function renameSong(objects,row,title){
  if(!/^[ -~]{0,12}$/.test(title))throw Error('Use up to 12 printable English characters.');
  const names=objects.get(36)?.slice()||new Uint8Array(3100);
  names.set([78,65,77,49]);
  const offset=4+row.id*13;
  names.fill(0,offset,offset+13);names.set(utf8.encode(title),offset);
  objects.set(36,names);
  row.title=title||row.base;
}

const sharpNames='C C# D D# E F F# G G# A A# B'.split(' ');
const flatNames='C Db D Eb E F Gb G Ab A Bb B'.split(' ');
const naturalPC={C:0,D:2,E:4,F:5,G:7,A:9,B:11};
function pitchIndex(note){
  return (naturalPC[note[0]]+(note[1]==='#'?1:note[1]==='b'?-1:0)+12)%12;
}
function spellGuide(guide,preferred){
  const {root,pool,mode}=guide;
  const pcs=Array.from({length:12},(_,i)=>(root+i)%12).filter(pc=>pool>>pc&1);
  const degrees=mode==='Minor pentatonic'?[0,2,3,4,6]:mode==='Major pentatonic'?[0,1,2,4,5]:
    pcs.length===7?[0,1,2,3,4,5,6]:null;
  // Pick the simplest spelling with successive scale letters. Keep the
  // device tonic on ties and use its accidental preference for custom pools.
  let names=(preferred.includes('b')||preferred==='F'?flatNames:sharpNames).slice();
  let best=Infinity;
  if(degrees)for(let start=0;start<7;start++){
    const spelled=pcs.map((pc,i)=>{
      const letter='CDEFGAB'[(start+degrees[i])%7];
      const delta=(pc-naturalPC[letter]+12)%12;
      return delta===0?letter:delta===1?letter+'#':delta===11?letter+'b':null;
    });
    if(spelled.includes(null))continue;
    const cost=spelled.filter(n=>n.length>1).length+(spelled[0]===preferred?0:0.5);
    if(cost>=best)continue;
    best=cost;
    names=(spelled.some(n=>n.includes('b'))?flatNames:sharpNames).slice();
    pcs.forEach((pc,i)=>names[pc]=spelled[i]);
  }
  if(guide.blue&&!(guide.blue&pool))names[(root+6)%12]=flatNames[(root+6)%12];
  return names;
}
function spellChord(chord,names){
  return chord.replace(/(^|\/)([A-G][#b]?)/g,(_,prefix,note)=>prefix+names[pitchIndex(note)]);
}

// Rebuild one FULL pass. Keep the MIDI and score tied to this exact take.
function sectionLabel(s){return s.part+(s.shift?' ('+(s.shift>0?'+':'')+s.shift+')':'')}
function renderSong(mod,objects,row,progress){
  const e=engine(mod,objects), bpm=e.setup_song(row.id);
  if(bpm<=0)throw Error('Cannot open song or linked JAM.');
  const passes=Math.max(360,2*e.form_bars()+8);
  for(let i=0;i<passes;i++){
    const done=e.render_pass();
    if(done<0||(!done&&i===passes-1))throw Error('Incomplete performance. Check the song data.');
    if(done)break;
    progress(Math.floor(e.time_now()/384));
  }
  const meter=meters[e.meter_id()], [num,den]=meter.split('/').map(Number), span=384*num/den;
  const size=Math.round((e.time_now()+1)/span), end=span*size;
  if(!size||Math.abs(end-e.time_now())>8)throw Error('Unexpected performance length.');
  const guides={};
  function guideAt(shift){
    if(guides[shift])return guides[shift];
    e.preview_shift(shift);
    const g={root:e.guide_root(),pool:e.song_pool(),scale:e.guide_pool(),first:e.guide_fret(),mode:textAt(e,e.guide_mode()),
      windowStart:e.guide_window(),pattern:e.guide_pattern(),minor:!!e.guide_minor(),blue:e.guide_blue()};
    g.names=spellGuide(g,shift?sharpNames[g.root]:textAt(e,e.root_name()));
    return guides[shift]=g;
  }
  const guide=guideAt(0);
  const changes=[];
  for(let i=0;i<e.change_count();i++){
    const p=e.change_data()+e.change_stride()*i,[tick,part]=new Uint32Array(e.memory.buffer,p,2);
    const [tones,avoid]=new Uint16Array(e.memory.buffer,p+32,2);
    const at=Math.round(tick/24)*24;
    if(at>=end)continue;
    if(changes.at(-1)?.at===at)changes.pop();
    const shift=new DataView(e.memory.buffer).getInt32(p+36,true);
    changes.push({at,...(shift?{shift}:{}),part:parts[part],name:spellChord(textAt(e,p+8),guideAt(shift).names),tones,avoid});
  }
  e.preview_shift(0);
  const sections=[];
  let last;
  for(let bar=0;bar<size;bar++){
    const start=bar*span;
    const group=changes.filter(c=>c.at>=start&&c.at<start+span);
    if(!group.length||group[0].at>start)group.unshift(last);
    if(!group[0])throw Error('Missing downbeat.');
    last=group.at(-1);
    const part=group[0].part;
    // With Solo, Bridge and Fill off, two Chorus passes are adjacent.
    const prior=sections.at(-1);
    if(prior?.part!==part||prior.bars.length>=e.section_length(parts.indexOf(part)))sections.push({part,...(group[0].shift?{shift:group[0].shift}:{}),bar:bar+1,bars:[]});
    sections.at(-1).bars.push(group.map(c=>({chord:c.name,offset:Math.max(0,c.at-start)})));
  }
  const data=new Uint32Array(e.memory.buffer,e.event_data(),e.event_count()*2);
  const notes=[], live=new Map(),drums=new Map();
  function off(code,t){
    const n=live.get(code);
    if(n){n.end=Math.min(end,Math.max(n.start+1,t));live.delete(code)}
  }
  for(let i=0;i<data.length;i+=2){
    const t=Math.min(end-1,data[i]),v=data[i+1],cmd=v&240,ch=v&15,key=v>>8&127,vel=v>>16&127,code=128*ch+key;
    if(![0,1,2,9].includes(ch)||(row.jam?.mask & [2,1,4][ch]))continue;
    if(cmd===176){for(const k of live.keys())if((k>>7)===ch)off(k,t);continue}
    if(ch!==9)off(code,t);
    if(cmd!==144||!vel)continue;
    const n={ch,key,vel,start:t,end:ch===9?Math.min(t+10,end):end};
    // Finish a short drum gate before the next strike of the same key.
    // MIDI sends note-offs first at a shared tick, including fast flams.
    if(ch===9){
      const prior=drums.get(key);
      if(prior?.start===t){prior.vel=Math.max(prior.vel,vel);continue}
      if(prior?.end>t)prior.end=t;
      drums.set(key,n);
    }
    notes.push(n);
    if(ch!==9)live.set(code,n);
  }
  // A strummed key can arrive just before the previous chord releases.
  // Keep generated keys audible (1/32 note), respecting the next attack.
  // Recorded JAM timing below must remain sample-independent and unedited.
  const nextKey=new Map();
  for(let i=notes.length-1;i>=0;i--){
    const n=notes[i];
    if(n.ch!==0)continue;
    const limit=nextKey.get(n.key)??end;
    if(n.end-n.start<3 && limit>n.start)n.end=Math.min(limit,n.start+12);
    nextKey.set(n.key,n.start);
  }
  const shift=e.shift_jam(),bass=e.bass_octave();
  let length=end;
  for(const n of row.jam?.notes||[]){
    let key=Math.min(127,Math.max(0,n.key+shift));
    if(n.vc===2){key+=12*bass-24;while(key<24)key+=12;while(key>83)key-=12}
    notes.push({ch:[4,5,6][n.vc],key,vel:n.vel,start:n.start,end:n.start+n.length});
    length=Math.max(length,n.start+n.length);
  }
  return {guide,...(Object.keys(guides).length>1?{guides}:{}),sections,changes,notes,span,bpm,meter,end,length,key:guide.names[guide.root]+' '+guide.mode};
}
function midiFile(title,song){
  const tracks=[], be=(v,n)=>Array.from({length:n},(_,i)=>(v>>>((n-i-1)*8))&255);
  function vl(v){const b=[v&127];while(v>>=7)b.unshift((v&127)|128);return b}
  function meta(type,s){const b=utf8.encode(s);return [255,type,...vl(b.length),...b]}
  function track(label,events){
    const bytes=[0,...meta(3,label)];let at=0;
    events.sort((a,b)=>a.t-b.t||a.order-b.order);
    for(const ev of events){bytes.push(...vl(ev.t-at),...ev.msg);at=ev.t}
    bytes.push(...vl(song.length-at),255,47,0);
    tracks.push(new Uint8Array([77,84,114,107,...be(bytes.length,4),...bytes]));
  }
  const [num,den]=song.meter.split('/').map(Number);
  const info=[{t:0,msg:[255,81,3,...be(Math.round(60000000/song.bpm),3)]},
    {t:0,msg:[255,88,4,num,Math.log2(den),[6,12].includes(num)&&den===8?36:24,8]}];
  for(const s of song.sections)info.push({t:(s.bar-1)*song.span,msg:meta(6,sectionLabel(s))});
  for(const c of song.changes)info.push({t:c.at,msg:meta(1,c.name)});
  track(title,info);
  for(const [ch,label,program] of [[9,'Drums',null],[2,'Bass',33],[0,'Keys',0],[1,'VOX',53],[4,'JAM VOX',53],[5,'JAM Keys',0],[6,'JAM Bass',33]]){
    const ns=song.notes.filter(n=>n.ch===ch);
    if(!ns.length)continue;
    const events=program===null?[]:[{t:0,order:0,msg:[192+ch,program]}];
    for(const n of ns){
      events.push({t:n.start,order:2,msg:[144+ch,n.key,n.vel]},{t:n.end,order:1,msg:[128+ch,n.key,0]});
    }
    track(label,events);
  }
  if(tracks.length===1)throw Error('No notes to export.');
  return new Blob([new Uint8Array([77,84,104,100,0,0,0,6,0,1,...be(tracks.length,2),0,96]),...tracks],{type:'audio/midi'});
}
