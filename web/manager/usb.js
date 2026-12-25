// SPDX-License-Identifier: GPL-3.0-only
const sameBytes=(a,b)=>a.length===b.length&&a.every((v,i)=>v===b[i]);
async function openDevice(){
  if(!navigator.requestMIDIAccess)throw Error('USB needs desktop Chrome or Edge. You can also open a backup.');
  const midi=await navigator.requestMIDIAccess({sysex:true});
  const find=ports=>Array.from(ports.values()).filter(p=>p.state==='connected'&&/FM-1/i.test(p.name));
  const inputs=find(midi.inputs),outputs=find(midi.outputs);
  if(inputs.length!==1||outputs.length!==1)throw Error('Connect one FM-1 via USB and close other MIDI apps.');
  const input=inputs[0],out=outputs[0];
  await input.open();await out.open();
  function ask(bytes,parse,ms=3500){
    return new Promise((resolve,reject)=>{
      let timer;
      const finish=(err,value)=>{input.onmidimessage=null;clearTimeout(timer);if(err)reject(err);else resolve(value)};
      const arm=()=>{clearTimeout(timer);timer=setTimeout(()=>finish(Error('No reply from FM-1. Check firmware and USB.')),ms)};
      input.onmidimessage=event=>{
        try{
          const v=parse(event.data);
          if(v!==undefined)finish(null,v);
          else if(event.data[0]===240&&event.data[3]===67)arm();
        }catch(err){finish(err)}
      };
      arm();
      try{out.send(bytes)}catch(err){finish(err)}
    });
  }
  async function read(id,ms){
    let buf,offset=0;
    return ask(bkReadMsg(id),d=>{
      const f=bkParseFrame(d);
      if(!f||f.obj!==id)return;
      if(!buf)buf=new Uint8Array(f.len);
      if(f.len>BK_MAX||buf.length!==f.len||offset!==f.idx*BK_FRAME||f.data.length!==Math.min(BK_FRAME,f.len-offset))throw Error('Incomplete MIDI data. Read again.');
      buf.set(f.data,offset);offset+=f.data.length;
      if(offset===f.len)return buf;
    },ms);
  }
  async function upload(data){
    if(data.length!==3100)throw Error('Invalid title bank.');
    async function send(msg,idx){
      await ask(msg,d=>{
        const ack=bkParseAck(d);
        if(!ack)return;
        if(ack.obj===36&&ack.status===4)throw Error('FM-1 busy. Stop playback or recording, close Rename on the device, then retry Sync FM-1.');
        if(ack.obj===36&&ack.status===5)throw Error('Names changed on FM-1. Save an edited backup and reconnect.');
        if(ack.obj!==36||ack.idx!==idx||ack.status)throw Error('FM-1 rejected the title update. Read again.');
        return true;
      },10000);
    }
    for(let offset=0;offset<data.length;offset+=BK_CHUNK){
      const i=offset/BK_CHUNK;
      await send(bkChunkMsg(36,i,data.length,data.subarray(offset,offset+BK_CHUNK)),i);
    }
    // Commit only the staged titles. Restore and restart are separate commands.
    await send([240,125,80,66,7,36,data.length>>7,data.length&127,247],127);
    const back=await read(36);
    if(!sameBytes(back,data))throw Error('Title verification failed. Reconnect and read again.');
  }
  return {read,upload,onDisconnect(fn){
    input.onstatechange=out.onstatechange=()=>{
      if(input.state!=='connected'||out.state!=='connected')fn();
    };
  },close:async()=>{input.onstatechange=out.onstatechange=null;input.onmidimessage=null;await Promise.allSettled([input.close(),out.close()])}};
}
async function readLibrary(device,progress){
  const objects=new Map();
  for(const {id,name} of BK_OBJECTS){
    progress('Reading '+name+'…');
    const data=await device.read(id);
    if(data.length)objects.set(id,data);
  }
  return objects;
}
async function canWrite(device){
  try{return (await device.read(126,900)).length===0}catch{return false}
}
async function writeNames(device,objects,original,progress){
  if(!await canWrite(device))throw Error('Live name sync requires v0.9.7 or later.');
  const fresh=await readLibrary(device,progress);
  for(const {id} of BK_OBJECTS){
    const before=id===36?original:objects.get(id);
    const after=fresh.get(id);
    // Starting playback updates last_played (bytes 10 and 11 of globals).
    if(id===4&&before?.length===64&&after?.length===64&&
        before.every((v,i)=>i===10||i===11||v===after[i]))continue;
    if(!sameBytes(before||[],after||[]))throw Error('FM-1 data changed. Save a backup of your edits, then read the device again.');
  }
  progress('Writing names and verifying… Keep USB connected.');
  await device.upload(objects.get(36));
}
