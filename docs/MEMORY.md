# ROCK-1 memory and stability checks

## System Health

Hold **HOME** to open Settings, then turn **SELECT** one step left. The clock shows uptime. **CPU** and **PEAK** show the current and highest sampled CPU gauge since boot. **LATE** counts late renders. **XRUN** counts audio overruns. **CRASH** can include a previous warm restart. **MAIN** and **IRQ** show the minimum stack space left in bytes. The page reads the stack markers only while visible and writes nothing to flash.

During playback, a CPU reading of at least 88% for one second limits normal screen updates to at most 20 per second. Input and recording continue. Drawing returns to normal after three seconds below 83% or when playback stops. **SHED** shows the effect reduction level. The parked-worker build normally runs at 1. Repeated late renders or an xrun can raise the level. Recovery proceeds one step at a time after at least 20 calm seconds.

## Smart DJ endurance test

The maintainer ran Smart DJ continuously for over eight hours on a physical M-VAVE FM-1 with the v0.9.8-BLE candidate (text CRC `0x97BE8F8A`). USB diagnostics began after playback had passed eight hours. Uptime advanced from 8:00:43 to 8:02:19. The device reported zero boot failures, zero crashes, zero audio buffer overruns (XRUN) and no retained exception. The main and IRQ stacks had at least 19,992 and 5,292 bytes free, respectively.

The final 60.36-second sample covered the transition from **Rust Belt** to **Violet Snow**. Across 242 samples there were 13 late renders, no resets and no missing reports. CPU peaked at 85% during this window. Effect reduction briefly reached level 2 and returned to level 1 in a follow-up check. The cumulative LATE counter reached 2,086. These end-of-run measurements cannot establish the overnight CPU peak or rule out every audible glitch.

BLE was searching at inspection. The counters showed 52 connections and 52 losses with no incoming MIDI events. This test measures Smart DJ playback, not sustained wireless keyboard performance.

## Hardware build margins · v0.9.8

The build checks each region independently before packaging. These are static linker margins. Monitor the stack and audio counters separately during playback.

| Region | Used (bytes) | Free | Minimum free |
|---|---:|---:|---:|
| App image | 550272 | 31292 | 16384 |
| RAM | 95052 | 3252 | 2048 |
| POOL | 329604 | 14460 | 8192 |
| RAMTEXT | 22368 | 2208 | 1024 |
| NOINIT | 15072 | 624 | 512 |

## Diagnosing audio dropouts on the FM-1

With the diagnostic build, leave the unit powered after an automatic restart. Connect USB and run these commands before another power cycle.

```sh
python tools/fm1log.py --port FM-1 --fault
python tools/fm1log.py --port FM-1 --worker
python tools/fm1log.py --port FM-1 --duration 60 --quiet --out telemetry/jam.csv
```

The fault report can retain an earlier image's exception across a warm restart. Use the symbol table for the image that was running when the exception occurred. The worker report is for this boot. A successful worker start has ready 1 and a rising job count. A retired worker may show ready 1, barred 1 and no further jobs. Check the worker before power cycling. A power cycle clears the retained fault and allows a fresh worker start.

Two hardware captures on different diagnostic builds reported CPU1 exceptions at 0x0204D014 and 0x0204D008 during the first reverb job, even with playback stopped. Both boot text checksums matched their build artifacts. A worker fault can leave the main loop running with no increase in the main crash count. Relocating the DSP code and delaying the scan did not resolve the failure. The relocated build reported the same reverb instruction offset after 210 jobs. Skipping radio startup allowed the worker to run for over 10,000 jobs. The hardware cause remains unconfirmed.

### Automatic BLE stability build

The FM-1 starts scanning after 2 seconds with a 10 ms window every 40 ms. When the radio initializes, CPU1 stays parked for this boot, even when no keyboard is connected. Expect core2 2, ready 0, barred 0, no jobs and load-shedding level 1. This is distinct from a fault with barred 1. Normal dual-core diagnostics apply only when the radio does not initialize. A reset during calibration skips Bluetooth on the recovery boot.

The FM-1, emulator and Song Manager now share four compact reverb profiles. The reference DSP build retains the original algorithms. At level 2 or higher on the parked-worker path, the wet return is muted to preserve the dry signal. The Intro update tested on the FM-1 (text CRC 0x1CCBEA5A) uses 549,136 image bytes and 95,036 bytes of static RAM. The remaining margins are 3,268 RAM bytes and 14,460 POOL bytes.

The Intro update leaves 32,428 image bytes free. Compared with the previous four-profile build, it adds 3,984 image bytes without increasing static RAM or POOL use.

The following observations predate the four reverb profiles.

A cold start followed by PLAY and ARP with a BLE keyboard produced 2,017 received MIDI events and no link losses by 166 seconds of uptime. Two observed playback windows (24 and 90 seconds) on one song showed five late blocks, no audio buffer overruns, no resets and no recorded crashes. The longest render took 11.910 ms against an 11.609 ms budget. Peak CPU load was 81%. See the later Smart DJ run above for multi-song playback. Repeated cold starts remain a separate check.

## JAM SCALE build · 0.9.8-BLE

The new keyboard layout uses 547,632 of 581,564 image bytes (33,932 free). Static RAM and POOL use are unchanged from the practice build below.

## Practice build · 0.9.8-BLE

The practice build uses 546,864 of 581,564 image bytes (34,700 free) and 95,068 of 98,304 RAM bytes (3,236 free). POOL has 6,268 bytes free, RAMTEXT 2,208 and NOINIT 624. These are build figures. Stack and audio timing under sustained load still need hardware measurement.

The normal build omits the optional BLE trace rings. Boot-time voice loading shares the visualizer workspace. FM voice import staging uses BSS instead of POOL. The persistent song and JAM formats are unchanged.

## Earlier count-in build · 0.9.8-BLE

The FM-1 build tested with the hi-hat count-in uses 546,520 of 581,564 image bytes (35,044 free) and 97,740 of 98,304 RAM bytes (564 free). POOL has 4,220 bytes free, RAMTEXT 2,208 and NOINIT 624. These are linker figures, not measurements of runtime stack use.

Host tests checked the saved K3 sound choice, the open hit on beat four of each bar in 4/4, cancellation, FULL restarts and external MIDI starts.

## Hardware preview 0.9.8-VAR

The tested FM-1 build uses 493,100 of 581,564 image bytes, leaving 88,464. RAM uses 91,772 of 98,304 bytes, leaving 6,532. POOL has 7,676 bytes free, RAMTEXT 2,240 and NOINIT 672.

Personal song banks still fit in 3,833 bytes each. A tagged personal record uses spare parameter bits for 12 bytes of key shifts and 46 bytes of unique progressions. Untagged songs retain their original layout. Use matching firmware and Song Manager when editing or restoring these songs.

The rebooted FM-1_821 reported USB capability 6. All 12 populated backup objects matched byte for byte. Host tests covered independent Verse progressions, consecutive Choruses with local modulation, return to the base key, a linked JAM, reboot and cross-bank copies.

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

The tape and flanger rings moved to POOL. Tape keeps 512 samples per channel. The flanger uses 256 per channel for a sweep of 10–120 samples and interpolation. Its phase still wraps at 512 to preserve the original fractional arithmetic. The net static RAM saving is 2048 bytes. The current build reserves at least 8192 bytes of POOL headroom.

## Legacy track audit

- ACID level is forced to zero in `apply`. The hardware symbol table has no separate `acid_o` buffer or active acid renderer. The symbols named `acid.*`, `ac_*` and `en_acid_*` account for 108 bytes in this build. This is a name-based inventory, not a saving estimate. Keep the old bank fields and parameter IDs for validation and recall.
- PLUCK identifiers still route live VOX notes, pitch bend, mixing and the USB vocal stem. Removing the old track number would break these paths. The 69924-byte `pl_buf` provides delay storage shared by the compact profiles and the reference plate implementation.
- DX input, user patches and staging buffers serve SysEx and voice import. The 8228-byte visualizer and 1760-byte DJ planning scratch are feature costs. Avoid overlaying them with audio or storage buffers without proving their lifetimes do not overlap.

## Validation

Run `sh tests/run_stability.sh` to exercise all factory arrangements, JAM overflow, save and restart, CPU thresholds, rapid playing with maximum reverb and repeated song changes in the host simulator.

Build `tests/host/mod_delay_test.c` with each version of the engine using the same host compiler, `-DEN_HOST -ffp-contract=off`, and compare redirected PCM output. Pass an extra argument for the tape-only control. The test sweeps flanger depth between zero and maximum while tape stays on. Check rapid FX bypass and re-entry separately on hardware.

For an eight-hour session, connect USB, start Smart DJ and run the following from the repository root with mido and python-rtmidi available.

```sh
python tools/fm1log.py --port FM-1 --duration 28800 --quiet --out telemetry/soak.csv
```

The logger requests status only. It never starts playback. Keep the computer awake. Exercise count-ins, track skips, Jam, both effects together, save and recall, and USB audio. Ctrl-C ends early. Use a different output name for each run. A ten-second telemetry timeout ends the recording.

Review the CSV and adjacent `.summary.json`. Initial and final values are device counters. Counts show observed increases during the session. A late render need not drop audio. Investigate increasing late counts, xruns, crashes, missing frames, resets, budget overruns and stacks below 25 percent free. Zero observed stack use does not prove a stack can be removed. The report describes the captured workload only.
