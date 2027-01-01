# ROCK-1 memory and stability checks

## 1.0.6 · Bluetooth Audio

| Area | Used (bytes) | Free | Minimum free |
|---|---:|---:|---:|
| Image | 553,372 | 28,192 | 16,384 |
| RAM | 95,616 | 2,688 | 2,048 |
| Pool | 335,128 | 8,936 | 8,192 |
| RAM text | 22,368 | 2,208 | 1,024 |
| No-init | 15,072 | 624 | 512 |

The FM-1 test candidate streamed 60 min 11 s of Smart DJ music. Mean audio rendering occupied 63.89% of the block budget, excluding foreground encoding, radio and UI. The highest block used 11,418 of 11,609 µs (SOUTH 01). Minimum free main and interrupt stacks were 19,356 and 5,220 bytes.

Of 419,722 local submissions, five intervals reached 30 ms, one reached 112 ms. Peak PCM occupancy was 3/8 and packet occupancy 20/56. No new XRUNs, late renders, local drops, reconnects or crashes were recorded. Some USB polls timed out. These are device counters, not receiver loss or an overnight test. The release app differs from the tested image only in the two version strings.

## 1.0.5 · Smart DJ history

Application CRC **0x38B80C61**. The ten-entry history uses fixed storage. Compared with 1.0.4, the image grew 3,372 bytes, RAM grew 16 bytes and POOL grew 4,392 bytes. History capture runs on the UI side after the audio thread starts a take. The flash format is unchanged.

| Region | Used bytes | Free bytes |
|---|---:|---:|
| Image | 541,352 | 40,212 |
| RAM | 89,552 | 8,752 |
| POOL | 330,344 | 13,720 |
| RAMTEXT | 22,368 | 2,208 |
| NOINIT | 15,072 | 624 |

All five regions meet the build thresholds. After installation, two USB reads from the FM-1 matched the application CRC at 13 and 15 seconds of uptime. Automated tests covered history wraparound, saved seeds, legacy recordings and two full 2,200-note slots. The maintainer completed a playing test on a physical FM-1. A second build produced the same firmware package. No overnight result is claimed for v1.0.5.

## 1.0.4 · Human Touch

Application CRC **0x8CDC3C0D**. The image grew from 534,680 to 537,980 bytes compared with the tested JAM2 build. Static allocations are unchanged in bytes (RAM 89,536, POOL 325,952, RAMTEXT 22,368, NOINIT 15,072). The application is 13,944 bytes smaller than 1.0.3.

Host stability and arrangement tests passed. Six complete arrangements from 94 to 182 BPM retained section boundaries and duration in Song Manager. Both JAM slots passed backup round trips at 1,400 notes in JAM1 and up to 2,200 notes in JAM2. Static sizes do not measure peak CPU load or long-run stability.

| Region | Used (bytes) | Free (bytes) |
|---|---:|---:|
| Image | 537,980 | 43,584 |
| RAM | 89,536 | 8,768 |
| POOL | 325,952 | 18,112 |
| RAMTEXT | 22,368 | 2,208 |
| NOINIT | 15,072 | 624 |

The maintainer completed a playing test on a physical FM-1 with the v1.0.4. USB readback matched the application CRC. The eight-hour Smart DJ result below belongs to v1.0.3.

All 220 factory drafts were compared with the preceding bass build. Only Humanize changed. Six arrangements saved with values of 0, 4, 14, 29, 54 and 100 reopened with the original values. The firmware image grew by 36 bytes for the new defaults. RAM and POOL allocations were unchanged.

## 1.0.3 · Faster navigation and Band Mix

Two independent local builds produced the same FM-1 package. Application CRC **0xC7BEAE0E**, USB identity **FM-1_821**. All static memory checks passed.

| Region | Used (bytes) | Free (bytes) | Free space change from 1.0.2 |
|---|---:|---:|---:|
| Image | 551,924 | 29,640 | +11,608 |
| RAM | 94,784 | 3,520 | +256 |
| POOL | 327,556 | 16,508 | 0 |
| RAMTEXT | 22,368 | 2,208 | 0 |
| NOINIT | 15,072 | 624 | 0 |

The host tests covered all 220 factory forms, SELECT and SEL + SELECT, Band Mix, the eight settings pages, the full-song DJ, set lists, JAM, saving and reboot. The maximum-reverb test generated 3,600 key events in 216 seconds. Recording stopped at 1,400 notes and playback continued. The loader test checked 0–100% progress, panel bounds and simulated SPI timeouts.

The maintainer ran Smart DJ continuously for **over eight hours** on a physical FM-1 running v1.0.3. At installation, the device reported FM-1_821 and text CRC `0xC7BEAE0E`, matching the release build. No end-of-run CPU, LATE or XRUN readings were captured. The 5 h 40 min playback session below belongs to v1.0.2.

## 1.0.2 · Better Band, Better Solos

The FM-1 reported text CRC **0xD0EBD411** after installation, matching the local application image. At the USB check about eight seconds after boot, the device reported zero faults. The maintainer tested the revised sound on the FM-1. The startup check covers only the first few seconds.

| Region | Used (bytes) | Free (bytes) |
|---|---:|---:|
| Application image | 563,532 | 18,032 |
| Static RAM | 95,040 | 3,264 |
| POOL | 327,556 | 16,508 |
| RAMTEXT | 22,368 | 2,208 |
| NOINIT | 15,072 | 624 |
| Compressed update loader | 17,577 | 2,423 |

The image clears the 16,384-byte free-space requirement by 1,648 bytes. Compared with the earlier cover build (0x364ACA3E), the image is 1,244 bytes smaller and static RAM grew by 16 bytes. The bass waveforms are computed at build time.

### Host playback checks

- A fixed-seed render of 220 factory songs covered 660 Choruses and 220 Solos through the final Chorus. The previous bass envelope never exceeded 15% at the onset of the 70,018 measured notes in those sections. This threshold measures envelope separation, not perceived loudness.
- Counting distinct sequences of bar and onset positions gave 191 Solo bass rhythms. The mean Solo level was 0.24 dB below the Chorus across 220 songs. Comparing the first piece of each style with the previous build (0x2ECEF6C9), mean Solo RMS rose by 1.04 dB. Backroad King rose by 1.14 dB.
- Audio stress, six meters, Solo looping and extension, custom forms, Smart DJ transitions, foot controls, song and JAM compatibility and installer checks passed.

Earlier guide tests covered 66 chord changes, cue timing, A–B returns, transposition, 220 backing links and SEL + ARP from Jam and Bass. The maintainer tested the earlier guitar build on hardware.

### Smart DJ endurance test on v1.0.2

Smart DJ played continuously for about **5 hours 40 minutes** on a physical FM-1 with zero recorded crashes and zero missed audio buffers (XRUNs). The maintainer timed the playback session. Device uptime reached 5 h 49 min 37 s, including time outside playback. This run ended before the eight-hour target. The application CRC matched the tested build. The FM-1 reported zero boot failures and no retained exception.

USB diagnostics covered the final 25 seconds of observation. All 102 reports showed playback active, with no resets or missing reports. CPU load averaged 67.5% and peaked at 75% in that window. The main and IRQ stacks had at least 19,880 and 5,420 bytes free respectively. Load protection stayed at level 1.

The cumulative LATE count stayed at 357. LATE indicates a render that continued into the next interval. XRUN counts a missed buffer. The first report included a 12.587 ms peak against an 11.609 ms budget. That peak could predate the observation window. Subsequent reports peaked at 10.818 ms. These readings do not establish peak CPU load over the full session.

## 1.0.1 release verification

The maintainer tested this release on a physical M-VAVE FM-1. The release rebuild matched the tested firmware byte for byte. The device reported text CRC 0xFF609475 and zero boot failures. All eight saved songs and every backed-up record matched after installation. No JAM takes were present on that unit during this upgrade.

A 15-second playback sample contained 60 reports, no crashes, resets, XRUNs or over-budget renders. CPU peaked at 71%. The LATE counter stayed at 2 and the load-shedding level stayed at 1, the same level seen before the upgrade. The eight-hour run below was on the 1.0 candidate.

| Region | Used (bytes) | Free (bytes) |
|---|---:|---:|
| Application image | 562,020 | 19,544 |
| Static RAM | 95,024 | 3,280 |
| POOL | 327,556 | 16,508 |
| RAMTEXT | 22,368 | 2,208 |
| NOINIT | 15,072 | 624 |
| Compressed update loader | 17,577 | 2,423 |

The 128 × 128 artwork uses a 32-color RGB565 palette and five bit planes. Startup reuses the graphics canvas. The update loader has a separate line buffer and stops drawing if SPI times out. The build checks for at least 512 spare bytes in the 20,000-byte loader budget. The image does not run in the audio loop.

Host tests covered 500 position changes, FOOT controls, A–B, section repeat, 60 piece changes, maximum reverb, 3,600 key events and both JAM slots. Simulated upgrades in both directions verified application bytes, protected regions and update records. The display test exercised 0–100% progress and injected SPI timeouts.

## Final 1.0.0 package

The package passed the static budget checks with 17,368 bytes free in the image, 3,284 in RAM, 16,508 in POOL, 2,208 in RAMTEXT and 624 in NOINIT. The RC5 hardware readings below belong to the candidate build.

## Smart DJ on the 1.0 release candidate

On December 28, 2026 the maintainer completed **over eight hours of continuous Smart DJ playback** on a physical M-VAVE FM-1 running optimized RC5 (text CRC `0xBB7246BA`). USB diagnostics started after eight hours with playback still running. Uptime advanced from 8:02:05 to 8:03:12. The device reported **zero crashes, zero XRUNs, zero boot failures** and no retained exception.

| Observation | Result |
|---|---|
| Final 65 seconds | 264 reports, all playing STONER 02 · Cactus Fuzz, no resets or missing reports |
| CPU during that window | 59–75%, mean 66.7% |
| Main / IRQ stack headroom | 19,984 / 5,204 bytes |
| LATE | 70 on first and last reports, up from 22 in an earlier post-install HOME check |
| Audio rendering | First report retained a 12.328 ms peak against an 11.609 ms budget. The next 263 reports peaked at 11.108 ms. |
| Bluetooth MIDI | Initialized, audio worker parked and load protection at level 1 throughout the sample, as at startup |

LATE counts a render that ran into the next interval. XRUN counts a missed audio buffer. The first peak accumulated since the previous diagnostic session. Its timing and the number of earlier overruns are unknown. These samples cannot establish the overnight CPU peak or rule out every audible glitch. The hardware test used RC5. The separately packaged 1.0.0 build has a different version string.

## RC5 optimization and baseline

The optimized FM-1 build reuses the keyboard mix buffers during filtering and writes chorus output directly to the delayed ring. Silent voices skip panning calculations. The protection logic now checks the first ten seconds of late renders before clearing the counter.

| Region | Free before (bytes) | Free now (bytes) | Required minimum (bytes) |
| --- | ---: | ---: | ---: |
| Image | 17,204 | 17,364 | 16,384 |
| RAM | 3,284 | 3,284 | 2,048 |
| POOL | 14,460 | 16,508 | 8,192 |
| RAMTEXT | 2,208 | 2,208 | 1,024 |
| NOINIT | 624 | 624 | 512 |

**Host tests.** Short stereo renders matched byte for byte across all 220 factory pieces before and after optimization. Tests covered protection and recovery, counter wrap, 3,600 JAM events at maximum reverb, a full 1,400-note slot, save and reboot, and 60 rapid piece changes. These tests do not measure FM-1 CPU usage.

**FM-1 baseline.** Before optimization, a 60-second sample spanning two pieces peaked at 81% CPU with three additional late renders, zero XRUNs and zero crashes. Main and IRQ stack margins were 20,228 and 5,500 bytes.

**Optimized FM-1 build.** Installed text CRC `0xBB7246BA` matched the package build. USB diagnostics showed no retained exception or boot failures. During six seconds on HOME, LATE stayed at 22 and XRUN and CRASH stayed at zero.

## Earlier candidate · v1.0.0-RC1

The device build passed the static budget checks. Free space is 27,192 bytes in the image, 3,252 in RAM, 14,460 in POOL, 2,208 in RAMTEXT and 624 in NOINIT. Static RAM use matches 0.9.9-LIVE. The host stress test passed 3,600 key events with maximum reverb and a full 1,400-note recorder, followed by save and reboot. These checks do not measure real-time CPU load on the FM-1. See [RC1 verification](RC1-CHECKS.md).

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

The original recorder used two 3,516-byte pages in POOL and alternating tail objects for takes longer than 700 notes.

## JAM2 development build after v1.0.3

| Region | Used (bytes) | Free (bytes) |
|---|---:|---:|
| Image | 534680 | 46884 |
| RAM | 89536 | 8768 |
| POOL | 325952 | 18112 |
| RAMTEXT | 22368 | 2208 |
| NOINIT | 15072 | 624 |

JAM2 uses three 3,688-byte pages in POOL (11,064 bytes total). The two recording slots still occupy flash objects 30–35 at 0xCD000 through 0xD8FFF. Each page holds up to 734 five-byte notes and a marker for the first start at or after tick 65,536. The recorder stops at 2,200 notes, tick 131,072 or the end of playback. Each tail is written to an inactive sector and verified before its head publishes the new generation. JAM1 banks retain their original layout on disk until the user saves a replacement.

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
