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
const stats=await p.evaluate(()=>[rows.length,rows.filter(r=>r.tempo).length,rows.filter(r=>r.steps).length,rows[0].steps,rows[0].tempo,rows[0].mode,rows[0].keyPc]);
console.log(stats);assert.deepEqual(stats.slice(0,2),[220,220]);
await p.click('#moreFilters');
for(const scale of ['Blues','Dorian','Pentatonic']){
 await p.selectOption('#flavor',scale);const n=await p.evaluate(()=>quickRows.length);console.log(scale,n);assert(n>0);
}
await p.click('#clearExtra');
await p.selectOption('#rootFilter','9');await p.selectOption('#quality','Minor');
await p.fill('#minBpm','80');await p.fill('#maxBpm','110');
assert(await p.evaluate(()=>quickRows.length>0&&quickRows.every(r=>r.keyPc===9&&r.tempo>=80&&r.tempo<=110)));
await p.click('#clearExtra');await p.fill('#degrees','I V vi IV');
assert(await p.evaluate(()=>quickRows.every(r=>r.steps.includes('1564'))));
await p.click('#clearExtra');
await p.evaluate(()=>{for(const i of [2,5,90])document.querySelectorAll('.quickPlay')[i].click()});
await p.waitForFunction(()=>previewSession?.chartTick>5);
assert(await p.evaluate(()=>row===rows[90]&&historyKeys[0]==='90'));
await p.click('#gOpen');
await p.selectOption('#gBox',{index:5});await p.selectOption('#tuning',{index:1});
const openStrings=()=>p.evaluate(()=>Array.from(document.querySelectorAll('#gBoard text[x="18"]'),t=>pitchIndex(t.textContent)));
assert.deepEqual(await openStrings(),[4,11,7,2,9,2]);
await p.selectOption('#tuning',{index:2});
assert.deepEqual(await openStrings(),[3,10,6,1,8,3]);
await p.selectOption('#capo',{index:3});await p.check('#leftHand');
assert.deepEqual(await openStrings(),[6,1,9,4,11,6]);
assert(await p.evaluate(()=>+$('gBoard').querySelector('text').getAttribute('x')>500));
await p.selectOption('#noteLabel',{index:1});
await p.selectOption('#noteSet',{index:5});
assert(await p.evaluate(()=>previewSession.chartTick>5&&boardMask(song.guide,song.changes[0],0,5)===song.changes[0].tones));
await p.reload();assert(await p.evaluate(()=>$('leftHand').checked&&$('capo').value==='3'&&$('noteSet').selectedIndex===5&&historyKeys[0]==='90'));
await p.selectOption('#filter','recent');await p.click('#randomPlay');await p.waitForFunction(()=>previewSession?.chartTick>5);
assert(!errors.length);console.log('Quick play, filters, prefs, recent, random passed');
}finally{await b.close()}
})().catch(e=>{console.error(e);process.exitCode=1})
