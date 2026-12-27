// SPDX-License-Identifier: GPL-3.0-only
import "./rockbridge.js";
import {BK_OBJECTS, bkEncode, bkDecode, bkRestorePlan} from "./fm1backup.js";

const el = id => document.getElementById(id);
const notify = text => { el("libraryStatus").textContent = text; };
const commands = ["songOpen","backupSave","backupOpen","editManager"];
let snapshot = {}, pending = null, restoring = false, writeFailed = false;
const known = new Set(BK_OBJECTS.map(o => o.id));
function encodeStore(store) {
  const raw = {};
  for (const [o, bytes] of Object.entries(store)) {
    if (known.has(+o) && bytes.length) raw[o] = btoa(String.fromCharCode(...bytes));
  }
  return JSON.stringify(raw);
}
function readStore() {
  try {
    const raw = JSON.parse(localStorage.getItem(STORE_KEY) || "{}");
    for (const [id,s] of Object.entries(raw)) {
      if (known.has(+id) && String(+id)===id && typeof s==="string" && s.length && s.length<=5120)
        snapshot[id] = Uint8Array.from(atob(s), c=>c.charCodeAt(0));
    }
  } catch {
    writeFailed = true;
    notify("Cannot read browser storage. Use Save backup before leaving.");
  }
  return snapshot;
}
function persist(store) {
  if (restoring) return;
  snapshot = store;
  try {
    if (writeFailed) return;
    localStorage.setItem(STORE_KEY,encodeStore(store));
    el("savedState").textContent = "Saved in this browser";
  } catch {
    writeFailed = true;
    el("savedState").textContent = "Session only";
    notify("Browser storage unavailable. Use Save backup before leaving.");
  }
}
function backup() {
  const items = BK_OBJECTS.filter(o=>snapshot[o.id]?.length).map(({id})=>({id,data:snapshot[id]}));
  if (!items.length) return false;
  const bytes = bkEncode(items,{id:"FM-1_821",created:new Date().toISOString(),source:"ROCK-1 emulator"});
  const a=document.createElement("a");
  a.download="ROCK-1-"+new Date().toISOString().replace(/[:.]/g,"-")+".p1bak";
  a.href=URL.createObjectURL(new Blob([bytes],{type:"application/octet-stream"}));
  a.click();
  setTimeout(()=>URL.revokeObjectURL(a.href),30000);
  return true;
}
function songPacket(doc) {
  const invalid = () => { throw Error("Invalid song. Save it again in ROCK-1 v0.9.8 Song Manager."); };
  if (doc?.format!=="ROCK-1" || doc.catalog!==1 || doc.engine!=="0.9.8" ||
      ![1,2,3,4,5,6].includes(doc.schema) || typeof doc.title!=="string" ||
      !/^[ -~]{1,12}$/.test(doc.title) || !doc.title.trim()) invalid();
  const field=(a,n,max)=>{
    if (!Array.isArray(a)||a.length!==n||a.some(x=>!Number.isInteger(x)||x<0||x>max)) invalid();
    return a;
  };
  const chart=doc.schema>=3 ? field(doc.chart,48,63) : Array(48).fill(0);
  if (chart.some(x=>x && !(x&7))) invalid();
  const lengths=doc.schema>=4 ? field(doc.lengths,8,7) : Array(8).fill(0);
  // The packed row already contains the order, chord overrides and step keys.
  if (!doc.record?.length || doc.record.length>512) invalid();
  const record=field(doc.record,doc.record.length,255);
  if (record[0]!==doc.values?.[0]+1) invalid();
  return {title:new TextEncoder().encode(doc.title.trim()),record,chart,lengths,schema:doc.schema};
}
function lock(value) {
  for (const id of commands) el(id).disabled=value;
}
async function openFile(input) {
  const file=input.files[0];
  input.value="";
  if (!file || pending) return;
  lock(true);
  try {
    if (input.id==="songInput") {
      if (file.size>16384) throw Error("Song file too large.");
      const doc=JSON.parse(await file.text()), song=songPacket(doc);
      pending={title:doc.title};
      send({type:"song",song});
    } else {
      if (file.size>200000) throw Error("Backup too large.");
      const items=bkDecode(new Uint8Array(await file.arrayBuffer())).objs;
      if (!items.length || new Set(items.map(o=>o.id)).size!==items.length ||
          items.some(o=>!known.has(o.id))) throw Error("Invalid backup contents.");
      // Check links first. The worklet validates each record with the firmware.
      const {plan:supported,skipped:ignored}=bkRestorePlan(items,()=>true);
      pending={items:supported,warning:ignored.length?"Use defaults for incompatible records ("+ignored.join(", ")+")? Keep the original backup. ":""};
      send({type:"validate",items:supported});
    }
  } catch (err) { notify("Cannot open file. "+err.message); pending=null; lock(false); }
}
let selectedSong=-1, incoming=null;
function message(m) {
  if(m.type==="frame")selectedSong=m.songID;
  if(incoming && m.type==="frame" && m.genre>=0 && !pending){
    const doc=incoming;incoming=null;
    try{
      const packet=songPacket(doc);
      lock(true);pending={title:doc.title};send({type:"song",song:packet});
    }catch(err){notify(err.message)}
  }
  if (m.type==="frame" && m.store) persist(m.store);
  if (m.type==="frame" && m.genre>=0 && !pending && el("songOpen").disabled) lock(false);
  if (!pending) return;
  const busy="Stop playback, save edits and return to HOME. Then try again.";
  if (m.type==="imported") {
    const errors={1:"My Songs is full. Free a slot first.",4:busy,5:"Cannot read My Songs.",6:"Song saved without a title."};
    notify(m.slot>0 ? "M"+String(m.slot).padStart(2,"0")+" · "+pending.title+" loaded. Press Play."+
      (writeFailed?" Session only. Save a backup.":"") : errors[-m.slot]||"Incompatible song data.");
  } else if (m.type==="snapshot") {
    notify(backup() ? "Backup downloaded."+(m.busy?" Only saved changes are included.":"") : "No saved data yet.");
  } else if (m.type==="validated") {
    if (!m.valid) notify("Invalid or incompatible backup. Nothing changed.");
    else if (m.busy) notify(busy);
    else if (confirm(pending.warning+"Replace all emulator songs, JAM takes and settings with this backup? The current saved library will download first. The emulator will restart.")) {
      try {
        backup();
        const next=Object.fromEntries(pending.items.map(o=>[o.id,o.data]));
        localStorage.setItem(STORE_KEY,encodeStore(next));
        restoring=true;
        location.reload();
      } catch { notify("Restore failed. Check browser storage permissions."); }
    }
  } else return;
  pending=null;
  lock(false);
}
for (const [id,input] of [["songOpen","songInput"],["backupOpen","backupInput"]]) {
  el(id).onclick=()=>el(input).click();
  el(input).onchange=()=>openFile(el(input));
}
el("backupSave").onclick=()=>{pending={};lock(true);send({type:"snapshot"});};
window.rockLibrary={readStore,message};

el('editManager').onclick=()=>{
  const path=location.protocol==='file:'?'../manager/ROCK-1-Song-Manager.html':'../manager/';
  notify('Opening the saved arrangement. Save on the emulator first to include edits.');
  openRockTab(path,{id:selectedSong,library:snapshot},notify);
};
receiveRockTab(data=>{
  try{
    songPacket(data.song);
    incoming=data.song;
    notify('Song ready. Switch on to import into a free My Songs slot.');
    if(!el('go').disabled)el('go').click();
  }catch(err){notify(err.message)}
});
