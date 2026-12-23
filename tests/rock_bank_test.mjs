// SPDX-License-Identifier: GPL-3.0-only
// Link the emulator with --export=en_piece_g --export=en_piece_pats_g --export=en_piece_prog_g
// --export=en_genre_name --export=en_param_info --export=en_piece_mods_g as build/emu/test-bank.wasm.
import { readFileSync } from "node:fs";
import assert from "node:assert/strict";
const { instance } = await WebAssembly.instantiate(readFileSync("build/emu/test-bank.wasm"));
const e = instance.exports;
const mem = Buffer.from(e.memory.buffer);
const {names: {genres: names, pieces: titles}, params} = JSON.parse(readFileSync("build/params.json"));
const bass = params.find(p => p.t?.includes("Finger"));
assert.deepEqual(bass.t, ["Finger", "Flats", "Pick", "Hard Pick", "Muted", "Amp Grit", "Bridge", "Deep", "Fuzz", "Upright"]);
const tones = new Set();
const keys = params.find(p => p.t?.includes("Grand"));
const comp = params.find(p => p.n === "Comp");
assert.equal(new Set(keys.t).size, 24);
const keyboardSlots = new Set();
const scores = readFileSync("tools/gen_pats.py", "utf8").split('SCORES = """')[1]
  .split('"""')[0].trim().split(/\r?\n/).map(line => line.split(/\s+/));
assert.equal(new Set(scores.map(row => row.at(-1))).size, 22);
const drums = params.filter(p => p.t?.includes("Maple"));
assert.deepEqual(drums.map(p => p.n), ["Kick", "Snare", "Hats", "Tom"]);
assert.equal(new Set(drums[0].t).size, 22);
const base = e.web_store(0); // scratch space in the simulated flash before boot
const patterns = new Set();
assert.equal(new Set(names).size, 22);
assert.equal(titles.length, 22);
assert.equal(new Set(titles.flat().map(t => t.toUpperCase())).size, 220);
for (const bank of titles) {
  assert.equal(bank.length, 10);
  for (const title of bank) assert.match(title, /^[A-Za-z0-9 ]{1,14}$/);
}
for (let g = 0; g < 22; g++) {
  const ptr = e.en_genre_name(g);
  assert.equal(mem.toString("ascii", ptr, mem.indexOf(0, ptr)), names[g]);
  const pieces = new Set();
  for (let i = 0; i < 10; i++) {
    const id = names[g] + " " + (i+1);
    e.en_piece_g(g, i, base, base+512);
    const tone = mem.readInt16LE(base+2*bass.i);
    assert(bass.t[tone], id);
    tones.add(tone);
    const sound = mem.readInt16LE(base + 2*keys.i);
    assert.equal(scores[g][0], names[g]);
    assert.equal(sound, Number(scores[g][16+i%3]), id+" Keyboard");
    assert.equal(mem.readInt16LE(base + 2*comp.i), 0, id+" Auto");
    keyboardSlots.add(sound);
    for (const part of drums) assert.equal(mem.readInt16LE(base+2*part.i), g, id+" "+part.n);
    assert(mem.readUInt16LE(base+512) & 1, id);
    for (let p = 0; p < 256; p++) {
      const info = e.en_param_info(p);
      if (p && info === e.en_param_info(0)) break;
      const value = mem.readInt16LE(base+2*p);
      assert(value >= mem.readInt16LE(info+4) && value <= mem.readInt16LE(info+6), id+" param "+p+" = "+value);
    }
    e.en_piece_prog_g(g, i, base+520);
    assert.equal(mem[base+525] & 1, +(i < 8), id);
    e.en_piece_mods_g(g, i, base+540);
    e.en_piece_pats_g(g, i, base+640);
    const set = new Set();
    for (let p = 0; p < 6; p++) {
      const pos = base+640+p*12;
      assert(mem.readUInt16LE(pos) & 1, id);
      // A quiet intro can play its backbeat on the rim instead of the snare.
      assert(mem.readUInt16LE(pos+2) || (p === 0 && mem.readUInt16LE(pos+4)), id);
      assert.equal(mem.readUInt16LE(pos+6) & mem.readUInt16LE(pos+8), 0, id);
      const grid = mem.toString("hex", pos, pos+12);
      set.add(grid);
      patterns.add(grid);
    }
    assert.equal(set.size, 6, id);
    pieces.add([...set].join());
  }
  assert.equal(pieces.size, 10, names[g]);
}
console.log("220 pieces, 1320 patterns,", patterns.size, "distinct grids");

assert.equal(tones.size, 10);

assert.equal(keyboardSlots.size, 24);
