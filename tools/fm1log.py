#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""ROCK-1 telemetry logger: stream USB MIDI status frames to CSV and summarize a soak test.

    python tools/fm1log.py --list                 the MIDI ports
    python tools/fm1log.py                        log to telemetry/fm1_<time>.csv until Ctrl-C (and a live line)
    python tools/fm1log.py --port FM-1 --out x.csv
    python tools/fm1log.py --duration 28800 --quiet --out telemetry/soak.csv
    python tools/fm1log.py --ble                  read wireless JAM counters once
    python tools/fm1log.py --bench                time float / int / table / flash-versus-RAM loops on the chip (once; a glitch in the music)
    python tools/fm1log.py --selftest             the decoder, without a device

The device sends nothing until this program asks (F0 7D 50 46 01 F7, repeated every 3 s as a keep-alive);
ten seconds without one and it stops. Needs: pip install mido python-rtmidi
"""
import argparse
import csv
import json
import os
import struct
import sys
import time

PREFIX = [0x7D, 0x50, 0x46]
FIELDS = ["seq", "ms", "cpu", "cpu1", "core2", "xruns", "late", "max_us", "last_us", "nested", "shed", "playing",
          "stores", "store_us", "crashes", "renders", "ui_frames", "budget_us", "gap_us", "ui_us", "genre", "piece",
          "p_clear", "p_bassacid", "p_pluck", "w_pad", "p_merge", "p_drums", "p_echo", "w_rev", "p_master", "chunks", "isr_in", "isr_out", "batt",
          "stk_main", "stk_irq", "stk_c1u", "stk_c1s", "midi_last"]   # (the stacks' deepest, bytes: 0.16.5 on)


def pack7(data):
    acc = nb = 0
    out = []
    for b in data:
        acc |= b << nb
        nb += 8
        while nb >= 7:
            out.append(acc & 0x7F)
            acc >>= 7
            nb -= 7
    if nb:
        out.append(acc & 0x7F)
    return out


def unpack7(data):
    acc = nb = 0
    out = []
    for b in data:
        acc |= (b & 0x7F) << nb
        nb += 7
        if nb >= 8:
            out.append(acc & 0xFF)
            acc >>= 8
            nb -= 8
    return out


def decode(msg):
    """msg: the SysEx data bytes without F0/F7. Returns a dict, or None if it is not a status frame."""
    msg = list(msg)
    if msg[:3] != PREFIX:
        return None
    raw = unpack7(msg[3:])
    k = min(len(FIELDS), len(raw) // 4)          # (an older firmware sends fewer: the rest read 0)
    if k < 35:
        return None
    d = dict(zip(FIELDS, struct.unpack("<%dI" % k, bytes(raw[:4 * k]))))
    for f in FIELDS[k:]:
        d[f] = 0
    d["chorus"] = d["shed"] >> 8 & 1              # the pad's chorus on the first core (the firmware balances it)
    d["bass"] = d["shed"] >> 9 & 1                # the drone and the acid on the other core
    d["shed"] &= 0xFF
    return d


BENCH_NAMES = ["float mul-add x10 (flash code)", "float mul-add x10 (RAM code)", "float divide x4", "float<->int x4",
               "table lerp (flash table)", "table lerp (RAM table)", "rational soft clip (1 divide)", "integer chain x4", "RAM copy+sum (per word)"]


EXTRA = ["pk_clear", "pk_bassacid", "pk_pluck", "pk_w_pad", "pk_merge", "pk_drums", "pk_echo", "pk_w_rev", "pk_master", "pk_total", "pk_info",
         "h_lt5", "h_5", "h_6", "h_7", "h_8", "h_9", "h_10", "h_11", "h_ge12",
         "pkr_us", "pkr_stages", "pkr_chunks", "pkr_isr", "pkr_nested", "pkr_where", "pkr_waits",
         "sm_clear", "sm_bassacid", "sm_pluck", "sm_w_pad", "sm_merge", "sm_drums", "sm_echo", "sm_w_rev", "sm_master", "sm_n", "sm_frames",
         "taps0123", "taps45_drops"]   # (0.16.6: the drums tapped from MIDI, a byte each, kick first; the TRS bytes lost)


DIAG_PIECES = ["bass", "acid", "cm", "fm", "dj", "noise", "padmix", "side", "drums", "bassmix", "echoes", "fxm", "dyn", "clip"]
DIAG = ["d_" + p for p in DIAG_PIECES] + ["ds_" + p for p in DIAG_PIECES] + ["hc_lt64", "hc_lt128", "hc_lt256", "hc_256", "r_drain", "r_control", "r_pulse", "r_hits"]


def decode_diag(msg):
    """the third frame (0.14.3 on, F0 7D 50 5B): fourteen pieces inside the stages (us, all chunks: d_*, the chunks shorter than 256 frames again:
    ds_*), the chunk sizes (counts), and the work between chunks (us: drain, control, the clock pulse, the hits that waited)"""
    msg = list(msg)
    if msg[:3] != [0x7D, 0x50, 0x5B]:
        return None
    raw = unpack7(msg[3:])
    n = min(len(DIAG), len(raw) // 4)
    if n < 36:
        return None
    return dict(zip(DIAG, struct.unpack("<%dI" % n, bytes(raw[:4 * n]))))


def decode_extra(msg):
    """the second frame: the slowest chunk of the window (its stages in us, its total, its info: step 0-3, size 4-11, tick at start 12, the drone and
    acid on core 2 13, the chorus on core 1 14, shed 15-16, section 17-18), how many renders took <5, 5-6 ... 11-12, >=12 ms, and (0.14.1 on) the
    slowest half dissected: its us, the sum of its chunks' stages, its chunks, the timer interrupt's us inside it and those ticks, its step | the
    main loop's place << 8 (0 between, 1 the UI frame, 2 the USB services) | the half << 12, and its waits for the other core (us); and (0.14.3 on)
    the stages of the chunks shorter than 256 frames (us), how many there were and their frames, so that with the totals each stage's fixed
    cost a chunk can be solved (fm1sum.py). Older firmware sends 20 or 27 words: the rest read 0."""
    msg = list(msg)
    if msg[:3] != [0x7D, 0x50, 0x5A]:
        return None
    raw = unpack7(msg[3:])
    n = min(len(EXTRA), len(raw) // 4)
    if n < 20:
        return None
    d = dict(zip(EXTRA, struct.unpack("<%dI" % n, bytes(raw[:4 * n]))))
    for k in EXTRA[n:]:
        d[k] = 0
    return d


def decode_bench(msg):
    msg = list(msg)
    if msg[:3] != [0x7D, 0x50, 0x47]:
        return None
    raw = unpack7(msg[3:])
    if len(raw) < 64:
        return None
    return struct.unpack("<16I", bytes(raw[:64]))


def show_bench(w):
    bn, tpu = w[0], w[1]
    print("bench: %d turns each, %d ticks per us" % (bn, tpu))
    base = w[9] / bn
    for k, name in enumerate(BENCH_NAMES):
        n = bn if k < 8 else (bn // 64) * 256
        per = w[2 + k] / n
        print("  %-34s %8.2f ticks/turn = %7.1f ns  (%.2fx the int chain)" % (name, per, per / tpu * 1000, per / base))
    if w[3]:
        print("  RAM code runs the float loop in %.0f%% of flash code's time" % (100.0 * w[3] / w[2]))
    if w[7]:
        print("  RAM table is read in %.0f%% of the flash table's time" % (100.0 * w[7] / w[6]))
    print("  cache 0x1EEE008 %08X  0x1EEE00C %08X  0x1EEE010 %08X   PLL 0x16A00 %08X  0x10008 %08X" % tuple(w[11:16]))


def selftest():
    w = list(range(1, len(FIELDS) + 1))
    msg = PREFIX + pack7(struct.pack("<%dI" % len(w), *w))
    d = decode(msg)
    assert d and d.pop("chorus") == 0 and d.pop("bass") == 0 and [d[k] for k in FIELDS] == w, d
    assert decode([0x00, 0x59, 0x11]) is None
    w = list(range(1, 36))                        # a firmware before 0.16.5: no stack words, they read 0
    d = decode(PREFIX + pack7(struct.pack("<35I", *w)))
    assert d and d["batt"] == 35 and d["stk_main"] == 0 and d["stk_c1s"] == 0, d
    wb =[1500, 240] + [3000 + 100 * k for k in range(9)]
    wb = wb + [7] * 5
    assert decode_bench(PREFIX[:2] + [0x47] + pack7(struct.pack("<16I", *wb))) == tuple(wb)
    we = list(range(1, 21))                       # an older firmware's 20 words: the rest read 0
    ex = decode_extra(PREFIX[:2] + [0x5A] + pack7(struct.pack("<20I", *we)))
    assert ex and [ex[k] for k in EXTRA] == we + [0] * (len(EXTRA) - 20), ex
    we = list(range(1, len(EXTRA) + 1))
    ex = decode_extra(PREFIX[:2] + [0x5A] + pack7(struct.pack("<%dI" % len(we), *we)))
    assert ex and [ex[k] for k in EXTRA] == we, ex
    wd = list(range(1, len(DIAG) + 1))
    dg = decode_diag(PREFIX[:2] + [0x5B] + pack7(struct.pack("<%dI" % len(wd), *wd)))
    assert dg and [dg[k] for k in DIAG] == wd, dg
    print("selftest ok:", len(msg) + 2, "bytes a frame")


STACKS = {"stk_main": 0x5f00, "stk_irq": 0x1f00, "stk_c1u": 4096, "stk_c1s": 4096}


class Soak:
    """Bounded memory regardless of how long the FM-1 runs."""
    def __init__(self):
        self.peak = dict.fromkeys((*STACKS, "cpu", "cpu1", "max_us", "gap_us", "ui_us"), 0)
        self.count = dict.fromkeys(("samples", "playing", "xruns", "late", "crashes",
                                    "over_budget", "seq_gaps", "resets", "shed_frames"), 0)
        self.last = None
        self.initial = {}
        self.pieces = set()

    def observe(self, d):
        c, prev = self.count, self.last
        if prev is None:
            self.initial = {k: d[k] for k in ("xruns", "late", "crashes")}
        c["samples"] += 1
        if d["playing"]:
            c["playing"] += 1
            self.pieces.add((d["genre"], d["piece"]))
        c["over_budget"] += d["max_us"] > d["budget_us"]
        c["shed_frames"] += bool(d["shed"])
        for k in self.peak:
            self.peak[k] = max(self.peak[k], d[k])
        if prev:
            if (d["ms"] - prev["ms"]) % (1 << 32) > 0x7fffffff:
                c["resets"] += 1
            if d["seq"] != (prev["seq"] + 1) % (1 << 32):
                c["seq_gaps"] += 1
            for k in ("xruns", "late", "crashes"):
                c[k] += max(0, d[k] - prev[k])
        self.last = d

    def report(self, elapsed, stopped):
        free = {k: size - self.peak[k] for k, size in STACKS.items()}
        warnings = [k for k in ("xruns", "crashes", "resets", "seq_gaps", "over_budget",
                                "late", "shed_frames") if self.count[k]]
        warnings += [k for k in free if free[k] < STACKS[k] // 4]
        if not self.count["playing"]:
            warnings.append("no playback observed")
        if stopped != "duration":
            warnings.append(stopped)
        return dict(seconds=round(elapsed, 2), stop=stopped, counts=self.count,
                    initial=self.initial, final={k: self.last[k] for k in self.initial},
                    unique_playing_slots=len(self.pieces), peaks=self.peak,
                    stack_free_bytes=free if self.last else None, warnings=warnings)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--port", default="")
    ap.add_argument("--out", default="")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--worker", action="store_true", help="read worker fault, job counters and boot image CRC")
    ap.add_argument("--fault", action="store_true", help="read the retained exception and current boot status")
    ap.add_argument("--ble", action="store_true", help="read BLE MIDI status once")
    ap.add_argument("--bench", action="store_true")
    ap.add_argument("--duration", type=int, default=0, help="seconds to log (default until Ctrl-C)")
    ap.add_argument("--quiet", action="store_true", help="suppress per-frame console output")
    a = ap.parse_args()
    if a.duration < 0:
        ap.error("duration must be non-negative")
    if a.selftest:
        return selftest()
    import mido
    if a.list:
        print("in :", mido.get_input_names())
        print("out:", mido.get_output_names())
        return
    ins, outs = mido.get_input_names(), mido.get_output_names()
    key = a.port.lower()
    pick = lambda names: next((n for n in names if (key and key in n.lower()) or (not key and any(s in n.lower() for s in ("fm-1", "fm1", "perf", "m-vave", "mvave")))), None)
    pin, pout = pick(ins), pick(outs)
    if not pin or not pout:
        sys.exit("no FM-1 MIDI port found (ports: in %s, out %s). Use --port NAME." % (ins, outs))
    out = a.out or os.path.join("telemetry", time.strftime("fm1_%Y%m%d_%H%M%S.csv"))
    if a.ble or a.fault or a.worker:
        with mido.open_input(pin) as fin, mido.open_output(pout) as fout:
            fout.send(mido.Message("sysex", data=PREFIX + [5 if a.worker else 4 if a.fault else 3]))
            deadline = time.monotonic() + 3
            while time.monotonic() < deadline:
                msg = fin.poll()
                if msg is None:
                    time.sleep(.01)
                    continue
                if msg.type != "sysex" or list(msg.data[:3]) != [125, 80, 75 if a.worker else 74 if a.fault else 73]:
                    continue
                raw = bytes(unpack7(msg.data[3:]))
                if len(raw) != 64:
                    continue
                w = struct.unpack("<16I", raw)
                if a.worker:
                    print(f"Uptime {w[0]} ms  text CRC 0x{w[1]:08X}  faults {w[2]}  CPU {w[3]}")
                    print(f"DBG 0x{w[4]:08X} EMU 0x{w[5]:08X} PC 0x{w[6]:08X} RETS 0x{w[7]:08X}")
                    print(f"Jobs {w[8]}  timeouts {w[9]}  rejected {w[10]}  misread {w[11]}  barred {w[12]}  ready {w[13]}  max job/wait ticks {w[14]}/{w[15]}")
                    return
                if a.fault:
                    status = w[15]
                    print(f"Uptime {w[0]} ms  view {status & 255}  BLE initialized {(status >> 8) & 255}  core2 {(status >> 16) & 255}  boot failures {status >> 24}")
                    if w[1]:
                        print(f"Retained fault #{w[1]} at {w[10]} ms, vector {w[2]} (may predate this boot or image)")
                        print(" ".join(f"{key}=0x{value:08X}" for key, value in zip(("pc","rets","emu","dbg","sp","psr","icfg","etm0","etm1","etm2","etm3"), w[3:10]+w[11:15])))
                    else:
                        print("No retained exception")
                    return
                state = ("searching", "connecting", "setup", "ready")[w[2]] if w[1] and w[2]<4 else "off"
                print(f"BLE {state}  uptime {w[0]/1000:.1f}s  reports {w[4]}  attempts {w[7]}  setup timeouts {w[8]}")
                print(f"Links {w[12]}  losses {w[13]}  MIDI events {w[10]}  subscription read pending {w[11]}")
                if state == "ready":
                    print(f"Interval {(w[15]&65535)*1.25:g} ms  link event {w[15]>>16}")
                if w[9]:
                    print(f"Last failure {w[9]&255} code 0x{w[9]>>8:02X}")
                if w[13]:
                    print(f"Last loss {w[14]&255} code 0x{w[14]>>8:02X}  last RX {w[5]} ms into link  event {w[6]}")
                return
        sys.exit("No diagnostics reply. Check the firmware and USB MIDI port.")
    print("in:", pin, "| out:", pout, "| csv:", out)
    if a.bench:
        fin, fout = mido.open_input(pin), mido.open_output(pout)
        fout.send(mido.Message("sysex", data=PREFIX + [0x02]))
        t_end = time.time() + 5
        while time.time() < t_end:
            for m in fin.iter_pending():
                if m.type == "sysex":
                    w = decode_bench(m.data)
                    if w:
                        return show_bench(w)
            time.sleep(0.02)
        sys.exit("no answer (is it the build with the bench?)")
    os.makedirs(os.path.dirname(out) or ".", exist_ok=True)
    fin, fout = mido.open_input(pin), mido.open_output(pout)
    arm = mido.Message("sysex", data=PREFIX + [0x01])
    last_arm = 0.0
    prev = None
    extra = {}
    soak = Soak()
    t0 = last_frame = time.monotonic()
    stopped = "interrupted"
    with open(out, "w", newline="") as f:
        cw = csv.writer(f)
        cw.writerow(["t"] + FIELDS + ["chorus", "bass"] + EXTRA + DIAG + ["event"])
        diag = {}
        try:
            while True:
                now = time.monotonic()
                if now - last_frame > 10:
                    stopped = "telemetry timeout"
                    break
                if a.duration and now - t0 >= a.duration:
                    stopped = "duration"
                    break
                if not last_arm or now - last_arm > 3.0:
                    fout.send(arm)
                    last_arm = now
                for m in fin.iter_pending():
                    if m.type != "sysex":
                        continue
                    d = decode(m.data)
                    if not d:
                        ex = decode_extra(m.data)
                        if ex:
                            extra = ex
                        else:
                            dg = decode_diag(m.data)
                            if dg:
                                diag = dg
                        continue
                    last_frame = now
                    soak.observe(d)
                    ev = []
                    if prev:
                        if d["xruns"] > prev["xruns"]:
                            ev.append("XRUN+%d" % (d["xruns"] - prev["xruns"]))      # a half that was never rendered: its buffer played again
                        if d["late"] > prev["late"]:
                            ev.append("LATE+%d" % (d["late"] - prev["late"]))        # a render that ran past its half (the next one started at once)
                        if d["stores"] > prev["stores"]:
                            ev.append("FLASH(%dus)" % d["store_us"])
                        if d["seq"] != prev["seq"] + 1:
                            ev.append("LOST%d" % (d["seq"] - prev["seq"] - 1))
                        if d["shed"] != prev["shed"]:
                            ev.append("SHED%d" % d["shed"])
                        if d["crashes"] != prev["crashes"]:
                            ev.append("CRASH")
                    if d["max_us"] > d["budget_us"]:
                        ev.append("OVER")
                    if d["gap_us"] > 20000:
                        ev.append("GAP%dms" % (d["gap_us"] // 1000))
                    prev = d
                    cw.writerow(["%.2f" % (now - t0)] + [d[k] for k in FIELDS] + [d["chorus"], d["bass"]] + [extra.get(k, 0) for k in EXTRA] +
                                [diag.get(k, 0) for k in DIAG] + [" ".join(ev)])
                    extra = {}
                    diag = {}
                    f.flush()
                    if a.quiet:
                        continue
                    print("\r%6.1fs cpu %3d%% c1 %3d%% xr %-4d max %5.1fms/%.1f gap %5.1fms ui %5.1fms shed %d %s        " % (
                        now - t0, d["cpu"], d["cpu1"], d["xruns"], d["max_us"] / 1000, d["budget_us"] / 1000,
                        d["gap_us"] / 1000, d["ui_us"] / 1000, d["shed"], " ".join(ev)), end="", flush=True)
                time.sleep(0.01)
        except KeyboardInterrupt:
            pass
        finally:
            try:
                fout.send(mido.Message("sysex", data=PREFIX + [0x00]))
            except Exception:
                pass
            fin.close()
            fout.close()
            report = soak.report(time.monotonic() - t0, stopped)
            summary = os.path.splitext(out)[0] + ".summary.json"
            with open(summary, "w", encoding="utf8") as fp:
                json.dump(report, fp, indent=2)
            print("\nsummary:", summary, report)
    print("\nwritten:", out)
    if not soak.last or stopped == "telemetry timeout":
        sys.exit(2)


if __name__ == "__main__":
    main()
