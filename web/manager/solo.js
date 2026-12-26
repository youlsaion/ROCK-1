// SPDX-License-Identifier: GPL-3.0-only
// Pitch classes, caution marks and the position come from the firmware.
// Each next box starts on the preceding box's second note on every string.
// Keep the whole shape together when moving down an octave.
function guitarPosition(guide,index){
  const strings=[4,11,7,2,9,4].map(open=>{
    const frets=[];
    for(let f=guide.first;frets.length<index+2;f++){
      if(guide.pattern>>(open+f)%12&1)frets.push(f);
    }
    return frets.slice(index);
  });
  const shift=Math.max(...strings.flat())>17?12:0;
  const pairs=strings.map(pair=>pair.map(f=>f-shift));
  let first=Math.min(...pairs.flat());
  const end=Math.max(...pairs.flat());
  const score=fret=>[4,11,7,2,9,4].reduce((n,open)=>n+((guide.scale>>((open+fret)%12))&1),0);
  if(index===0)first=guide.windowStart;
  else if(end-first<4&&first>1&&(end===17||score(first-1)>score(end+1)))first--;
  return {pairs,first,last:first+4};
}
let selectedPattern=0;
function soloGuide(songData,shift=0){
  const active=songData.guides?.[shift]||songData.guide;
  const take={...songData,guide:active,key:active.names[active.root]+' '+active.mode};
  const {root,scale,pool,pattern,minor,blue,names}=take.guide;
  const notes=mask=>Array.from({length:12},(_,i)=>(root+i)%12)
    .filter(pc=>mask>>pc&1).map(pc=>names[pc]).join(' · ');
  const panel=node('div',null,'solo'),head=node('div',null,'guide'),info=node('div');
  const current=node('p',null,'live');
  const base=names[root]+(minor?' Minor':' Major')+' pentatonic';
  const chooser=node('select'),printed=node('span',null,'print-pattern');
  chooser.id='pattern';
  chooser.setAttribute('aria-label','Guitar pattern');
  for(const letter of 'ABCDE')chooser.add(new Option('Pattern '+letter,letter));
  chooser.selectedIndex=selectedPattern;
  const caption=node('h3','SOLO GUIDE  /  ');
  caption.append(chooser,printed);
  info.append(caption,node('h4',take.key),
    node('p',notes(pool),'scale-notes'),node('p','Base · '+base,'base'));
  if(scale&~pattern)info.append(node('p',(blue?'Blue note':'Extra notes')+' · '+notes(scale&~pattern),'extra'));
  const tuning=node('p',null,'tuning');
  info.append(tuning,
    node('p','Solid dots mark the root ('+names[root]+').','static'),current);
  const ns='http://www.w3.org/2000/svg';
  function svg(tag,attrs,text){
    const el=document.createElementNS(ns,tag);
    for(const key in attrs)el.setAttribute(key,attrs[key]);
    if(text!=null)el.textContent=text;
    return el;
  }
  function grid(live,{first,last,pairs}){
    const width=276/(last-first+1);
    const g=svg('svg',{viewBox:'0 0 320 160',class:live?'live':'static','aria-label':'Guitar fretboard, high E at top'});
    const dots=[];
    function label(x,y,t,fill='#171717'){
      return svg('text',{x,y:y+4,'font-family':'Arial','font-size':12,'font-weight':'bold','text-anchor':'middle',fill},t);
    }
    for(let j=0;j<=last-first+1;j++){
      const x=32+width*j;
      g.append(svg('path',{d:'M'+x+' 22v132',stroke:'#aaa'}));
      if(j<=last-first)g.append(label(x+width/2,10,first+j));
    }
    [4,11,7,2,9,4].forEach((open,i)=>{
      const y=33+22*i;
      g.append(label(13,y,'eBGDAE'[i]),svg('path',{d:'M32 '+y+'h276',stroke:'#aaa'}));
      for(let j=0;j<=last-first;j++){
        const pc=(open+first+j)%12,x=32+width*(j+0.5);
        const dot=svg('g',{});
        dots.push({pc,x,y,dot,core:pairs[i].includes(first+j)});g.append(dot);
      }
    });
    head.append(g);
    return change=>{
      for(const {pc,x,y,dot,core} of dots){
        dot.replaceChildren();
        const hit=change?.tones>>pc&1,avoid=change?.avoid>>pc&1;
        if(!(scale>>pc&1))continue;
        const blues=blue>>pc&1;
        const solid=hit||(!live&&pc===root);
        const color=hit?'#00677c':avoid?'#b32d25':blues?'#7534a5':core?'#171717':'#64676a';
        const note=label(x,y,avoid?'×':names[pc],solid?'white':color);
        if(!core&&!avoid){
          note.setAttribute('font-size',blues?10:9);
          note.setAttribute('y',y+3);
        }
        dot.append(svg('circle',{cx:x,cy:y,r:core?10:blues?8:7,fill:solid?color:'white',
          stroke:live&&pc===root?'#e4a100':blues?'#7534a5':color,
          'stroke-width':live&&pc===root||blues?2:core?1.5:0.7}),note);
      }
    };
  }
  head.append(info);
  let previous,paint;
  function showPosition(){
    const position=guitarPosition(take.guide,selectedPattern);
    printed.textContent=chooser.value?'PATTERN '+chooser.value:'';
    tuning.textContent='Frets '+position.first+'–'+position.last+'  ·  Standard tuning';
    head.querySelectorAll('svg').forEach(g=>g.remove());
    grid(false,position)(null);
    paint=grid(true,position);
    if(previous)paint(previous);
  }
  chooser.onchange=()=>{selectedPattern=chooser.selectedIndex;showPosition()};
  showPosition();
  const targets=node('div',null,'targets');
  const seen=new Set();
  for(const c of take.changes){
    if(c.part!=='Solo'||seen.has(c.name))continue;
    seen.add(c.name);
    const pitch=c.name.match(/^[A-G][#b]?/)?.[0];
    const labels=take.guides?.[c.shift||0]?.names||names;
    const start=pitchIndex(pitch||names[root]);
    const list=mask=>Array.from({length:12},(_,i)=>(start+i)%12)
      .filter(pc=>mask>>pc&1).map(pc=>labels[pc]).join(' ');
    const item=node('span');
    item.append(node('strong',c.name),'  /  '+list(c.tones));
    if(c.avoid)item.append(node('em','   × '+list(c.avoid)));
    targets.append(item);
  }
  panel.append(head);
  if(seen.size){
    panel.append(targets);
    const hint=node('div','Solo chords  /  Target the chord tones. Try × notes as passing tones.','hint');
    panel.append(hint);
  }
  panel.update=change=>{
    const next=change?.shift||0;
    if(next!==shift&&songData.guides?.[next]){
      const replacement=soloGuide(songData,next);
      panel.replaceWith(replacement);
      replacement.update(change);
      return;
    }
    if(change===previous)return;
    previous=change;
    panel.classList.toggle('playing',!!change);
    if(change){
      paint(change);
      current.textContent=change.name+'  ·  Teal = chord tone  ·  × = passing tone';
    }
  };
  return panel;
}
