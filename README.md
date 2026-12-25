# ROCK-1

**Rock backing tracks for the M-VAVE FM-1** · Latest release **v0.9.7** · [Nate Park](mailto:youlsa@i-on.net) · I-ON SIDE-B

**[Play ROCK-1 in your browser](https://youlsaion.github.io/ROCK-1/emu/)** · Click **Switch on**, choose a piece and press **PLAY**. No hardware or download required.

**[Open PC Song Manager](https://youlsaion.github.io/ROCK-1/manager/)** · Use desktop Chrome or Edge to connect your FM-1, open a backup or browse the built-in songs.

**[One-page cheat sheet (PDF)](docs/ROCK-1-Cheatsheet.pdf)** · Start a song or Smart DJ, navigate pages, record a JAM and export MIDI on your PC.

ROCK-1 plays drums, bass and keyboard while you play along. Choose one of 220 pieces across 22 rock styles, follow the chord chart, then change the arrangement live. An optional fourth track, VOX, plays a synthesized lead over the band. Bring your own guitar.

<p align="center">
  <img src="docs/img/midnight-stage.jpg" width="400" alt="ROCK-1 — a red guitar under stage lights with drums, an organ and a guitar amp">
</p>

## v0.9.7 · Play a solo, record and export a song

[Watch the 60-second tour](https://www.youtube.com/watch?v=0NW1EGBJAtU) · [Download PC Song Manager for offline use](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.7/ROCK-1-0.9.7-PC-Song-Manager.zip)

**Practice a solo.** On HOME, set K4 to **SOLO** to loop the guitar break. In FULL, the same five-fret guide appears automatically during Solo. The shape stays put while blue dots follow the chord. Aim for those dots and try the red × notes in passing.

![Dirty Wah in A Dorian, from Am7 through D7 and GM7 to the regular Bridge display](docs/img/rock-solo.png)

**Record a part.** Choose a song, press **ARP**, turn **K1** to VOX, KEYS or BASS and tap **REC**. Play after the count-in or join a song already in progress. Press **PLAY** to stop, release the keys and tap **SAVE**. The arrangement and your performance stay together.

![Recording on the FM-1, then HOME with a red unsaved note and a blue saved note](docs/img/rock-jam-recorder.png)

**Keep a copy.** Hold **SAVE** for 0.6 seconds while stopped to open Song Manager. Turn **SELECT** to choose **Save As**, press **SAVE**, select an empty M slot and press **SAVE** again. A copy with JAM uses one of the two recording spaces. Each holds up to 1,400 notes.

![Song Manager, Save As and a personal copy with its JAM note](docs/img/rock-songs.png)

**Take it to your DAW.** Open [PC Song Manager](https://youlsaion.github.io/ROCK-1/manager/) in Chrome or Edge. Choose **Connect FM-1** or **Open backup**. Pick a saved song and click **Load Song**. Click **Play MIDI** or start at any bar. Compare the ROCK-1 and GM sounds, then choose **Download MIDI** for separate band and JAM tracks in one file. Choose **Pattern A–E** before **Print / PDF** to include your preferred fingering.

![PC Song Manager paused at bar 45 of Wrong Exit with the Solo Guide above the chart](docs/img/rock-pc-solo.png)

**Rename without a restart.** With the device connected, choose **Rename → Apply → Sync FM-1**. Only song names are sent. Wait for **✓ Synced** before disconnecting.

[Record and manage JAM takes](docs/JAM-RECORDER.md) · [FM-1 Song Manager](docs/MANUAL.md#7-storage-and-compatibility) · [PC Song Manager and export](docs/PC-SONG-MANAGER.md)

## Smart DJ & Live Jam

**Hold SEL and tap PLAY on HOME** to start Smart DJ with the current song. The band plays through the Outro, then moves to another song. All 220 pieces get a turn before the order repeats. Each song gets a fresh keyboard, bass, acoustic kit and singer, with small changes in brightness and Humanize.

![Smart DJ count-in, the DJ badge on HOME and the next song](docs/img/rock-dj.png)

- **Watch the title.** HOME shows the genre and title during the count-in at the new tempo. With count-in off, the title appears above the chords for the first bar of the Intro.
- **Skip or go back.** Hold **OCT− / OCT+** for 0.6 seconds. Outside Smart DJ, the same controls follow regular piece order. Close FX and the drum sequencer first.
- **Stay on this song.** Press **SEL + PLAY** again to return to FULL, or **PLAY** to stop.
- **Play the lead.** Press **ARP** to open Jam. K1 starts on VOX at power-up and also selects KEYS or BASS. **LFO** opens Vocal and **SEQ** opens the first Drums page.

![Jam with the singer, keyboard or bass](docs/img/rock-jam.png)

## Vocal controls and favorites

- **Choose a singer.** On Vocal, turn K2 for AAH, OOH, HUM, MALE, FEM, HUSKY or CHOIR. The FM-1 remembers the voice across songs and restarts. Leave the controls idle for a few seconds before switching off.
- **Keep a performance or try another.** K1 selects OFF, KEEP or RAND. Hold **SEL** and turn **K1** for a new vocal seed or **K3** for variation. Hold SEL alone for 0.8 seconds and release to mute or restore the voice.
- **Edit one track at a time.** Turn SELECT past Bass line for Vocal, then Seeds. On Seeds, K1 picks the highlighted track. K2 adjusts variation, K3 locks the seed and K4 sets its number. Use **SAVE** to store the piece and its seeds.
- **Mark favorites.** With FX closed, press **HOME + SAVE** to toggle the gold star. Hold **HOME** and turn **PRESETS** to browse favorites across genres.
- **Adjust Humanize.** On HOME, hold **SEL** and turn **K1** for timing and touch variation. The extra timing offsets leave the first step of each bar and the kick anchored.
- **Find VOX faster.** BASS and VOX have separate, fixed tabs. Press **ARP** for Jam.

![Vocal with CHOIR and the Seeds page with Bass locked](docs/img/rock-vox.png)

[Voice profiles, saving and seed controls](docs/VOX.md) · [Quick reference](docs/QUICK.md)

![A favorite marked with a star and the Humanize shortcut on HOME](docs/img/rock-favorites.png)

## Hardware compatibility

The maintainer tested v0.9.7-frets on a physical M-VAVE FM-1, including a Smart DJ session of over eight hours. The release uses the same firmware source with the final version label. Versions 0.7.1 through 0.9.7 share the fixed USB and package identity `FM-1_821`. Check the boot screen for the version. The application recognizes the Puya P25Q80 and UC25HQ80 flash IDs. For v0.7.1 the maintainer tested installation from stock V15 and custom firmware, and a return to SLOOP 2.8.5. Both MIDI identity queries were verified on hardware. Testing on both flash chip variants has not been confirmed.

Back up your projects before switching firmware. Storage formats and sound assignments can differ between builds. A saved slot can override the factory arrangement, and restoring a factory slot erases its saved version. Do not assume projects from another firmware will load unchanged.

## Downloads

Choose the installer to update an FM-1 or the emulator to play in a browser. Both include v0.9.7. To compile your own copy, follow the [build instructions](BUILDING.md).

[ROCK-1 v0.9.7 release notes](https://github.com/youlsaion/ROCK-1/releases/tag/v0.9.7) · [SHA-256 checksums](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.7/SHA256SUMS.txt)

| Download | How to use it |
|---|---|
| [FM-1 installer](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.7/ROCK-1-0.9.7-Install.html) | Open the downloaded HTML file in Chrome or Edge. The firmware is included. |
| [PC Song Manager](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.7/ROCK-1-0.9.7-PC-Song-Manager.zip) | Extract the ZIP and open **ROCK-1-Song-Manager.html** in desktop Chrome or Edge. |
| [Cheat Sheet PDF](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.7/ROCK-1-0.9.7-Cheatsheet.pdf) | Print the one-page control guide. |
| [Web emulator](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.7/ROCK-1-0.9.7-Emulator.html) | Open the standalone HTML file and click **Switch on**. No hardware required. |
| [Firmware package (.fwsc)](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.7/ROCK-1-0.9.7.fwsc) | Choose this file if you already use a compatible FM-1 updater. |

**M-VAVE FM-1 only.** Back up your pieces before flashing. Keep power and USB connected until the installer confirms the restart. See [installation and recovery](docs/MANUAL.md#1-installation-and-recovery).

## Start playing

ROCK-1 opens with I-ON SIDE-B and “The other side of I-ON Communications.”

![I-ON SIDE-B startup, ROCK-1 title screen and Painted Sky on HOME](docs/img/rock-screen.png)

1. Start your FM-1 or open the emulator and click **Switch on**. ROCK-1 recalls the last genre and piece you played. First use opens **PSYROCK 01 · Painted Sky** at a factory tempo of 104 BPM.
2. Hold **GLO** and turn **PRESETS** to choose a genre. Turn **PRESETS** alone to select a piece. In the emulator, use the **Genre** menu.
3. Press **PLAY** to start the count-in, then follow the highlighted chord. The factory Painted Sky Intro goes **Em → Em → A → D**. Verse follows with **Em → A → Em → D**, two bars per chord. Press **PLAY** to stop or restart.
4. Outside BLUES, choose **09** or **10** for a generated Verse progression. **SEL + HOME** toggles chord names and scale degrees. On HOME, tap **REC** to hold a chord for a solo and tap again to release it.

[First session](docs/GUIDE.md) · [Control reference](docs/QUICK.md) · [Manual](docs/MANUAL.md) · [All 220 pieces](docs/PIECES.md) · [Changes](docs/CHANGELOG.md)

![Choosing a piece, counting in and playing the Intro](docs/img/rock-ready.png)

## Practice with ROCK-1

On HOME, select **BPM** and close FX. If the band is playing, stop it with **PLAY**. The default count-in is one bar. Use **SEL + F4** to change it. Press **PLAY** again and come in after four clicks. Use **SEL + OCT− / OCT+** to move the whole band down or up one semitone. **SEL + A4** returns to the key you started from.

![Count-in, Painted Sky in E Dorian, one semitone higher in F Dorian and back in E](docs/img/rock-practice.png)

Each piece has a [fixed keyboard entrance](docs/PIECES.md) with Comp set to Auto. Listen for the bass approaching the next chord, the keyboard keeping common notes and the drums leading into the next section. When you change pieces during playback, all four Intro bars now play before Verse.

## Playing live and using Song Mode

![Band dynamics, a looping guitar solo, a drum solo and the 6/8 count-in](docs/img/rock-band.png)

On BPM, turn **K3** for band dynamics or **SEL + K3** for Motion. Use **SEL + G4** for a looping guitar solo (12 bars in BLUES, 16 elsewhere). [Live controls](docs/QUICK.md#on-home) also cover breaks, drum solos, trading fours and meter changes.

**FULL is the default.** Each pass lasts 80 bars plus the count-in. Press **PLAY** to stop or cancel the count. For a repeating Verse after the four-bar Intro, turn Song Mode off with **SEL + E4**.

On HOME, hold **SEL** and tap white keys **1–6** for Intro, Verse, Pre-Chorus, Chorus, Bridge or Fill. The band switches together at the next bar. A manual section cue leaves Song Mode. BLUES uses twelve-bar Verse, Chorus and Solo sections with a quick change in Chorus and Solo. The standard form includes a 16-bar guitar solo after the second Chorus and a three-bar ending tailored to the genre. See [Live performance](docs/MANUAL.md#6-live-performance) for the order and bar counts.

| HOME display | Meaning |
|---|---|
| VERSE 03/08 | The band is playing bar 3 of 8 in Verse. |
| > PRE | Pre-Chorus comes next. |
| LOOP | This section repeats until you cue a change. |
| SONG | The 80-bar arrangement is running. FULL counts in again after Outro. REPEAT goes straight to Intro. |

![Painted Sky during Bridge, Fill and the final three bars of Outro](docs/img/rock-ending.png)

![BLUES 01 on bars 1, 5 and 9 of Verse and bar 2 of Chorus](docs/img/rock-blues.png)

## Factory arrangements

These are the starting tempo, kit and Verse keyboard part for piece 01 in each bank. See the [manual](docs/MANUAL.md) for scales, progressions and tempo ranges.

| Genre | Style | BPM | Kit | Keyboard | Part |
|---|---|---:|---|---|---|
| CLASSIC | Classic rock | 116 | Maple | Hammond | Chord and high reply |
| BLUES | Blues rock | 94 | Club | Upright | 12-bar shuffle or walking bass |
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

## I-ON SIDE-B

**The other side of I-ON Communications.**

We build things that have absolutely nothing to do with our day jobs. Music, instruments, gadgets, and whatever else catches our curiosity.

Because not everything has to be business.

## Project

[Build and test](BUILDING.md) · [Contribute](CONTRIBUTING.md) · [Report an issue](https://github.com/youlsaion/ROCK-1/issues)

## Credits and licence

[Distribution notices and patch credits](NOTICE.md) · [Licensing](LICENSING.md) · [GNU GPL v3](LICENSE)


ROCK-1 by Nate Park is based on [PERF-1 by deamonSLINKY](https://github.com/deamonSLINKY/PERF-1) at [0.16.3+ / 3492f6a](https://github.com/dagnazty/PERF-1/commit/3492f6a). PERF-1 is a fork of **HYP-1** by [RedtailWorks](https://www.redtail.works), itself a fork of **AMB-1** by Charles Vestal, built on the platform layer of **Felucca** by Leo Kuroshita (Hügelton Instruments) through X0X and FoMni. The inherited six-operator FM engine, its factory voices and the second-core work are from **Melodee** by Kerem Kilic (Ellic Studio); its synthesis is after **Dexed** by Pascal Gauthier, on MSFA by Raph Levien (Google). Several generator ideas (bass line modes, pad comping, ghost notes, the pluck's deja vu loop) follow **Tuna** by delirioux ([github.com/delirioux/tuna](https://github.com/delirioux/tuna), GPL-3.0), written afresh for this engine. The reverb is Jon Dattorro's plate ("Effect Design, Part 1", JAES 1997). The linked upstream repository preserves the development history. The idea of a browser emulator for FM-1 firmware comes from Groove OS by Peter Gombos (no code taken). The community reverse-engineering of the chip, [AL-255/FM-1-RE](https://github.com/AL-255/FM-1-RE), informed the hardware work, and the rescue route uses FM-1-transporter's protocol and kagaimiq's jl-uboot-tool.

GPL-3.0-only (`LICENSE`); the code's origins and the third-party material (fonts, the JieLi SDK) are in `LICENSING.md`. "M-VAVE" and "FM-1" are trademarks of their owners; ROCK-1 is independent firmware, not affiliated with or endorsed by them.
