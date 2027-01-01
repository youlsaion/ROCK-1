# ROCK-1 distribution notices

ROCK-1 is independent M-VAVE FM-1 firmware by youlsa, modified from [PERF-1 revision 3492f6a](https://github.com/dagnazty/PERF-1/tree/3492f6a). The combined firmware is distributed under [GPL-3.0-only](LICENSE) without warranty. Retain the original copyright and licence notices. See [LICENSING.md](LICENSING.md) for other components, fonts and SDK dependencies.

**Changes recorded 2026-12-20.** The ROCK-1 fork introduces a three-track arrangement, rock banks, chord preview, new branding and adapted browser tools. Its hardware test branch also changes the USB identity and the application flash-chip check. These changes are by the ROCK-1 project. The original projects do not endorse this fork.

## Melodee and Felucca

Copyright (C) 2026 Kerem Kilic (Ellic Studio). Portions copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments. USB host contributions copyright (C) 2026 recursivefieldinstruments. See the original file notices and the [Melodee 1.4.3](https://github.com/keremimo/melodee/blob/v1.4.3/LICENSING.md) and [Melodee 1.5.0](https://github.com/keremimo/melodee/blob/v1.5.0/LICENSING.md) licensing records.

| Material inherited through PERF-1 | ROCK-1 files | Attribution and terms |
|---|---|---|
| Second-core launch, job handoff and safe hold | `firmware/hal/fm1_core1.h`, `fm1_core1_stop.h` | Melodee and Felucca, GPL-3.0-only. |
| MIDI input and USB host portions | `firmware/src/midi_uart.c`, `usb_host.c`, `usb_host_desc.h`, `firmware/hal/fm1_usb.h` | Melodee 1.4.3 and 1.5.0, including recursivefieldinstruments contributions. GPL-3.0-only. |

The [Melodee licence inventory](https://github.com/keremimo/melodee/blob/v1.5.0/LICENSING.md) separately identifies MPL-2.0 ports from Saadet in its web installer. Those installer ports are not included in this ROCK-1 distribution. No MPL licence is applied to the GPL-only firmware files.

## Legacy voice banks

The six-operator engine and DX/DY banks were removed after v1.0.3. See the [v1.0.3 notices](https://github.com/youlsaion/ROCK-1/blob/v1.0.3/NOTICE.md) for earlier distributions.

## Source and redistribution

The [ROCK-1 releases](https://github.com/youlsaion/ROCK-1/releases) link to the corresponding source by version. For [v0.7.0](https://github.com/youlsaion/ROCK-1/tree/v0.7.0), use the source at that tag together with these supplemental notices. Keep complete matching source, build and installation scripts, [build instructions](BUILDING.md), the GPL, third-party licences and notices available alongside each distributed binary.

## BLE MIDI

Bluetooth stack and WL82 drivers © 2026 Henri David (hdavid), from Optimist via fm1-base and felucca-bsp, GPL-3.0-only OR MPL-2.0. ROCK-1 changes buffer placement in ble_hw_wl82.c, ble_ll.c and ble_ll_central.c, adapts connection timing and subscription checks in ble_central.c, ble_ll_central.c and ble_gattc.c, extends service discovery in ble_scan.c and adds automatic BLE MIDI discovery and JAM routing. Radio integration follows Charles Vestal’s fm1-base.

The Apache-2.0 radio headers include `ble_rf_tables.h` (renamed from `ble_rf_tables_v15.h`, startup values derived from M-VAVE FM-1 V15, © 2026 Zhuhai Shengke / M-VAVE) and `fm1_rf_cal.h` (radio calibration). JieLi AC79 SDK radio code © 2024–2026 Zhuhai Jieli Technology Co., Ltd. See the headers for the original changes and `LICENSES/Apache-2.0.txt` for terms.

### Song Manager QR encoder

[QR Code Generator for JavaScript](web/manager/qrcode.js) 1.4.4 by Kazuhiko Arase, copyright 2009, MIT. The full license is included in the source and the standalone HTML.

## Bluetooth audio · v1.0.6

The ROCK-1 project adapted Charles Vestal's fm1-base audio glue, Henri David's Optimist radio stack and the Felucca BSP. Changes include audio buffering, scheduling, diagnostics, adaptive channel selection, pairing controls and storage. The unmodified input files and notices are under tools/bt_audio/base. The build applies the changes from tools/bt_audio/inject.py and adjacent source files. Keep the upstream notices and licence texts, including those for the AOSP SBC code and micro-ecc, with redistributed material.
