// SPDX-License-Identifier: GPL-3.0-only
// Verify that ROCK-1 boots silently, then renders audio and screen frames after PLAY.
import fs from "fs";
const wasm = fs.readFileSync(process.argv[2]);
let mem;
const wasi = new Proxy({ clock_time_get: (id, p, out) => { new DataView(mem.buffer).setBigUint64(out, 0n, true); return 0; },
  fd_write: (fd, iov, n, out) => { new DataView(mem.buffer).setUint32(out, 0, true); return 0; } }, { get: (t, k) => k in t ? t[k] : () => 0 });
const { instance } = await WebAssembly.instantiate(wasm, { wasi_snapshot_preview1: wasi, env: new Proxy({}, { get: () => () => 0 }) });
const ex = instance.exports; mem = ex.memory;
if (ex._initialize) ex._initialize();
ex.web_master(2800); ex.web_boot();
let peak = 0;
for (let i = 0; i < 3400; i++) {
  if (i === 1800) {
    if (peak !== 0 || !ex.web_blits()) throw new Error("Expected a silent start with screen frames");
    ex.web_buttons(1 << 10); // PLAY
  }
  if (i === 1832) ex.web_buttons(0);
  ex.web_render(128);
  const l = new Float32Array(mem.buffer, ex.web_out_l(), 128);
  for (const v of l) peak = Math.max(peak, Math.abs(v));
}
console.log("peak", peak.toFixed(3), "blits", ex.web_blits());
if (!(peak > 0.05 && peak < 1)) throw Error("Unexpected audio peak");

function advance(ms) {
  for (let i=0;i<ms*44.1;i+=128) ex.web_render(128);
}
function tap(bit) {
  ex.web_buttons(1<<bit); advance(80);
  ex.web_buttons(0); advance(120);
}
tap(8); // ARP
if (!ex.web_jam()) throw Error("Jam did not open");
tap(11); // REC
const midi=(st,d1,d2)=>ex.web_midi((st<<8)|(d1<<16)|(d2<<24));
midi(0xb2,64,127);
midi(0x92,42,120); advance(80);
midi(0x82,42,0); advance(300);
midi(0xb2,64,0);
midi(0x92,90,79); advance(80);
ex.web_midi(0); // disconnect
advance(100);
tap(10); advance(900); tap(7); advance(1500);
const len=ex.web_store_len(30);
if (len<26) throw Error("No saved JAM");
const jam=new Uint8Array(mem.buffer,ex.web_store(30),len);
if (jam[8]!==2 || (jam[20]&127)!==42 || (jam[25]&127)!==90 ||
    jam[18]<=jam[23] || !(jam[20]&128) || (jam[25]&128))
  throw Error("Expected original pitch, pedal and velocity from MIDI");
new Uint8Array(mem.buffer,ex.web_buffer(),len).set(jam);
if (!ex.web_valid(30,len) || ex.web_valid(30,2)) throw Error("Invalid JAM validation");
console.log("External MIDI recording, sustain, release, storage and backup validation passed");
