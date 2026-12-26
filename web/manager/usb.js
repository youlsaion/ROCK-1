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
  async function create(packet){
    async function send(bytes,index){
      return ask(bytes,d=>{
        const a=bkParseAck(d);
        if(!a||a.obj!==125)return;
        if(a.status===6&&index===127)return false;
        if(a.status===4)throw Error('Stop playback, save your JAM and close the FM-1 song menu first.');
        if(a.status===5)throw Error('Destination changed. Reconnect to refresh My Songs.');
        if(a.status||a.idx!==index)throw Error('FM-1 rejected this arrangement. Check firmware compatibility.');
        return true;
      },10000);
    }
    for(let offset=0;offset<packet.length;offset+=BK_CHUNK){
      const index=offset/BK_CHUNK;
      await send(bkChunkMsg(125,index,packet.length,packet.slice(offset,offset+BK_CHUNK)),index);
    }
    return send([240,125,80,66,8,125,packet.length>>7,packet.length&127,247],127);
  }
  return {read,upload,create,onDisconnect(fn){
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

async function supportsSongs(device){
  try{return sameBytes(await device.read(125,1000),[1])}catch{return false}
}
function fingerprint(bytes){
  let h=2166136261;
  for(const v of bytes)h=Math.imul(h^v,16777619);
  return h>>>0;
}
function slotFree(data,m){
  if(!Number.isInteger(m)||m<1||m>18)return false;
  const index=m-1;
  return !data.get(28+Math.floor(index/9))?.[8+386*(index%9)] &&
    !data.get(36)?.[4+13*(220+index)] && ![30,33].some(id=>data.get(id)?.[11]===m);
}
// Keep the first nine 386-byte rows at their original offsets. The optional
// tail holds nine independent 36-byte section maps, in the same flash write.
const bankPrefix=8+9*386, chartSize=36;
function readChart(bank,index){
  const off=bankPrefix+chartSize*index;
  const b=bank?.slice(off,off+chartSize)||[];
  return Array.from({length:48},(_,j)=>{
    const i=6*j>>3;
    return ((b[i]|b[i+1]<<8)>>(6*j%8))&63;
  });
}
function chartBytes(chart){
  const bytes=new Uint8Array(chartSize);
  chart.forEach((v,j)=>{
    const i=6*j>>3,x=v<<(6*j%8);
    bytes[i]|=x;
    if(i+1<bytes.length)bytes[i+1]|=x>>8;
  });
  return bytes;
}
const timingOffset=bankPrefix+9*chartSize;
function lengthBytes(codes){
  const bits=codes.reduce((v,k,i)=>v|(k<<(i*3)),0);
  return Uint8Array.of(bits,bits>>8,bits>>16);
}
function readLengths(bank,index){
  const at=timingOffset+3*index,b=bank||[];
  const bits=b[at]|b[at+1]<<8|b[at+2]<<16;
  return Array.from({length:8},(_,i)=>(bits>>(i*3))&7);
}
function putChart(bank,index,bytes,codes){
  const out=new Uint8Array(timingOffset+27);
  out.set(bank);out.set(bytes,bankPrefix+chartSize*index);
  if(codes)out.set(lengthBytes(codes),timingOffset+3*index);
  if(out.subarray(timingOffset).some(Boolean))return out;
  return out.subarray(bankPrefix).some(Boolean)?out.slice(0,timingOffset):out.slice(0,bankPrefix);
}
async function supportsVariants(device){
  try{return sameBytes(await device.read(120,1100),[6])}catch{return false}
}
async function supportsOrder(device){
  try{return sameBytes(await device.read(121,1100),[5])}catch{return false}
}
async function supportsLengths(device){
  try{return sameBytes(await device.read(122,1100),[4])}catch{return false}
}
async function supportsSections(device){
  try{return sameBytes(await device.read(123,1100),[3])}catch{return false}
}
async function supportsEdits(device){
  try{return sameBytes(await device.read(124,1100),[2])}catch{return false}
}
async function sendCopy(device,data,arrangement,m,progress,saveBackup,update=false){
  const {values,title,record}=arrangement;
  const variable=arrangement.variants?.some(Boolean)||arrangement.originalVariants?.some(Boolean);
  const ordered=variable||!!(arrangement.order?.length||arrangement.originalOrder?.length);
  const timed=ordered||!!(arrangement.lengths?.some(Boolean)||arrangement.originalLengths?.some(Boolean));
  const sectioned=timed||!!(arrangement.chart?.some(Boolean)||arrangement.originalChart?.some(Boolean));
  const full=!!arrangement.base||sectioned;
  const index=m-1,bankID=m<=9?28:29,offset=8+386*(index%9);
  if(update){
    const previous=data.get(bankID)?.slice(offset,offset+386);
    if(!full||!Number.isInteger(m)||m<1||m>18||arrangement.target!==m||
       !previous?.[0]||previous[0]!==record[0]||!sameBytes(previous,arrangement.base))
      throw Error('The original slot changed. Reopen the song from the connected device.');
  }
  if((!update&&!slotFree(data,m))||!/^[ -~]{1,12}$/.test(title)||values.length!==46||record.length!==386)
    throw Error('Select an empty slot and enter a valid title.');
  if(variable?!await supportsVariants(device):ordered?!await supportsOrder(device):timed?!await supportsLengths(device):sectioned?!await supportsSections(device):full?!await supportsEdits(device):!await supportsSongs(device))throw Error('Install matching ROCK-1 firmware before sending.');
  const fresh=await readLibrary(device,progress);
  for(const {id} of BK_OBJECTS)
    if(!sameBytes(fresh.get(id)||[],data.get(id)||[]))throw Error('Library changed. Disconnect and reconnect before sending.');

  let expected=(fresh.get(bankID)||arrangement.empty[bankID-28]).slice();
  const check=full?16:2+values.length+13;
  const packet=new Uint8Array(check+8+(full?record.length:0)+(sectioned?chartSize:0)+(timed?3:0)),view=new DataView(packet.buffer);
  if(full){
    packet.set([variable?6:ordered?5:timed?4:sectioned?3:2,m,Number(update)]);
    packet.set(record,24);
  }else{
    packet.set([1,m]);packet.set(values,2);
  }
  packet.set(utf8.encode(title),check-13);
  view.setUint32(check,fingerprint(expected),true);
  if(sectioned){
    const bytes=chartBytes(arrangement.chart||[]);
    packet.set(bytes,24+record.length);
    if(timed)packet.set(lengthBytes(arrangement.lengths||[]),packet.length-3);
    expected=putChart(expected,index%9,bytes,timed?arrangement.lengths:null);
  }
  view.setUint32(check+4,fingerprint(sectioned?packet.subarray(24):record),true);
  expected.set(record,offset);
  await saveBackup();
  progress('Saving M'+pad2(m)+' and verifying… Keep USB connected.');
  const named=await device.create(packet);
  const bank=await device.read(bankID);
  if(!sameBytes(bank,expected))throw Error('Cannot verify the song. Reconnect and check My Songs before retrying.');
  if(full)for(let id=30;id<=35;id++){
    if(!sameBytes(fresh.get(id)||[],await device.read(id)))
      throw Error('JAM data changed during verification. Check the backup.');
  }
  fresh.set(bankID,bank);
  const titles=await device.read(36);
  if(named){
    renameSong(fresh,{id:219+m},title);
    if(!sameBytes(titles,fresh.get(36)))throw Error('Song saved. Reconnect to check its title.');
  }
  if(titles.length)fresh.set(36,titles);
  return {fresh,named};
}
