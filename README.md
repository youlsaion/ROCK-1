# ROCK-1

**Rock backing tracks for the M-VAVE FM-1** · v0.7.1 · [Nate Park](mailto:youlsa@i-on.net) · I-ON Music Group

ROCK-1 plays drums, bass and keyboard while you play along. Choose one of 220 pieces across 22 rock styles, follow the chord chart, then change the arrangement live. All three instruments are synthesized in real time. Bring your own guitar.

![Guitar splash, firmware credits and the CLASSIC 01 chord chart](docs/img/rock-screen.png)

## Hardware compatibility

Version 0.7.1 uses the fixed USB and package identity `FM-1_821`. Check the boot screen for the version. The application recognizes the Puya P25Q80 and UC25HQ80 flash IDs. The maintainer tested installation from stock V15 and custom firmware, and a return to SLOOP 2.8.5. Both MIDI identity queries were verified on hardware. Testing on both flash chip variants has not been confirmed.

Back up your projects before switching firmware. Storage formats and sound assignments can differ between builds. A saved slot can override the factory arrangement, and restoring a factory slot erases its saved version. Do not assume projects from another firmware will load unchanged.

## Downloads

[ROCK-1 v0.7.1 release notes](https://github.com/youlsaion/ROCK-1/releases/tag/v0.7.1) · [SHA-256 checksums](https://github.com/youlsaion/ROCK-1/releases/download/v0.7.1/SHA256SUMS.txt)

| Download | How to use it |
|---|---|
| [FM-1 installer](https://github.com/youlsaion/ROCK-1/releases/download/v0.7.1/ROCK-1-0.7.1-Install.html) | Open the downloaded HTML file in Chrome or Edge. The firmware is included. |
| [Web emulator](https://github.com/youlsaion/ROCK-1/releases/download/v0.7.1/ROCK-1-0.7.1-Emulator.html) | Open the standalone HTML file and click **Switch on**. No hardware required. |
| [Firmware package (.fwsc)](https://github.com/youlsaion/ROCK-1/releases/download/v0.7.1/ROCK-1-0.7.1.fwsc) | Choose this file if you already use a compatible FM-1 updater. |

**M-VAVE FM-1 only.** Back up your pieces before flashing. Keep power and USB connected until the installer confirms the restart. See [installation and recovery](docs/MANUAL.md#1-installation-and-recovery).

## Start playing

1. Open the emulator or start your FM-1. The maintainer has flashed and tested v0.7.1 on an FM-1.
2. Hold **GLO** and turn **PRESETS** to choose a genre. Turn **PRESETS** alone to select a piece. In the emulator, click **Switch on** and use the **Genre** menu.
3. Start with **CLASSIC 01 · Backroad King**. Follow E, D, A and E on HOME. Press **PLAY** to stop or resume.
4. Choose **09** or **10** for a generated progression. **SEL + HOME** toggles chord names and scale degrees. Tap **REC** to hold a chord for a solo and tap again to release it.

[First session](docs/GUIDE.md) · [Control reference](docs/QUICK.md) · [Manual](docs/MANUAL.md) · [All 220 pieces](docs/PIECES.md) · [Changes](docs/CHANGELOG.md)

## Factory arrangements

These are the starting tempo, kit and keyboard part for piece 01 in each bank. See the [manual](docs/MANUAL.md) for scales, progressions and tempo ranges.

| Genre | Style | BPM | Kit | Keyboard | Part |
|---|---|---:|---|---|---|
| CLASSIC | Classic rock | 116 | Maple | Hammond | Chord and high reply |
| BLUES | Blues rock | 94 | Club | Upright | Shuffle with alternating lows |
| HARD | Hard rock | 128 | Arena | B3 Drive | Strong chords and offbeats |
| PUNK | Punk rock | 178 | Fast Birch | Rock Piano | Short outer notes |
| GRUNGE | Grunge | 102 | Basement | Wurli | Low chords with space |
| INDIE | Indie rock | 124 | Dry Maple | Suitcase | Rising and falling arpeggios |
| ALT | Alternative rock | 110 | Studio | Bark EP | Syncopated chords |
| GARAGE | Garage rock | 148 | Garage | Combo Organ | Offbeat organ |
| SURF | Surf rock | 154 | Surf | B3 Perc | High chord answers |
| PSYROCK | Psychedelic rock | 104 | Vintage | Mello Flute | Flute melody |
| PROG | Progressive rock | 132 | Prog | Mello Str | 3+3+2 arpeggios |
| FUNKROK | Funk rock | 108 | Pocket | Clavinet | Sixteenth-note offbeats |
| SOUTH | Southern rock | 112 | Southern | B3 Gospel | Gospel chords |
| FOLK | Folk rock | 98 | Felt | Felt Piano | Folk arpeggios |
| POST | Post-rock | 86 | Hall | Grand | Sustained arpeggios |
| SHOEGAZ | Shoegaze | 120 | Wash | Mello Orch | Full-bar sustain |
| GLAM | Glam rock | 122 | Stadium | Honky Tonk | Alternating bass notes and chords |
| POPPUNK | Pop punk | 166 | Pop Birch | Bright CP | Downbeats and short replies |
| METAL | Heavy metal | 150 | Iron | Mello Brass | Low riff |
| THRASH | Thrash metal | 182 | Speed | Rock Piano | Clipped riff |
| DOOM | Doom metal | 76 | Doom | Mello Choir | Long low and high notes |
| STONER | Stoner rock | 92 | Desert | Mello Cello | Low chords with a high reply |

## Project

[Build and test](BUILDING.md) · [Contribute](CONTRIBUTING.md) · [Report an issue](https://github.com/youlsaion/ROCK-1/issues)

## Credits and licence

[Distribution notices and patch credits](NOTICE.md) · [Licensing](LICENSING.md) · [GNU GPL v3](LICENSE)


ROCK-1 by Nate Park is based on [PERF-1 by deamonSLINKY](https://github.com/deamonSLINKY/PERF-1) at [0.16.3+ / 3492f6a](https://github.com/dagnazty/PERF-1/commit/3492f6a). PERF-1 is a fork of **HYP-1** by [RedtailWorks](https://www.redtail.works), itself a fork of **AMB-1** by Charles Vestal, built on the platform layer of **Felucca** by Leo Kuroshita (Hügelton Instruments) through X0X and FoMni. The inherited six-operator FM engine, its factory voices and the second-core work are from **Melodee** by Kerem Kilic (Ellic Studio); its synthesis is after **Dexed** by Pascal Gauthier, on MSFA by Raph Levien (Google). Several generator ideas (bass line modes, pad comping, ghost notes, the pluck's deja vu loop) follow **Tuna** by delirioux ([github.com/delirioux/tuna](https://github.com/delirioux/tuna), GPL-3.0), written afresh for this engine. The reverb is Jon Dattorro's plate ("Effect Design, Part 1", JAES 1997). The linked upstream repository preserves the development history. The idea of a browser emulator for FM-1 firmware comes from Groove OS by Peter Gombos (no code taken). The community reverse-engineering of the chip, [AL-255/FM-1-RE](https://github.com/AL-255/FM-1-RE), informed the hardware work, and the rescue route uses FM-1-transporter's protocol and kagaimiq's jl-uboot-tool.

GPL-3.0-only (`LICENSE`); the code's origins and the third-party material (fonts, the JieLi SDK) are in `LICENSING.md`. "M-VAVE" and "FM-1" are trademarks of their owners; ROCK-1 is independent firmware, not affiliated with or endorsed by them.
