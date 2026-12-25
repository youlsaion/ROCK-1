// SPDX-License-Identifier: GPL-3.0-only
// Run after web/emu/build_clang.sh. Exercise the front panel and audio callback.
import { readFileSync } from "node:fs";
import assert from "node:assert/strict";
const { instance } = await WebAssembly.instantiate(readFileSync("build/emu/amb.wasm"));
const e = instance.exports;
e.web_master(2800);
e.web_seed(37);
e.web_boot();
const left = new Float32Array(e.memory.buffer, e.web_out_l(), 1024);
const right = new Float32Array(e.memory.buffer, e.web_out_r(), 1024);
function render(blocks) {
  let sum = 0;
  for (let n = 0; n < blocks; n++) {
    e.web_render(1024);
    for (let j = 0; j < 1024; j++) sum += left[j] ** 2 + right[j] ** 2;
  }
  return Math.sqrt(sum / (blocks * 2048));
}
render(220);
assert.equal(e.web_genre(), 9, 'power-on selects PSYROCK');
assert.equal(render(8), 0, 'silent until PLAY');
e.web_buttons(1 << 10); // PLAY
render(4);
e.web_buttons(0);
render(130); // allow the count-in to finish
e.web_select_genre(0);
render(8);
const levels = [];
for (let g = 0; g < 22; g++) {
  if (g) {
    e.web_buttons(1 << 5); // hold GLO, turn PRESETS
    render(4);
    e.web_enc(2, 1);
    render(4);
    e.web_buttons(0);
  }
  render(80);
  assert.equal(e.web_genre(), g);
  const rms = render(128);
  assert(Number.isFinite(rms) && rms > 0.0001 && rms < 1, 'genre ' + g + ' rms ' + rms);
  levels.push(rms.toFixed(5));
}
assert(new Set(levels).size > 15);
console.log("22 banks rendered, stereo RMS range", Math.min(...levels), Math.max(...levels));

for (const g of [21, 0, 3, 8, 11, 19, 20]) {
  e.web_select_genre(g);
  render(8);
  assert.equal(e.web_genre(), g);
}
e.web_select_genre(22);
assert.equal(e.web_genre(), 20);
