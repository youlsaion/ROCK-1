# ROCK-1

**A rock backing band for the M-VAVE FM-1** · Latest release **v1.0.0** · [Nate Park](mailto:youlsa@i-on.net) · I-ON SIDE-B

Pick a song, press **PLAY** and grab your guitar. ROCK-1 plays drums, bass and keys while you follow the chords on screen. Choose from **220 songs in 22 rock styles**, from a twelve-bar blues shuffle to thrash metal.

**[Play in your browser](https://youlsaion.github.io/ROCK-1/emu/)** · **[Download v1.0.0](#downloads)** · **[Open PC Song Manager](https://youlsaion.github.io/ROCK-1/manager/)** · **[Cheat sheet (PDF)](docs/ROCK-1-Cheatsheet.pdf)**

<p align="center">
  <a href="https://www.youtube.com/watch?v=T1nXDHk6l-Y">
    <img src="docs/img/rock-1-1.0-thumbnail.jpg" width="640" alt="ROCK-1 1.0 video thumbnail — Your band in an FM-1"><br>
    <strong>▶ Watch ROCK-1 1.0 in 60 seconds on YouTube</strong>
  </a>
</p>

## Play, practice and record

- **Play a full song.** Follow the band from Intro to Outro, cue a section live or loop the guitar solo. The fretboard highlights chord tones as the chords change.
- **Add a singer.** VOX generates a synthesized melody over the band. Keep a line you like or try a different voice and melody.
- **Record a JAM.** Press **ARP** to play vocals, keys or bass on the FM-1. Save your performance with the song.
- **Export to your DAW.** PC Song Manager turns the arrangement and your JAM into one multitrack MIDI file. Print a chord sheet with a guitar scale guide.
- **Just listen.** Press **SEL + PLAY** for Smart DJ. Shuffle the library, a genre, favorites or My Songs, or play a setlist in order.

![Chords on HOME](docs/img/rock-home.png) ![Five-fret Solo Guide with chord tones and passing notes on the FM-1](docs/img/rock-solo-live.png)

[Quick start](docs/GUIDE.md) · [Controls](docs/QUICK.md) · [Full manual](docs/MANUAL.md) · [Song library](docs/PIECES.md) · [VOX](docs/VOX.md) · [JAM Recorder](docs/JAM-RECORDER.md) · [PC Song Manager](docs/PC-SONG-MANAGER.md)

## New in v1.0.0

The [1.0 release](docs/CHANGELOG.md) updates all 24 keyboard sounds, bass, drums, vocals and the band mix. Smart DJ now picks sounds to suit the genre by default. Tap **LFO** to switch between Vocal and Bass. Rehearse with the [PC mixer and trainer](docs/PC-SONG-MANAGER.md#rehearsal-and-live-performance), export individual tracks or build a [16-song set](docs/MANUAL.md#set-list) with stops between songs.

The optimized release candidate ran [over eight hours of Smart DJ on an FM-1](docs/MEMORY.md#smart-dj-on-the-10-release-candidate) with no recorded crashes or missed audio buffers.

- **Write your own songs.** Arrange sections in [PC Song Manager](docs/PC-SONG-MANAGER.md#arrange-a-song), give Verse 2 different chords or change key for the final Chorus. Send the song to your FM-1 or download a stereo WAV.
- **Jam on an external keyboard.** Connect over [Bluetooth MIDI](docs/MANUAL.md#wireless-jam) or [USB](docs/MANUAL.md#wired-usb-keyboard). Play freely or follow the song’s scale or chords.
- **Practice tricky passages.** [Loop a passage](docs/MANUAL.md#6-live-performance) and let Tempo Trainer raise the tempo as you repeat it.
- **Hear a different opening.** Some songs open with bass alone, others with a sustained keyboard chord or a tom pickup. Choose Room, Stage, Plate or Hall [reverb](docs/MANUAL.md#stereo-reverb).

![The last Chorus of Pedalboard moves up two semitones. Verse 2 uses unique chords.](docs/img/rock-pc-lift.png)

## Downloads

[ROCK-1 v1.0.0 release notes](https://github.com/youlsaion/ROCK-1/releases/tag/v1.0.0) · [SHA-256 checksums](https://github.com/youlsaion/ROCK-1/releases/download/v1.0.0/SHA256SUMS.txt)

| Download | How to use it |
|---|---|
| [FM-1 installer](https://github.com/youlsaion/ROCK-1/releases/download/v1.0.0/ROCK-1-1.0.0-Install.html) | Open the downloaded HTML file in Chrome or Edge. The firmware is included. |
| [Offline Studio](https://github.com/youlsaion/ROCK-1/releases/download/v1.0.0/ROCK-1-1.0.0-Offline-Studio.zip) | Extract both folders together for direct transfer between Song Manager and the emulator. |
| [PC Song Manager](https://github.com/youlsaion/ROCK-1/releases/download/v1.0.0/ROCK-1-1.0.0-PC-Song-Manager.zip) | Extract the ZIP and open **ROCK-1-Song-Manager.html** in desktop Chrome or Edge. |
| [Cheat Sheet PDF](https://github.com/youlsaion/ROCK-1/releases/download/v1.0.0/ROCK-1-1.0.0-Cheatsheet.pdf) | Print the one-page control guide. |
| [Web emulator](https://github.com/youlsaion/ROCK-1/releases/download/v1.0.0/ROCK-1-1.0.0-Emulator.html) | Open the standalone HTML file and click **Switch on**. No hardware required. |
| [Firmware package (.fwsc)](https://github.com/youlsaion/ROCK-1/releases/download/v1.0.0/ROCK-1-1.0.0.fwsc) | Choose this file if you already use a compatible FM-1 updater. |

**M-VAVE FM-1 only.** Back up your pieces before flashing. Keep power and USB connected until the installer confirms the restart. See [installation and recovery](docs/MANUAL.md#1-installation-and-recovery).

[Hardware compatibility](docs/MANUAL.md#hardware-compatibility) · [Version history](docs/CHANGELOG.md)

## I-ON SIDE-B

**The other side of I-ON Communications.**<br>
Because not everything has to be business.

## Project

[Build and test](BUILDING.md) · [Contribute](CONTRIBUTING.md) · [Report an issue](https://github.com/youlsaion/ROCK-1/issues)

## Credits and licence

[Distribution notices and patch credits](NOTICE.md) · [Licensing](LICENSING.md) · [GPL-3.0-only](LICENSE)

ROCK-1 by Nate Park is based on [PERF-1 by deamonSLINKY](https://github.com/deamonSLINKY/PERF-1) at [0.16.3+ / 3492f6a](https://github.com/dagnazty/PERF-1/commit/3492f6a). M-VAVE and FM-1 are trademarks of their owners. ROCK-1 is independent firmware with no affiliation or endorsement.

<details>
<summary>Upstream projects and acknowledgements</summary>

PERF-1 is a fork of **HYP-1** by [RedtailWorks](https://www.redtail.works), itself a fork of **AMB-1** by Charles Vestal, built on the platform layer of **Felucca** by Leo Kuroshita (Hügelton Instruments) through X0X and FoMni. The inherited six-operator FM engine, its factory voices and the second-core work are from **Melodee** by Kerem Kilic (Ellic Studio). Its synthesis is after **Dexed** by Pascal Gauthier, on MSFA by Raph Levien (Google). Several generator ideas (bass line modes, pad comping, ghost notes, the pluck's deja vu loop) follow **Tuna** by delirioux ([github.com/delirioux/tuna](https://github.com/delirioux/tuna), GPL-3.0), written afresh for this engine. The reference renderer retains Jon Dattorro’s plate ("Effect Design, Part 1", JAES 1997). The local FM-1 build uses a compact stereo reverb with four profiles. The linked upstream repository preserves the development history. The idea of a browser emulator for FM-1 firmware comes from Groove OS by Peter Gombos (no code taken). The community reverse-engineering of the chip, [AL-255/FM-1-RE](https://github.com/AL-255/FM-1-RE), informed the hardware work, and the rescue route uses FM-1-transporter's protocol and kagaimiq's jl-uboot-tool.

</details>
