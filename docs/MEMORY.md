# ROCK-1 memory and stability checks

## Release 0.9.7

The maintainer tested v0.9.7-frets on a physical M-VAVE FM-1, including a Smart DJ session of over eight hours. The release uses the same firmware source with the final version label.

| Region | Used (bytes) | Free (bytes) |
| --- | ---: | ---: |
| Image | 484392 | 97172 |
| RAM | 91432 | 6872 |
| POOL | 336036 | 8028 |
| RAMTEXT | 22336 | 2240 |
| NOINIT | 15024 | 672 |

At about 9 h 19 min of uptime the device reported zero audio overruns, late blocks or crashes. A four-minute observation near the end included a song change. Peak render time was 10.166 ms against an 11.609 ms budget. UI updates occasionally took up to 114 ms near flash writes. Only the final observation window was logged.

## FM-1 test build 0.9.7-frets

The maintainer completed hardware testing on an M-VAVE FM-1. The five-fret build uses 48 more bytes of RAM than 0.9.7-sync. The PC playback engines and printable charts run on the computer.

| Region | Used (bytes) | Free (bytes) |
|---|---:|---:|
| App image | 484400 | 97164 |
| RAM | 91432 | 6872 |
| POOL | 336036 | 8028 |
| RAMTEXT | 22336 | 2240 |
| NOINIT | 15024 | 672 |

## FM-1 test build 0.9.7-sync

| Region | Used (bytes) | Free (bytes) |
|---|---:|---:|
| App image | 481536 | 100028 |
| RAM | 91384 | 6920 |
| POOL | 336036 | 8028 |
| RAMTEXT | 22336 | 2240 |
| NOINIT | 15024 | 672 |

Object 36 occupies 0xD9000–0xDAFFF. The 3,100-byte title bank covers 220 pieces and 18 personal copies. Live sync writes this bank and refreshes the in-memory titles after the flash commit. Full restore retains the restart and write lock.

## FM-1 test build 0.9.7-jam

| Region | Used (bytes) | Free (bytes) |
|---|---:|---:|
| App image | 478188 | 103376 |
| RAM | 88232 | 10072 |
| POOL | 336036 | 8028 |
| RAMTEXT | 22336 | 2240 |
| NOINIT | 15024 | 672 |

The working take uses two 3,516-byte pages in POOL. Flash objects 30–35 occupy 0xCD000 through 0xD8FFF. Each slot has one head and two alternating tails. For takes over 700 notes the new tail is written before the head commits. A failed write leaves the previous take available.

## FM-1 test build 0.9.7-MEM

The hardware build prints usage in bytes against v0.9.6 and the previous successful build in the same build directory. Keep `build/memory.json` between builds for the latter comparison. RAMTEXT includes the second core's stacks and real-time buffers. NOINIT contains storage that survives startup. These regions have separate linker limits.

| Region | v0.9.6 | Test build | Free in test build |
|---|---:|---:|---:|
| App image | 472024 | 472156 | 109408 |
| RAM | 95556 | 87364 | 10940 |
| POOL | 322860 | 329004 | 15060 |
| RAMTEXT | 22336 | 22336 | 2240 |
| NOINIT | 15024 | 15024 | 672 |

The tape and flanger rings moved to POOL. Tape keeps 512 samples per channel. The flanger uses 256 per channel for a sweep of 10–120 samples and interpolation. Its phase still wraps at 512 to preserve the original fractional arithmetic. The net static RAM saving is 2048 bytes. Retain at least 4096 bytes of POOL headroom as required by the build.

## Legacy track audit

- ACID level is forced to zero in `apply`. The hardware symbol table has no separate `acid_o` buffer or active acid renderer. The symbols named `acid.*`, `ac_*` and `en_acid_*` account for 108 bytes in this build. This is a name-based inventory, not a saving estimate. Keep the old bank fields and parameter IDs for validation and recall.
- PLUCK identifiers still route live VOX notes, pitch bend, mixing and the USB vocal stem. Removing the old track number would break these paths. The 69924-byte `pl_buf` belongs to the plate reverb.
- DX input, user patches and staging buffers serve SysEx and voice import. The 8228-byte visualizer and 1760-byte DJ planning scratch are feature costs. Avoid overlaying them with audio or storage buffers without proving their lifetimes do not overlap.

## Validation

Build `tests/host/mod_delay_test.c` with each version of the engine using the same host compiler, `-DEN_HOST -ffp-contract=off`, and compare redirected PCM output. Pass an extra argument for the tape-only control. The test sweeps flanger depth between zero and maximum while tape stays on. Check rapid FX bypass and re-entry separately on hardware.

For an eight-hour session, connect USB, start Smart DJ and run the following from the repository root with mido and python-rtmidi available.

```sh
python tools/fm1log.py --port FM-1 --duration 28800 --quiet --out telemetry/soak.csv
```

The logger requests status only. It never starts playback. Keep the computer awake. Exercise count-ins, track skips, Jam, both effects together, save and recall, and USB audio. Ctrl-C ends early. Use a different output name for each run. A ten-second telemetry timeout ends the recording.

Review the CSV and adjacent `.summary.json`. Initial and final values are device counters. Counts show observed increases during the session. A late render need not drop audio. Investigate increasing late counts, xruns, crashes, missing frames, resets, budget overruns and stacks below 25 percent free. Zero observed stack use does not prove a stack can be removed. The report describes the captured workload only.
