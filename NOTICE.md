# ROCK-1 distribution notices

ROCK-1 is independent M-VAVE FM-1 firmware by Nate Park, modified from [PERF-1 revision 3492f6a](https://github.com/dagnazty/PERF-1/tree/3492f6a). The combined firmware is distributed under [GPL-3.0-only](LICENSE) without warranty. Retain the original copyright and licence notices. See [LICENSING.md](LICENSING.md) for other components, fonts and SDK dependencies.

**Changes recorded 2026-12-20.** The ROCK-1 fork introduces a three-track arrangement, rock banks, chord preview, new branding and adapted browser tools. Its hardware test branch also changes the USB identity and the application flash-chip check. These changes are by the ROCK-1 project. The original projects do not endorse this fork.

## Melodee and Felucca

Copyright (C) 2026 Kerem Kilic (Ellic Studio). Portions copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments. USB host contributions copyright (C) 2026 recursivefieldinstruments. See the original file notices and the [Melodee 1.4.3](https://github.com/keremimo/melodee/blob/v1.4.3/LICENSING.md) and [Melodee 1.5.0](https://github.com/keremimo/melodee/blob/v1.5.0/LICENSING.md) licensing records.

| Material inherited through PERF-1 | ROCK-1 files | Attribution and terms |
|---|---|---|
| Factory voices F1–F8 | `firmware/src/dsp/fm6_patches.h` | Felucca voices via Melodee, packed by Melodee. GPL-3.0-only. |
| Factory voices F9–F24 | `firmware/src/dsp/fm6_rom.h` | Melodee voices by Kerem Kilic (Ellic Studio). GPL-3.0-only. |
| Six-operator synthesis and tables | `firmware/src/dsp/fm6.inc`, `fm6_core.inc`, `fm6_tables.h` | Melodee adaptations under GPL-3.0-only with the underlying component notices below. |
| Second-core launch, job handoff and safe hold | `firmware/hal/fm1_core1.h`, `fm1_core1_stop.h` | Melodee and Felucca, GPL-3.0-only. |
| MIDI input and USB host portions | `firmware/src/midi_uart.c`, `usb_host.c`, `usb_host_desc.h`, `firmware/hal/fm1_usb.h` | Melodee 1.4.3 and 1.5.0, including recursivefieldinstruments contributions. GPL-3.0-only. |

The [Melodee licence inventory](https://github.com/keremimo/melodee/blob/v1.5.0/LICENSING.md) separately identifies MPL-2.0 ports from Saadet in its web installer. Those installer ports are not included in this ROCK-1 distribution. No MPL licence is applied to the GPL-only firmware files.

## FM engine components

- Music Synthesizer for Android (MSFA), Raph Levien, copyright 2012 Google Inc. See [Apache-2.0](LICENSES/Apache-2.0.txt) and the [original MSFA notice](LICENSES/Apache-2.0-msfa.txt). Paths in that notice refer to upstream files.
- [Dexed](https://github.com/asb2m10/dexed), Pascal Gauthier, GPL-3.0-or-later, including the MSFA components under their original Apache-2.0 terms. The C adaptation and inherited table generation and integration changes are described in the FM6 source headers.

## DY bank register

The data in `firmware/src/dsp/fm6_dy.h` is a packed conversion of 30 patches. The legacy voice data remains in the source even though ROCK-1 disables the Pluck track. The [source manifest](tools/fm6_dy.txt) records the original paths and patch indices. Rows marked U in that manifest describe a separate test bank and are excluded from this table.

BB refers to the [Bobby Blues DX7 collection](https://bobbyblues.recup.ch/yamaha_dx7/dx7_patches.html). DB refers to the [Dave Benson DX7 collection](https://homepages.abdn.ac.uk/d.j.benson/pages/html/dx7.html). These collections describe patches as public domain. This is an attribution record of the hosts’ statements. Individual contributors retain any rights they hold. Questions about a patch can be sent to [Nate Park](mailto:youlsa@i-on.net).

| Slot | Voice | Bank file | Index (0–31) | Collection and creator |
|---|---|---|---:|---|
| 0 | DY Tine EP | `DX7 - madFame Custom Patches VOL 3.syx` | 20 | madFame, Custom Patches vol 3 (BB) |
| 1 | DY Glass Bell | `KB_MAG1.syx` | 29 | Keyboards magazine (FR) bank 1 (BB) |
| 2 | DY Round Bass | `DX7 - madFame Custom Patches VOL 2.syx` | 24 | madFame, Custom Patches vol 2 (BB) |
| 3 | DY Brass Sect | `KB_MAG1.syx` | 4 | Keyboards magazine (FR) bank 1 (BB) |
| 4 | DY Soft Pad | `DX7 - madFame Custom Patches VOL 1.syx` | 27 | madFame, Custom Patches vol 1 (BB) |
| 5 | DY Wood Bars | `Guit_Clav5.syx` | 31 | Guitares & Claviers magazine (FR) bank 5 (BB) |
| 6 | DY Drawbars | `KB_MAG3.syx` | 3 | Keyboards magazine (FR) bank 3 (BB) |
| 7 | DY Nylon Pick | `1-32.syx` | 27 | Pafreak, SYNTHOXICATED 1-32 (BB) |
| 8 | DY Brass 2 | `33-64.syx` | 0 | Pafreak, SYNTHOXICATED 33-64 (BB) |
| 9 | DY Solid Bass | `DX7 - madFame Custom Patches VOL 1.syx` | 10 | madFame, Custom Patches vol 1 (BB) |
| 10 | DY Bells | `Aftrtch_2.syx` | 30 | Aftertouch magazine (US) bank 2 (BB) |
| 11 | DY Marimba | `percus08.syx` | 20 | Jack Deckard's collection, percus08 (DB) |
| 12 | DY Clavinet | `Guit_Clav1.syx` | 12 | Guitares & Claviers magazine (FR) bank 1 (BB) |
| 13 | DY Strings | `DX7 - madFame Custom Patches VOL 1.syx` | 12 | madFame, Custom Patches vol 1 (BB) |
| 14 | DY Glass Pad | `DX7 - madFame Custom Patches VOL 1.syx` | 3 | madFame, Custom Patches vol 1 (BB) |
| 15 | DY Sync Lead | `Aftrtch_1.syx` | 22 | Aftertouch magazine (US) bank 1 (BB) |
| 16 | DY Harp | `1-32.syx` | 23 | Pafreak, SYNTHOXICATED 1-32 (BB) |
| 17 | DY Kalimba | `Aftrtch_2.syx` | 29 | Aftertouch magazine (US) bank 2 (BB) |
| 18 | DY Flute | `33-64.syx` | 17 | Pafreak, SYNTHOXICATED 33-64 (BB) |
| 19 | DY Steel Drum | `Aftrtch_2.syx` | 12 | Aftertouch magazine (US) bank 2 (BB) |
| 20 | DY Saw Bass | `KB_MAG3.syx` | 7 | Keyboards magazine (FR) bank 3 (BB) |
| 21 | DY Tubular | `Guit_Clav5.syx` | 29 | Guitares & Claviers magazine (FR) bank 5 (BB) |
| 22 | DY Steel Gtr | `Aftrtch_1.syx` | 19 | Aftertouch magazine (US) bank 1 (BB) |
| 23 | DY Clean Gtr | `1-32.syx` | 6 | Pafreak, SYNTHOXICATED 1-32 (BB) |
| 24 | DY Muted Gtr | `Aftrtch_1.syx` | 13 | Aftertouch magazine (US) bank 1 (BB) |
| 25 | DY Drive Gtr | `EMM_MT.syx` | 21 | E&MM / Music Technology magazine bank (BB) |
| 26 | DY Slap Bass | `EMM_MT.syx` | 14 | E&MM / Music Technology magazine bank (BB) |
| 27 | DY Synth Brass | `DX7 - madFame Custom Patches VOL 1.syx` | 30 | madFame, Custom Patches vol 1 (BB) |
| 28 | DY Sax | `Aftrtch_2.syx` | 31 | Aftertouch magazine (US) bank 2 (BB) |
| 29 | DY Mute Trumpet | `KB_US.syx` | 0 | Keyboard magazine (US) bank (BB) |

## Source and redistribution

The [ROCK-1 releases](https://github.com/youlsaion/ROCK-1/releases) link to the corresponding source by version. For [v0.7.0](https://github.com/youlsaion/ROCK-1/tree/v0.7.0), use the source at that tag together with these supplemental notices. Keep complete matching source, build and installation scripts, [build instructions](BUILDING.md), the GPL, third-party licences and notices available alongside each distributed binary. Check the bank permissions independently before making a rights declaration.

## BLE MIDI

Bluetooth stack and WL82 drivers © 2026 Henri David (hdavid), from Optimist via fm1-base and felucca-bsp, GPL-3.0-only OR MPL-2.0. ROCK-1 changes buffer placement in ble_hw_wl82.c, ble_ll.c and ble_ll_central.c, adapts connection timing and subscription checks in ble_central.c, ble_ll_central.c and ble_gattc.c, extends service discovery in ble_scan.c and adds automatic BLE MIDI discovery and JAM routing. Radio integration follows Charles Vestal’s fm1-base.

The Apache-2.0 radio headers include `ble_rf_tables.h` (renamed from `ble_rf_tables_v15.h`, startup values derived from M-VAVE FM-1 V15, © 2026 Zhuhai Shengke / M-VAVE) and `fm1_rf_cal.h` (radio calibration). JieLi AC79 SDK radio code © 2024–2026 Zhuhai Jieli Technology Co., Ltd. See the headers for the original changes and `LICENSES/Apache-2.0.txt` for terms.
