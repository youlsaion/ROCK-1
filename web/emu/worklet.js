// SPDX-License-Identifier: GPL-3.0-only
// AMB-1 in an AudioWorklet: amb.wasm is the whole FM-1 app (web/emu/amb_web.c). Each render
// quantum asks it for 128 frames, which runs the device's clock forward; between quanta the page's
// input goes in and, about 30 times a second, the screen, the lights and any saved objects go out.

const clock = globalThis.performance ? () => globalThis.performance.now() : () => Date.now();

class Amb extends AudioWorkletProcessor {
  constructor() {
    super();
    this.ex = null;
    this.input = null;
    this.sentBlits = -1;
    this.sentWrites = -1;
    this.lastFrame = 0;
    this.busy = 0;
    this.frames = 0;
    this.port.onmessage = (e) => this.onMessage(e.data);
  }

  async onMessage(m) {
    if (m.type === "load") {
      const now = () => BigInt(Math.round(currentTime * 1e9));
      const wasi = {
        clock_time_get: (id, prec, out) => {
          new DataView(this.mem.buffer).setBigUint64(out, now(), true);
          return 0;
        },
        fd_write: (fd, iov, n, out) => { new DataView(this.mem.buffer).setUint32(out, 0, true); return 0; },
        proc_exit: () => {},
      };
      const stub = new Proxy(wasi, { get: (t, k) => (k in t ? t[k] : () => 0) });
      const env = new Proxy({}, { get: () => () => 0 });
      const { instance } = await WebAssembly.instantiate(m.wasm, { wasi_snapshot_preview1: stub, env });
      this.ex = instance.exports;
      this.mem = this.ex.memory;
      if (this.ex._initialize) this.ex._initialize();
      const max = this.ex.web_store_max();
      for (const [obj, bytes] of Object.entries(m.store || {})) {
        if (!Number.isInteger(+obj) || +obj < 0 || +obj >= this.ex.web_nobj()) continue;
        const b = new Uint8Array(bytes);
        if (!b.length || b.length > max) continue;
        new Uint8Array(this.mem.buffer, this.ex.web_store(+obj), b.length).set(b);
        this.ex.web_store_set_len(+obj, b.length);
      }
      this.sentWrites = this.ex.web_store_writes();
      this.ex.web_master(m.master ?? 2800);
      if (this.ex.web_seed) this.ex.web_seed(m.seed >>> 0);   // a different start each time
      this.ex.web_boot();
      const genres = [];
      for (let g = 0; ; g++) {
        const ptr = this.ex.web_genre_name(g);
        if (!ptr) break;
        const bytes = new Uint8Array(this.mem.buffer, ptr, 8);
        genres.push(String.fromCharCode(...bytes.subarray(0, bytes.indexOf(0))));
      }
      this.port.postMessage({ type: "ready", genres });
    } else if (!this.ex) {
      return;
    } else if (m.type === "midi") {
      this.ex.web_midi(m.packet >>> 0);
    } else if (m.type === "song") {
      const ex = this.ex, b = m.song;
      const p = new Uint8Array(this.mem.buffer, ex.web_buffer(), ex.web_store_max());
      p.fill(0);
      p.set(b.title, 3);
      if (b.record.length !== ex.web_record_size()) {
        this.port.postMessage({type:"imported", slot:-2});
        return;
      }
      p.set(b.record, 24);
      let at = 24 + b.record.length;
      for (const [values,bits] of [[b.chart,6],[b.lengths,3]]) {
        values.forEach((v,i) => {
          const j = at + ((bits*i)>>3), x = v << ((bits*i)%8);
          p[j] |= x;
          p[j+1] |= x>>8;
        });
        at += values.length * bits / 8;
      }
      const slot = ex.web_import(b.schema);
      if (slot > 0) this.publish();
      this.port.postMessage({type:"imported", slot});
    } else if (m.type === "validate") {
      const ex = this.ex;
      const p = new Uint8Array(this.mem.buffer, ex.web_buffer(), ex.web_store_max());
      const valid = m.items.every(({id,data}) => {
        if (!data.length || data.length > p.length) return false;
        p.fill(0);
        p.set(data);
        return !!ex.web_valid(id,data.length);
      });
      this.port.postMessage({type:"validated",valid,busy:!!ex.web_busy()});
    } else if (m.type === "snapshot") {
      this.sentWrites = -1;
      this.publish();
      this.port.postMessage({type:"snapshot",busy:!!this.ex.web_busy()});
    } else if (m.type === "foot") {
      this.ex.web_foot_cc(m.channel, m.cc, m.value);
    } else if (m.type === "buttons") {
      this.ex.web_buttons(m.mask >>> 0);
    } else if (m.type === "genre") {
      this.ex.web_select_genre(m.index);
    } else if (m.type === "keys") {
      this.ex.web_keys(m.mask >>> 0);
    } else if (m.type === "enc") {
      this.ex.web_enc(m.role, m.n | 0);
    } else if (m.type === "master") {
      this.ex.web_master(m.value | 0);
    }
  }

  publish() {
    const ex = this.ex;
    const blits = ex.web_blits();
    const msg = { type: "frame", genre: ex.web_genre(), songID: ex.web_song_id(), jam: !!ex.web_jam(), buttons: ex.web_lit_buttons() >>> 0, keys: ex.web_lit_keys() >>> 0 };
    if (ex.web_bg) msg.bg = Array.from(new Float32Array(this.mem.buffer, ex.web_bg(), 12));   // for the stream view's background
    if (this.frames >= 44100) {                       // the share of real time spent running the device
      msg.load = Math.round(100 * this.busy / (this.frames / 44.1));
      this.busy = this.frames = 0;
    }
    const transfer = [];
    if (blits !== this.sentBlits) {
      this.sentBlits = blits;
      msg.fb = new Uint16Array(this.mem.buffer, ex.web_fb(), 240 * 240).slice();
      transfer.push(msg.fb.buffer);
    }
    const writes = ex.web_store_writes();
    if (writes !== this.sentWrites) {
      this.sentWrites = writes;
      msg.store = {};
      for (let o = 0; o < ex.web_nobj(); o++) {
        const n = ex.web_store_len(o);
        if (n > 0) msg.store[o] = new Uint8Array(this.mem.buffer, ex.web_store(o), n).slice();
      }
    }
    this.port.postMessage(msg, transfer);
  }

  process(inputs, outputs) {
    if (!this.ex) return true;
    const out = outputs[0];
    const n = out[0].length;
    const t0 = clock();
    this.ex.web_render(n);
    this.busy += clock() - t0;
    this.frames += n;
    out[0].set(new Float32Array(this.mem.buffer, this.ex.web_out_l(), n));
    if (out[1]) out[1].set(new Float32Array(this.mem.buffer, this.ex.web_out_r(), n));
    if (currentTime - this.lastFrame >= 1 / 30) {
      this.lastFrame = currentTime;
      this.publish();
    }
    return true;
  }
}

registerProcessor("amb", Amb);
