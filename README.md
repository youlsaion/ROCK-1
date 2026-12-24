# ROCK-1

**Rock backing tracks for the M-VAVE FM-1** · v0.9.1 · [Nate Park](mailto:youlsa@i-on.net) · I-ON SIDE-B

**[Play ROCK-1 in your browser](https://youlsaion.github.io/ROCK-1/emu/)** · Click **Switch on** to hear the band. No hardware or download required.

**[One-page cheat sheet (PDF)](docs/ROCK-1-Cheatsheet.pdf)** · Print the white-key map, song structure, live shortcuts and MIDI footswitch controls on one A4 sheet.

ROCK-1 plays drums, bass and keyboard while you play along. Choose one of 220 pieces across 22 rock styles, follow the chord chart, then change the arrangement live. All three instruments are synthesized in real time. Bring your own guitar.

<p align="center">
  <img src="docs/img/midnight-stage.jpg" width="400" alt="ROCK-1 — a red guitar under stage lights with drums, an organ and a guitar amp">
</p>

## New in v0.9.1

- **Play hands-free.** Set MIDI IN → Notes to **FOOT**. Tap switch B for a fill, hold it for a break, or hold A to bring the band to a three-bar ending. [Set up your pedals](docs/MANUAL.md#midi-foot-controllers).
- **Take another 16 bars.** Let Song Mode reach Solo, then hold D. The band repeats the solo section once before moving to Bridge. A tap on D starts an open-ended solo loop instead.
- **Hear the band change feel.** Try BLUES 02 for Upright bass, FUNKROK 01 for muted notes and STONER 02 for Fuzz. Listen for different snare placement, rotating fills and the way the bass leads into the next chord.

## Hardware compatibility

**The maintainer tested the v0.9.1 candidate (0.9.0-dev) on a physical M-VAVE FM-1.** The release build passed automated and emulator tests. Versions 0.7.1, 0.7.2, 0.8.0, 0.9.0 and 0.9.1 share the fixed USB and package identity `FM-1_821`. Check the boot screen for the version. The application recognizes the Puya P25Q80 and UC25HQ80 flash IDs. For v0.7.1 the maintainer tested installation from stock V15 and custom firmware, and a return to SLOOP 2.8.5. Both MIDI identity queries were verified on hardware. Testing on both flash chip variants has not been confirmed.

Back up your projects before switching firmware. Storage formats and sound assignments can differ between builds. A saved slot can override the factory arrangement, and restoring a factory slot erases its saved version. Do not assume projects from another firmware will load unchanged.

## Downloads

Choose the installer to update an FM-1 or the emulator to play in a browser. Both include v0.9.1. To compile your own copy, follow the [build instructions](BUILDING.md).

[ROCK-1 v0.9.1 release notes](https://github.com/youlsaion/ROCK-1/releases/tag/v0.9.1) · [SHA-256 checksums](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.1/SHA256SUMS.txt)

| Download | How to use it |
|---|---|
| [FM-1 installer](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.1/ROCK-1-0.9.1-Install.html) | Open the downloaded HTML file in Chrome or Edge. The firmware is included. |
| [Web emulator](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.1/ROCK-1-0.9.1-Emulator.html) | Open the standalone HTML file and click **Switch on**. No hardware required. |
| [Firmware package (.fwsc)](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.1/ROCK-1-0.9.1.fwsc) | Choose this file if you already use a compatible FM-1 updater. |

**M-VAVE FM-1 only.** Back up your pieces before flashing. Keep power and USB connected until the installer confirms the restart. See [installation and recovery](docs/MANUAL.md#1-installation-and-recovery).

## Start playing

The development build opens with I-ON SIDE-B and “The musical side of I-ON Communications.” The v0.9.1 release still shows the guitar.

![I-ON SIDE-B startup in the development build, ROCK-1 title screen and Painted Sky on HOME](docs/img/rock-screen.png)

1. Start your FM-1 or open the emulator and click **Switch on**. Version 0.9.1 opens **PSYROCK 01 · Painted Sky** at 104 BPM unless you saved a different tempo for that slot.
2. Hold **GLO** and turn **PRESETS** to choose a genre. Turn **PRESETS** alone to select a piece. In the emulator, click **Switch on** and use the **Genre** menu.
3. Follow the highlighted chord on HOME. The factory Painted Sky Intro goes **Em → Em → A → D**. Verse follows with **Em → A → Em → D**, two bars per chord. Press **PLAY** to stop or restart.
4. Choose **09** or **10** for a generated Verse progression. **SEL + HOME** toggles chord names and scale degrees. Tap **REC** to hold a chord for a solo and tap again to release it.

[First session](docs/GUIDE.md) · [Control reference](docs/QUICK.md) · [Manual](docs/MANUAL.md) · [All 220 pieces](docs/PIECES.md) · [Changes](docs/CHANGELOG.md)

## Practice with v0.9.1

On HOME, select **BPM** and close FX. Stop the band with **PLAY**. The band counts one bar before starting at power-on or when you press PLAY. Use **SEL + F4** to change it. Press **PLAY** again and come in after four clicks. Use **SEL + OCT− / OCT+** to move the whole band down or up one semitone. **SEL + A4** returns to the key you started from.

![Count-in, Painted Sky in E Dorian, one semitone higher in F Dorian and back in E](docs/img/rock-practice.png)

Each piece has a [fixed keyboard entrance](docs/PIECES.md) with Comp set to Auto. Listen for the bass approaching the next chord, the keyboard keeping common notes and the drums leading into the next section. When you change pieces during playback, all four Intro bars now play before Verse.

## Playing live and using Song Mode

![Band dynamics, a looping guitar solo, a drum solo and the 6/8 count-in](docs/img/rock-band.png)

On BPM, turn **K3** for band dynamics or **SEL + K3** for Motion. Use **SEL + G4** for a looping 16-bar guitar solo. [Live controls](docs/QUICK.md#on-home) also cover breaks, drum solos, trading fours and meter changes.

Playback starts with a four-bar Intro, then repeats Verse. On HOME, hold **SEL** and tap white keys **1–6** for Intro, Verse, Pre-Chorus, Chorus, Bridge or Fill. The band switches together at the next bar. **SEL + E4** (white key 7) toggles an 80-bar song with a 16-bar guitar solo after the second Chorus and a three-bar ending tailored to the genre. See [Live performance](docs/MANUAL.md#6-live-performance) for the order and bar counts.

| HOME display | Meaning |
|---|---|
| VERSE 03/08 | The band is playing bar 3 of 8 in Verse. |
| > PRE | Pre-Chorus comes next. |
| LOOP | This section repeats until you cue a change. |
| SONG | The 80-bar arrangement is running. It stops after Outro. |

![Painted Sky during Bridge, Fill and the final three bars of Outro](docs/img/rock-ending.png)

## Factory arrangements

These are the starting tempo, kit and Verse keyboard part for piece 01 in each bank. See the [manual](docs/MANUAL.md) for scales, progressions and tempo ranges.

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
