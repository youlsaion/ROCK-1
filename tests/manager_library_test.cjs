// Run with Playwright against a packed manager. No physical device is used.
const {chromium}=require('playwright'),assert=require('node:assert/strict');
(async()=>{
  const browser=await chromium.launch({channel:process.env.ROCK_BROWSER});
  try{
    const page=await browser.newPage(),errors=[];
    page.setDefaultTimeout(7000);
    page.on('pageerror',e=>errors.push(e.message));
    await page.goto(process.argv[2]||require('url').pathToFileURL(require('path').resolve('build/manager/ROCK-1-Song-Manager.html')).href);
    async function check(label,total){
      const state=await page.evaluate(()=>[$('filter').selectedOptions[0].textContent,$('count').textContent]);
      console.log(state);
      assert.deepEqual(state,[label,total]);
    }
    await check('All songs','220 / 220');
    const backup=await page.evaluate(()=>{
      window.fixture=packDraft(defaults(90)).preview;
      openDevice=async()=>({close:async()=>{},onDisconnect:fn=>{window.unplug=fn}});
      readLibrary=async()=>window.fixture;
      canWrite=async()=>false;
      return Array.from(bkEncode([...fixture].map(([id,data])=>({id,data})),{id:'FM-1_821'}));
    });
    await page.fill('#search','zzzz');
    await page.click('#read');
    await check('Saved on FM-1','1 / 221');
    await page.evaluate(()=>window.unplug());
    await check('All songs','221 / 221');
    await page.evaluate(()=>{window.fixture=new Map();canWrite=async()=>true;supportsSongs=async()=>false});
    await page.click('#read');
    await check('Saved on FM-1','0 / 220');
    await page.click('#browse');
    await check('All songs','220 / 220');
    await page.click('#read');
    await check('All songs','220 / 220');
    await page.setInputFiles('#file',{name:'example.p1bak',mimeType:'application/octet-stream',buffer:Buffer.from(backup)});
    await page.waitForFunction(()=>$('origin').textContent.startsWith('Backup file'));
    await check('Saved in backup','1 / 221');
    assert.deepEqual(errors,[]);
  }finally{await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1});
