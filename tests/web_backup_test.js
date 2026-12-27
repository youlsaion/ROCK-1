// SPDX-License-Identifier: GPL-3.0-only
// The installer page's backup and restore messages and file (web/fm1backup.js), against the firmware's (firmware/src/backup_proto.h; its host test builds the same
// frame): a frame parses, a damaged one does not, a chunk is what the firmware's parser takes, and a backup file comes back as it went. node tests/web_backup_test.js
const fs = require("fs");
const path = require("path");
const src = fs.readFileSync(path.join(__dirname, "..", "web", "fm1backup.js"), "utf8").replace(/^export /gm, "");
const M = new Function(src + "; return { bkRestorePlan, bkUnrelated, BK_CHUNK, BK_FRAME, BK_MAX, BK_OBJECTS, bkName, bkSum, bkChunkMsg, bkReadMsg, bkCommitMsg, bkRestartMsg, bkParseFrame, bkParseAck, bkCrc32, bkEncode, bkDecode, MM_OBJ, MM_LEN, mmEncode, mmDecode };")();
let bad = 0;
const check = (name, ok) => { console.log((ok ? "  ok   " : "  FAIL ") + name); if (!ok) bad++; };
const globalRecord=new Uint8Array(64);
globalRecord.set([80,77,71,76]);
for(const [id,n,tag] of [[2,208,'3NWO'],[0,152,'SSY7']]){
  const data=new Uint8Array(n),map=new Map([[4,globalRecord]]);
  data.set(Buffer.from(tag));
  check('Ignore unrelated record '+id+' only in mixed library',M.bkUnrelated(id,data,map)&&
    !M.bkUnrelated(id,data,new Map())&&!M.bkUnrelated(id,data.slice(1),map)&&!M.bkUnrelated(28,data,map));
  data[0]^=1;
  check('Reject unknown signature '+id,!M.bkUnrelated(id,data,map));
}
const eq = (a, b) => JSON.stringify(Array.from(a)) === JSON.stringify(Array.from(b));

// the frame bk_build_frame(f, 3, 1, 100, {0x12, 0xAB}, 2) makes (tests/host/dxproto_test.c checks the same bytes)
const vec = [0xF0, 0x7D, 0x50, 0x43, 0x03, 0x00, 0x01, 0x00, 0x64, 0x00, 0x02, 0x01, 0x02, 0x0A, 0x0B, 0x7E, 0xF7];
const f = M.bkParseFrame(vec);
check("the firmware's frame parses", f && f.obj === 3 && f.idx === 1 && f.len === 100 && eq(f.data, [0x12, 0xAB]));
const dmg = vec.slice(); dmg[13] ^= 1;
check("a damaged frame does not", M.bkParseFrame(dmg) === null);
check("a short frame does not", M.bkParseFrame(vec.slice(0, 12)) === null && M.bkParseFrame([]) === null);

// a chunk, as the firmware's parser wants it: 7D 50 42 03 obj idx(2) len(2) n(2) [2n] chk, F0 .. F7 around it
const data = new Uint8Array(300).map((_, i) => (i * 7 + 1) & 255);
const msg = M.bkChunkMsg(9, 1, 3000, data.subarray(0, 256));
check("a chunk is F0 7D 50 42 03 .. F7, all 7-bit between", msg[0] === 0xF0 && msg[msg.length - 1] === 0xF7 && msg.slice(1, -1).every((b) => b < 128) && eq(msg.slice(1, 5), [0x7D, 0x50, 0x42, 0x03]));
check("a chunk of 256 is 12 + 512 + 1 bytes longer than F0 .. F7's two", msg.length === 2 + 12 + 512);
const m = msg.slice(1, -1);
const n = (m[9] << 7) | m[10];
check("its n, idx and len", n === 256 && m[4] === 9 && ((m[5] << 7) | m[6]) === 1 && ((m[7] << 7) | m[8]) === 3000);
let back = [];
for (let k = 0; k < n; k++) back.push((m[11 + 2 * k] << 4) | m[12 + 2 * k]);
check("its bytes come out", eq(back, data.subarray(0, 256)));
check("its checksum (the data bytes plus it add up to 0 modulo 128)", (m.slice(4, 11 + 2 * n).reduce((a, b) => a + b, 0) + m[11 + 2 * n]) % 128 === 0);

check("the short messages", eq(M.bkReadMsg(5), [0xF0, 0x7D, 0x50, 0x42, 0x01, 5, 0xF7]) && eq(M.bkCommitMsg(5, 3776), [0xF0, 0x7D, 0x50, 0x42, 0x04, 5, 29, 64, 0xF7]) &&
  eq(M.bkRestartMsg(), [0xF0, 0x7D, 0x50, 0x42, 0x05, 0xF7]));
const ack = M.bkParseAck([0xF0, 0x7D, 0x50, 0x44, 7, 0x7F, 0, 0xF7]);
check("an answer", ack && ack.obj === 7 && ack.idx === 0x7F && ack.status === 0 && M.bkParseAck([0xF0, 0x7D, 0x50, 0x57, 1, 2, 3, 0xF7]) === null);

// the objects: the panel's calibration (1) is never among them, every other store is, each once
const ids = M.BK_OBJECTS.map((o) => o.id);
check("the objects: 36, no panel, none twice", ids.length === 36 && !ids.includes(1) && new Set(ids).size === 36 && ids.every((i) => i >= 0 && i <= 36));
check("their names", M.bkName(0) === "CLASSIC" && M.bkName(5) === "BLUES" && M.bkName(19) === "SHOEGAZ" && M.bkName(20) === "GLAM" && M.bkName(21) === "POPPUNK" && M.bkName(22) === "METAL" && M.bkName(23) === "chord types" && M.bkName(24) === "MIDI map" && M.bkName(25) === "THRASH" && M.bkName(27) === "STONER" && M.MM_OBJ === 24);

// the file
const objs = [{ id: 0, data: new Uint8Array(3776).map((_, i) => i & 255) }, { id: 4, data: new Uint8Array(12).fill(7) }, { id: 12, data: new Uint8Array(0) }];
const songs = [28,29].map(id => ({ id, data: new Uint8Array(3482).fill(id) }));
const banks = M.bkDecode(M.bkEncode(songs, {})).objs;
check("both My Songs banks survive a backup", banks.length === 2 && banks.every((o,i) =>
  o.id === songs[i].id && eq(o.data,songs[i].data) && M.bkName(o.id).startsWith("My Songs")));
const file = M.bkEncode(objs, { id: "FM-1_7001307", created: "2026-10-25" });
const dec = M.bkDecode(file);
check("a backup file comes back as it went", dec.objs.length === 3 && dec.objs.every((o, i) => o.id === objs[i].id && eq(o.data, objs[i].data)) && dec.info.id === "FM-1_7001307");
const rot = file.slice(); rot[100] ^= 0x10;
let threw = false; try { M.bkDecode(rot); } catch (_) { threw = true; }
check("a damaged file is refused", threw);
threw = false; try { M.bkDecode(new TextEncoder().encode("hello, not a backup, really")); } catch (_) { threw = true; }
check("a file that is not a backup is refused", threw);
// the player's MIDI map (0.16.11): the emulator's learned list to the firmware's bytes (ui.c mm_ok) and back; MASTER left out
{
  const learned = { "c:0:20": { t: "e3", mode: "abs" }, "c:1:21": { t: "e0", mode: "rel64" }, "c:0:22": { t: "e6", mode: "rel2c" }, "n:9:36": { t: "b10" }, "c:0:64": { t: "b11" }, "n:0:60": { t: "k26" }, "c:0:7": { t: "m", mode: "abs" } };
  const r = M.mmEncode(learned), b = r.bytes;
  check("a map is " + M.MM_LEN + " bytes, MAP1, its count", b.length === 152 && String.fromCharCode(...b.slice(0, 4)) === "MAP1" && b[4] === 6 && r.n === 6 && r.left === 1);
  check("an entry: channel, CC, how it counts; the number; the control", eq(b.slice(8, 11), [0x10, 20, 67]) && eq(b.slice(11, 14), [0x31, 21, 64]) && eq(b.slice(14, 17), [0x50, 22, 70]) && eq(b.slice(17, 20), [9, 36, 10]) && eq(b.slice(23, 26), [0, 60, 58]));
  const back = M.mmDecode(b);
  check("it comes back as it went (MASTER aside)", JSON.stringify(back) === JSON.stringify(Object.fromEntries(Object.entries(learned).filter(([, m]) => m.t !== "m").map(([k, m]) => [k, m.t[0] === "e" ? { t: m.t, mode: m.mode } : { t: m.t }]))));
  const many = {}; for (let i = 0; i < 60; i++) many["c:0:" + i] = { t: "k" + (i % 27) };
  check("48 at most", M.mmEncode(many).n === 48 && M.mmEncode(many).left === 12);
  check("not a map: null", M.mmDecode(new Uint8Array(152)) === null && M.mmDecode(b.slice(0, 100)) === null);
}
{
  const assert = require("node:assert/strict");
  const record = (id,data=new Uint8Array(3516)) => ({id,data});
  const head=record(30);
  head.data.set([120,5],8); // 1,400 notes
  const tail=record(31,head.data.slice());
  const valid=()=>true;
  const prepare=items=>M.bkRestorePlan(items,valid);
  assert.throws(()=>M.bkDecode(M.bkEncode([head,head])),/directory/);
  const extra=M.bkEncode([head]);
  extra[5]=0;
  new DataView(extra.buffer).setUint32(extra.length-4,M.bkCrc32(extra.slice(0,-4)),true);
  assert.throws(()=>M.bkDecode(extra),/directory/);
  assert.equal(prepare([record(33,new Uint8Array(16))]).plan.length,1);
  assert.throws(()=>prepare([head]),/tail/);
  assert.throws(()=>prepare([tail]),/head/);
  assert.throws(()=>prepare([record(1)]),/Unsupported/);
  assert.throws(()=>M.bkRestorePlan([head,tail],()=>false),/Invalid record/);
  const current=new Map([[30,head.data]]);
  const {plan}=M.bkRestorePlan([head,tail],valid,current);
  assert.deepEqual(plan.map(o=>o.id),[32,30]);
  assert.deepEqual(plan.map(o=>o.data[14]),[1,1]);
  assert.equal(head.data[14]+tail.data[14],0);
  tail.data[10]++;
  assert.throws(()=>prepare([tail,head]),/mismatched/);
  assert.equal(M.bkParseAck([240,125,80,68,30,0,0,0]),null);
  check("Restore preflight, JAM pairing and safe write order",true);
}
console.log(bad ? "web backup: FAILED" : "web backup: ok");
process.exit(bad ? 1 : 0);
