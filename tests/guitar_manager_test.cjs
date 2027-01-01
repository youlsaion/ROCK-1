// SPDX-License-Identifier: GPL-3.0-only
// Run after building Song Manager. Set ROCK_BROWSER=msedge to use installed Edge.
const {chromium}=require("playwright"),assert=require('assert').strict;
(async()=>{
const b=await chromium.launch({...(process.env.ROCK_BROWSER?{channel:process.env.ROCK_BROWSER}:{}),headless:true});
try{
const ctx=await b.newContext({viewport:{width:1300,height:850}});
ctx.setDefaultTimeout(9000);
const errors=[]; ctx.on("page",p=>p.on("pageerror",e=>{console.log(e.message,e.stack?.slice(0,180));errors.push(e)}));
const p=await ctx.newPage(),url=require("url").pathToFileURL(require("path").resolve("build/manager/ROCK-1-Song-Manager.html")).href;
await p.goto(url);
await p.evaluate(()=>{$('filter').value='all';select(rows[90]); loadSong()});
await p.click('#gOpen');
await p.selectOption('#gBox',{index:5});
assert.deepEqual(await p.evaluate(()=>{
  const d7={name:'D7',tones:0x245},g7={name:'Gmaj7',tones:0x8c4};
  return [landingMask(0,d7),landingMask(d7.tones,g7),landingMask(1,{name:'Csus4',tones:0xa1})];
}),[0x41,0x840,1]);
await p.evaluate(()=>{
  const prior=song;
  song={...song,span:384,end:1152,meter:'4/4',changes:[
    {at:0,name:'Am7',tones:0x291,part:'Verse'},
    {at:384,name:'D7',tones:0x245,part:'Verse'},
    {at:768,name:'Gmaj7',tones:0x8c4,part:'Chorus'}]};
  const count=()=>document.querySelectorAll('#gBoard [data-target]').length;
  previewSession={from:0,loopTicks:768};
  guitarUpdate(287);if(count())throw Error('targets early');
  guitarUpdate(288);if(!count())throw Error('no targets');
  guitarUpdate(384);if(count())throw Error('targets late');
  guitarUpdate(700);if(!count()||$('gNext').textContent!=='Am7')throw Error('loop target');
  previewSession.loopTicks=0;
  song.changes[2]={at:768,name:'Abmaj7',tones:0x189,part:'Chorus',shift:1};
  guitarUpdate(700);
  if($('gNext').textContent!=='Abmaj7'||$('gTargets').textContent!=='C · G')throw Error('shifted chorus');
  $('gLand').value='0';guitarUpdate(700);if(count())throw Error('targets disabled');
  $('gLand').value='2';guitarUpdate(192);if(!count())throw Error('two beat cue');
  $('gLand').value='1';previewSession=null;song=prior;guitarPainted='';guitarUpdate(0);
});
await p.click('#gMutes button:nth-child(4)');
await p.evaluate(()=>practiceRange(5,8,false));
await p.waitForFunction(()=>$('gLoop').textContent.includes('5–8'));
await p.click('#gShare2');
const link=await p.inputValue('#gURL');console.log('link',link.length,await p.innerText('#gMessage'));assert(link.startsWith("https:"));
await p.waitForSelector('#qrCode');
await p.click('#sharePanel [data-close]');
await p.click('#gPlay');await p.waitForFunction(()=>previewSession?.chartTick>30);
await p.click('#gPlay');await p.waitForFunction(()=>previewSession.paused);
await p.click('#gPlay');await p.waitForFunction(()=>!previewSession.paused);
await p.click('#gStop');
await p.click('#gLoop');await p.waitForFunction(()=>previewSession?.chartTick>=4*song.span);
await p.click('#gMarkA');await p.click('#gMarkB');await p.waitForFunction(()=>previewSession?.loopTicks===song.span);await p.click('#gStop');await p.evaluate(()=>practiceRange(5,8,false));
const q=await ctx.newPage();await q.goto(url+'#'+link.split('#')[1]);await q.waitForSelector('#launch[open]');
assert(await q.evaluate(()=>!previewSession&&getComputedStyle($('launchGuitar')).color!==getComputedStyle($('launchGuitar')).backgroundColor));await q.click('#launchGuitar');await q.waitForSelector('#guitar[open]');
const chart=()=>[song.key,song.bpm,song.changes.map(c=>c.name),$('barA').value,$('barB').value,$('gBox').selectedIndex,mixer[3].mute];
assert.deepEqual(await q.evaluate(chart),await p.evaluate(chart));
assert(!await q.evaluate(()=>!!previewSession));
console.log('roundtrip',await q.evaluate(()=>[$('gTitle').textContent,song.key,song.bpm]));
await q.click('#guitar [data-close]');await q.click('#gPaste');
await q.fill('#gURL',link+'a');await q.click('#gImport');assert(await q.isVisible('#sharePanel'));
await q.fill('#gURL',link);await q.click('#gImport');await q.waitForSelector('#guitar[open]');
assert.deepEqual(await q.evaluate(chart),await p.evaluate(chart));
assert.deepEqual(await p.evaluate(()=>{let bad=[];for(const r of rows){row=r;try{readBacking(backingURL())}catch(e){bad.push([r.title,e.message])}}return bad}),[]);
assert(!errors.length);console.log('220 backing links, transport, live A–B, sharing and damaged link checks passed');
}finally{await b.close()}})().catch(e=>{console.error(e);process.exitCode=1})
