# ROCK-1 licensing

ROCK-1 by Nate Park is based on PERF-1 0.16.3+ at [revision 3492f6a](https://github.com/dagnazty/PERF-1/tree/3492f6a). ROCK-1 adds the rock arrangements, three-track instrumentation, chord preview and branding.

PERF-1 (by deamonSLINKY) is a fork of HYP-1 by RedtailWorks, itself a fork of Charles Vestal's AMB-1. It is free software under the GNU General Public
License, version 3 only
(`GPL-3.0-only`, full text in `LICENSE`). It is built on Felucca's platform layer (through X0X and FoMni)
and keeps Felucca's licence. If you distribute ROCK-1, or firmware derived from it, you must give
your recipients its complete corresponding source under the same licence.

See the [distribution notices and bank register](NOTICE.md) and the retained [MSFA notice](LICENSES/Apache-2.0-msfa.txt). The [Apache License 2.0](LICENSES/Apache-2.0.txt) accompanies the relevant components.

The offline PC Song Manager bundles [WebAudio TinySynth 1.1.3](https://github.com/g200kg/webaudio-tinysynth) by g200kg under [Apache-2.0](web/manager/tinysynth/LICENSE) for GM preview. Local changes cover audio context ownership, timer cleanup and MIDI tempo precision. The standalone HTML includes the license and source.

## Where the code comes from

| What | Origin | Licence |
| --- | --- | --- |
| Platform: `firmware/hal/`, `firmware/loader/`, `firmware/src/{libc,lcd,gfx,usb,storage,ota,midi_uart}.c`, `tools/` (build, package, install, rescue), `web/fm1*.js` | [Felucca](https://github.com/hugelton/Felucca), Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments, as changed for [X0X](https://github.com/charlesvestal/fm1-x0x) and FoMni, then AMB-1 | GPL-3.0-only |
| `firmware/src/app/{panel,plat_fm1,main_fm1}.c`, `host/amb_host.c`, `web/emu/`, `tools/manual_html.py` | adapted from X0X (itself from Felucca's `panel.c`, `main.c`, `audio.c`) | GPL-3.0-only |
| The six-operator FM engine and the DX7 voices (`firmware/src/dsp/fm6.inc`, `fm6_core.inc`, `fm6_tables.h`, `fm6_rom.h`, `fm6_patches.h`), the second core's launch and job handoff (`firmware/hal/fm1_core1.h`), the safe-core hold | **Melodee** by Kerem Kilic (Ellic Studio), Copyright (C) 2026 Kerem Kilic; its synthesis is after **Dexed** (Pascal Gauthier, GPL-3.0-or-later) on **MSFA** (Raph Levien / Google, Apache-2.0), and its tables are Dexed's; the source headers keep these notices | GPL-3.0-only (Apache-2.0 for MSFA's parts) |
| The USB MIDI host (`firmware/src/usb_host.c`, `usb_host_desc.h`, and `fm1_usb_host_attach` / `fm1_usb_line` in `firmware/hal/fm1_usb.h`; 0.15.9) | **Melodee** 1.5.0 by Kerem Kilic (Ellic Studio), Copyright (C) 2026 Kerem Kilic, with host enumeration, input and descriptor parsing contributed by recursivefieldinstruments (2026); the files' headers keep these notices | GPL-3.0-only |
| The TRS MIDI input read by content, not by the DMA's count (`firmware/src/midi_uart.c`, 0.15.8: the fix for a missed byte that left MPC pads stuck) | **Melodee** 1.4.3 by Kerem Kilic (Ellic Studio), Copyright (C) 2026 Kerem Kilic; the file's header keeps the notice | GPL-3.0-only |
| The DY voices (`firmware/src/dsp/fm6_dy.h`, thirty DX7 voices as 128-byte packed records; `tools/fm6_dy.txt` names each one's bank, voice and source) | DX7 banks described as public domain by their hosting collections: [Bobby Blues' DX7 page](https://bobbyblues.recup.ch/yamaha_dx7/dx7_patches.html) ("All patches published on this page become automatically free public domain material"): Pafreak's SYNTHOXICATED banks (2026), madFame's Custom Patches, the Aftertouch (US), Keyboards (FR), Guitares & Claviers (FR), E&MM / Music Technology (UK) and Keyboard (US) magazine banks; and [Dave Benson's DX7 page](https://homepages.abdn.ac.uk/d.j.benson/pages/html/dx7.html) ("a collection of public domain patches for the DX7"): one voice from Jack Deckard's collection. No voice from Yamaha's ROM banks is taken (the generator refuses one whose operators match them). See the [patch register](NOTICE.md#dy-bank-register) for individual credits. | public domain (as stated by those pages) |
| Dattorro's plate reverb in `firmware/src/dsp/amb.c` | from [FoMni](https://github.com/charlesvestal/fm1-fomni) | GPL-3.0-only |
| The ideas behind the bass line modes, the pad's comping rhythms, the genres' ghost notes and accents and the pluck's deja vu loop (written afresh: no code taken) | **Tuna** by delirioux (<https://github.com/delirioux/tuna>), GPL-3.0; its random section is a port of **Marbles** by Emilie Gillet (MIT) | credit only |
| The rescue route's protocol and flash loader (`tools/fm1_rescue.*`) | [FM-1-transporter](https://github.com/kurogedelic/FM-1-transporter)'s protocol and kagaimiq's jl-uboot-tool | see those projects |
| What is known about the FM-1's hardware | the [FM-1-RE](https://github.com/AL-255/FM-1-RE) reverse-engineering work | credit only |
| The idea of a browser emulator for FM-1 firmware (`web/emu/`) | [Groove OS](https://www.groove-os.com/) by Peter Gombos, whose site runs its firmware in the browser; no code from it | credit only |
| Everything else in `firmware/src/{app,dsp}`, `tests/` | AMB-1 (Charles Vestal), HYP-1 changes (RedtailWorks), PERF-1 changes (deamonSLINKY), ROCK-1 changes (Nate Park) | GPL-3.0-only |

## Third-party material

| What | Licence | Where |
| --- | --- | --- |
| Chakra Petch (Cadson Demak), the screen's face and the site's headings | SIL OFL 1.1 | `assets/fonts/ChakraPetch-*.ttf`, `assets/fonts/ChakraPetch-OFL.txt` |
| Barlow Semi Condensed (The Barlow Project Authors), the site's text and labels | SIL OFL 1.1 | `assets/fonts/BarlowSemiCondensed-*.ttf`, `assets/fonts/Barlow-OFL.txt` |
| Terminus (Dimitar Toshkov Zhekov), an alternative font set | SIL OFL 1.1 | `assets/fonts/ter-u*.bdf`, `assets/fonts/Terminus-LICENSE.txt` |
| JieLi AC79 SDK: `uboot.boot`, `cfg_tool.bin`, `eq_cfg_hw.bin` are read from your SDK checkout at build time and placed in the package; no SDK files are in this tree | Apache-2.0 | <https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK> |

## Trademarks

"Felucca" and "Hügelton Instruments" are names of Hügelton Instruments.
"M-VAVE" and "FM-1" are trademarks of their respective owners. ROCK-1 is independent firmware; it is
not affiliated with, endorsed by or supported by any of them.

## Radio

ROCK-1 never enables the Bluetooth / Wi-Fi radio of the hardware.

## Bluetooth MIDI

The BLE implementation in `firmware/hal/ble/` comes from [fm1-base bt/ble](https://github.com/charlesvestal/fm1-base/tree/6701f09b64f5ae2ec0f1a79f69b8b72af5f19bd5/bt/ble) and [felucca-bsp chip](https://github.com/hugelton/felucca-bsp/tree/c29b16931fa017a0ec4ede14c96d4176b1fa294f/chip). ROCK-1 uses the GPL-3.0-only option for the dual-licensed stack and drivers. The two Apache-2.0 headers retain their notices. Ship `LICENSES/Apache-2.0.txt` and `NOTICE.md` with distributions. No proprietary Bluetooth library is linked.
