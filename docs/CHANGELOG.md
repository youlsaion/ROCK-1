# ROCK-1 release notes

## 1.0.6 — One Amp. Full Band.

**One guitar amp. A whole band.** Plug your guitar into a Bluetooth guitar amp and send the backing band from your FM-1 to the same amp. You can also listen to Smart DJ on a Bluetooth speaker or headphones.

1. Put the receiver in audio pairing mode. On the FM-1, hold **GLO** and press **PLAY**.
2. For first pairing, turn **K1** right to scan. Choose a device with **K2** and press **SEL**.
3. Wait for **STREAMING**. Press **HOME** and then **PLAY** for the current song or **SEL + PLAY** for Smart DJ.

Use **K3** to line up the chord display with the sound. **K4** controls automatic reconnection. Bluetooth audio output is a hardware feature. Use wired audio for live JAM to avoid wireless delay.

**Switch speakers during playback.** Turn K2 and confirm with SEL. To pair a new receiver, select Scan again. Stop playback and let settings finish saving before powering off.

[Watch the 72-second demo](https://www.youtube.com/watch?v=rnqX1Rev0xg) · [Bluetooth setup](https://github.com/youlsaion/ROCK-1/blob/v1.0.6/docs/MANUAL.md#bluetooth-audio) · [Cheat Sheet](https://github.com/youlsaion/ROCK-1/releases/download/v1.0.6/ROCK-1-1.0.6-Cheatsheet.pdf)

**Tested on FM-1.** The hardware candidate completed 60 minutes of Smart DJ music over Bluetooth with no recorded PCM overflow, local packet queue drops, audio overruns or reconnects. Receiver latency and radio conditions vary. The release application differs from the tested candidate only in the two displayed version strings.

**Upgrade** — Back up your songs and JAM recordings before installing. Use the Install HTML in desktop Chrome or Edge and keep power and USB connected through restart.

## 1.0.5 — Play, Practice & Share

Heard something you like? Save the exact performance from Smart DJ. Find backing tracks by key, tempo or chord progression. Practice with an interactive guitar fretboard, then share your backing track with a QR code.

**Your band is just a scan away.**

- **Smart DJ** keeps the last ten performances in memory. Replay the song, star its source or save its sound choices and four seeds in a free My Songs slot. Seven DJ profiles and smoother changes of tempo and style keep the set moving.
- **Guitar** adds scale degrees on FM-1. Song Manager adds major and minor pentatonic, blues, full scale and arpeggio views, left-handed layout, alternate tunings and capo positions.
- **Quick Play** starts any library row. Filter by key, mode, BPM, Verse progression or difficulty. Random stays inside your results.
- **Share backing** generates a QR code locally. The mobile player opens on the song title and waits for Play Along. Older backing links still work.

To keep a DJ take, stop playback, hold SAVE, choose Recently Played and press SAVE. Turn SELECT to find the take, then press SAVE again. The copy stores the opening arrangement, sounds and seeds. Live JAM notes and later knob movements are separate. History clears at power-off.

Tested on a physical FM-1. The storage format is unchanged. Back up your songs before upgrading.

## 1.0.4 — Human Touch

- All nine bass tones have a more defined attack and stronger midrange. Muted and Upright sit closer to the other bass tones in level. Amp Grit and Soft OD have more drive.
- Automatic bass gains about 2 dB. Manual JAM uses the same revised tones without that extra boost.
- Factory Humanize now ranges from 25 to 35 by genre. Hold SEL and turn K1 on HOME to adjust it. Saved settings are preserved.
- Repeated sections get genre-specific drum accents, fills and bass responses. Listen for the build into a chorus and the lift into the last chorus.
- Automatic keys leave space for vocals and solos, keep common tones and answer in vocal gaps. Replaying the same arrangement with the same seed keeps the variations repeatable.
- Standard GM drum export distinguishes crash and ride from open hi-hat.
- Each of the two JAM slots now holds up to 2,200 notes. Existing JAM1 recordings and backups still load. Use the matching Song Manager and emulator for JAM2 recordings. Keep your original backup for downgrades.
- Retired unused FM resources to make room for larger recordings.

## 1.0.3 — Faster navigation and Band Mix

- **Turn SELECT** to move between nine main pages and the cover. **Hold SEL and turn SELECT** to open the current group’s details. HOME always returns to the chord chart.
- **Shape the band.** Tap ENV for Keys, LFO for VOX or Bass, and SEQ for Drums. Change the bass pattern and note length with K3 and K4. Drums K2 changes the entire kit.
- **Hold GLO for Band Mix.** The first four white keys mute Drums, Bass, Keys and VOX. The next four solo them. G4 clears track mutes and solos. A4 taps the tempo.
- **Hold HOME for eight settings pages.** Smart DJ and Set List share the same song source, sound options and WAIT flags. Start full songs with SEL + PLAY.
- **During installation** the loader displays “DO NOT UNPLUG” and “DO NOT POWER OFF” below the progress bar.

The legacy Perform screen and hidden game have left the main controls. SEL + EDIT opens Chords. The old Auto DJ pad now controls full-song Smart DJ. Existing song, JAM and controller mapping formats are unchanged.

The maintainer ran Smart DJ continuously for **over eight hours** on a physical FM-1 running v1.0.3. [Hardware checks](MEMORY.md).

## 1.0.2 — Better Band, Better Solos

- The band stays present when the singer drops out. Keys support the first Solo bar, drums hit harder and bass phrases vary by style, piece and four-bar group. BLUES keeps its twelve-bar form.
- Nine bass sounds have a clearer attack and a softer top end. Finger has more low end, Upright decays faster and older Bridge selections recall Pick.
- Repeated bass notes release before the next stroke. Timing accounts for swing, extra hits and approaches to the next chord. The keyboard, snare and hi-hats have more room ambience.

- Hold **SEL** and tap **ARP** for a five-fret neck in any section. Repeat to return to your page or tap **HOME** for the main screen. Choose Pattern A–E, scale or chord tones, cue timing and tempo with K1–K4.
- Aim for a green target when the chord changes. The guide favors thirds and sevenths. Choose a one-beat cue (default), two beats or Off. The compact FM-1 guide marks targets with paired green dots.
- Turn SELECT one click past JAM for the Midnight Stage cover with the firmware version and I-ON SIDE-B logo. PLAY and Smart DJ remain available.
- In PC Song Manager, **Guitar Practice → Land on** follows the next chord, including a return to loop A and a change of key.

The host engine rendered all 220 factory arrangements through their final Chorus. Smart DJ played continuously for about **5 hours 40 minutes** on a physical FM-1 with zero recorded crashes and zero missed audio buffers (XRUNs). See [test results](MEMORY.md).

## 1.0.1 — Guitar practice and shared backing tracks

- Follow current and next chords in Song Manager with five positions or the full 24-fret neck. Mark a loop, mute tracks and practice at increasing tempos.
- Share an editable backing link with the mixer and trainer settings. Private JAM takes stay on the source device.
- On FM-1 choose A–E, Solo / Always / Off, Trio and four- or eight-bar exchanges under GUITAR. FOOT adds CC 112–119.
- Compact the font data and guard single-bar Solo dynamics. The storage layout is unchanged.
- See the Midnight Stage cover while installing and on the second boot screen. The loader shows progress and continues updating if the LCD times out.

Tested on a physical FM-1. The [release checks](MEMORY.md) include the upgrade, stored songs and playback diagnostics.

## 1.0.0 — Band mix, Smart DJ and live performance

[Watch the 60-second ROCK-1 1.0 tour](https://www.youtube.com/watch?v=T1nXDHk6l-Y)

- The offline installer checks backup records and linked JAM pages before restoring. It offers a recovery copy, checks each USB reply and reads each record back before requesting a restart. The emulator also rejects incomplete long takes.
- All 24 keyboard sounds, bass, drums and the virtual singer have been revised and balanced for playing along.
- Fast drum repeats in MIDI now release the previous note before the next hit. The printed scale stays in the opening key during modulation. Click ROCK-1 in Song Manager to open the project on GitHub.
- The offline emulator and PC Song Manager use the 1.0 sound engine. Reopening a setlist in Song Manager now preserves SHUFFLE for all five DJ sources.
- Both web apps recognize two unrelated records left in shared FM-1 storage. Song Manager preserves them in the source library. The emulator asks before omitting them on import.
- Smart DJ defaults to SMART for genre-based sounds. Hold SEL on SET LIST and turn K2 for ORIGINAL or SHUFFLE. SMART and SHUFFLE alternate MALE and FEM.
- From HOME, tap LFO for Vocal and again for Bass. Turn K2 on either page. On Keyboard or Drums, hold SEL and turn ALGORITHM to change the sound or kit.
- The audio engine frees 2,048 bytes of buffer space and checks for late renders before resetting the ten-second counter. The [eight-hour Smart DJ test](MEMORY.md#smart-dj-on-the-10-release-candidate) on an FM-1 running optimized RC5 ended with zero crashes and zero XRUNs.

## 1.0.0-RC1 — Musical polish

- [VOX](VOX.md) sings lower in the Verse, sustains the Chorus and trades short phrases in the Bridge. Phrase endings leave room for a breath. Manual JAM keeps its original pitches and timing.
- The default band leaves space in the Verse and Bridge, builds through the Pre-chorus and varies Chorus accents by piece. Saved notes and the song file format are unchanged. A seed can sound different across engine versions.
- PC Song Manager protects short generated keyboard notes during MIDI export. A4 charts start at the song title even when the window was scrolled.
- Fixed a text buffer overrun when the DJ Groove display showed WITH THE CHORDS.
- [Catalog and export checks](RC1-CHECKS.md) cover all 220 factory arrangements. The maintainer subsequently play-tested RC1 on an FM-1.

## 0.9.9 — Rehearsal & Live (development build)

The maintainer completed a play test of 0.9.9-LIVE on a physical M-VAVE FM-1 before the RC1 changes.

- [PC Song Manager](PC-SONG-MANAGER.md#rehearsal-and-live-performance) adds A–B and section loops, count-in, Tempo Trainer, a five-part mixer and stereo WAV stems in a ZIP. MIDI and WAV honor the mix.
- [Set list](MANUAL.md#set-list) accepts both personal arrangements and genre pieces, with PC editing, verified transfer, WAIT cues and FOOT CC 110 / 111.
- Smart DJ adds GENRE, FAV, MY SONGS and SETLIST alongside ALL. Version 1.0 adds SMART as the default alongside ORIGINAL and SHUFFLE.
- Open a draft in the paired web emulator and send a saved performance back to the editor.

## 0.9.8 — Song Studio and external MIDI JAM

Smart DJ ran for [over eight hours on a physical FM-1](MEMORY.md#smart-dj-endurance-test) with zero recorded audio overruns or crashes on the v0.9.8 candidate.

- **Recovery** no longer counts a deliberate restart after a successful backup restore as a failed boot.
- **Web emulator** accepts external MIDI and editable song files. Import a song, play along and open the emulator backup in PC Song Manager.

The maintainer tested the updated Intros and compact stereo reverb on a physical M-VAVE FM-1. Earlier v0.9.8 tests covered the hi-hat count-in, custom song order, independent progressions and key changes.

- **Stereo reverb** adds ROOM, STAGE, PLATE and HALL. Use Space K3/K4 for level and size, then Reverb K1–K4 for type, damping, predelay and stereo width.
- **FULL mode fix** keeps the softer Intro attack without forcing every piece into the same keyboard and bass rhythm at DYNAM 50.
- **New Intros** give all 220 factory pieces their own opening parts for bass, keys and drums. Compare the keyboard opening on Painted Sky with the bass entrance on Liquid Sun. The [piece list](PIECES.md) describes the openings and transitions. Custom section lengths and chord edits still apply.
- **SAVE and My Songs** were tested on a physical FM-1. Tap SAVE on a genre piece to create a personal arrangement in the first free M slot. Further saves update that slot. Existing genre arrangements remain available. Saving a linked legacy JAM to a free slot reuses its recording space.

![SAVED M01 for Painted Sky, My Songs in Song Manager, and the saved take in M01](img/rock-save.png)

- **JAM SCALE** maps white keys to consecutive scale tones and black keys to separate pitches. C plays the root on seven-note scales. K2 controls the panel and K4 controls USB and Bluetooth.
- **External MIDI JAM** supports USB and Bluetooth keyboards. K4 selects FREE, SCALE or CHORD. Use CC64 for sustain and CC1 for vibrato.
- **A–B repeat** and **Tempo Trainer** let you rehearse a passage at progressively faster tempos.
- **VOX** recalls a four-bar hook in repeated Choruses. **Download WAV** renders the full band and JAM in Song Manager.
- The count-in now opens the hi-hat on the last beat of each bar. Hold HOME and turn SETTINGS K3 to switch between HIHAT and the original CLICK. The sound is saved across restarts.
- **Make unique** gives a single step its own progression. **Use shared chords** reconnects it. Repeated sections still share length.
- **Step key** transposes any occurrence by −6 to +6 semitones. Playback, the live guitar guide, chord sheets and MIDI follow the change. Existing JAM notes stay at their recorded pitches and times.

- Arrange up to 24 steps in **Song order**. Move, duplicate, insert or remove occurrences and loop the selected one.
- Edit chords across all eight sections. Set lengths, skip optional sections or match the Verse to its slots. The chart and MIDI refresh after edits.
- Open a connected My Songs slot with **Edit Song**. Update it with its linked JAM or save a new arrangement without the recording.
- Adjust the rhythm section, keys and VOX. **Make Another Take** varies the performance over the same progression. PC songs store their own singer and lock all four seeds.
- Save and reopen an editable **.rock1song** independently of library backups, MIDI and chord sheets.
- **Send to FM-1** creates a personal copy in an empty M01–M18 slot. The manager requests a backup download before writing and checks the stored bank and title afterward. No reboot is required.

## 0.9.7 — JAM Recorder, Solo Guide and PC Song Manager

The maintainer tested v0.9.7-frets on a physical M-VAVE FM-1, including a Smart DJ session of over eight hours. The release uses the same firmware source with the final version label.

- **JAM Recorder** captures VOX, KEYS and BASS from the FM-1 keys. Tap SAVE to keep your performance with the song. HOME shows a red note for an unsaved take and a blue note for a saved one.
- **Song Manager** opens when you hold SAVE while stopped. Copy songs with JAM, load personal versions, rename, reload, remove a recording or restore an arrangement. The 18 personal slots and 220 genre pieces share space for two recordings of up to 1,400 notes each.
- **PC Song Manager** opens on Saved. Load Song prepares one MIDI file with separate band and JAM tracks, a printable chart and a text chart. Sync FM-1 updates names without a restart.
- **Guitar Solo Guide** shows Pattern A across five frets on HOME during Solo. The root, current chord tones and passing tones have distinct markers. Chord names follow the key on FM-1 and in PC charts, MIDI labels and printouts.
- **PC playback** adds Play MIDI with ROCK-1 and GM sound options, bar navigation, Pause, Resume and Follow chart. The guide stays visible while scrolling. Choose Pattern A–E for practice and printing. Download MIDI always exports the complete performance.
- **USB and storage** support all seven bits of the object number during restore. Use a compatible backup tool to include JAM and custom titles. Full restores still require a restart.
- Effect buffers moved to free RAM. See [memory checks](MEMORY.md).

![The new recorder and HOME save indicators](img/rock-jam-recorder.png)

## 0.9.6 — Smart DJ & Live Jam

**Hold SEL and tap PLAY on HOME** to start Smart DJ with the current song. The band plays through the Outro, then moves to another song. All 220 pieces get a turn before the order repeats. Each song gets a fresh keyboard, bass, acoustic kit and singer, with small changes in brightness and Humanize.

![Smart DJ count-in, the DJ badge on HOME and the next song](img/rock-dj.png)

- **Watch the title.** HOME shows the genre and title during the count-in at the new tempo. With count-in off, the title appears above the chords for the first bar of the Intro.
- **Skip or go back.** Hold **OCT− / OCT+** for 0.6 seconds. Outside Smart DJ, the same controls follow regular piece order. Close FX and the drum sequencer first.
- **Stay on this song.** Press **SEL + PLAY** again to return to FULL, or **PLAY** to stop.
- **Play the lead.** Press **ARP** to open Jam. K1 starts on VOX at power-up and also selects KEYS or BASS. **LFO** opens Vocal and **SEQ** opens the first Drums page.

![Jam with the singer, keyboard or bass](img/rock-jam.png)

The maintainer tested the Smart DJ and Live Jam changes on a physical M-VAVE FM-1 using the v0.9.5-dj candidate. The unit reported `FM-1_821` after reboot. The v0.9.6 release uses the same firmware source with the final version label.

## 0.9.5 — My Songs

- HOME shows SAVED or EDITED next to the title. M01–M18 identify personal copies.
- Tap SAVE on any page to store the current arrangement. Hold SAVE while stopped for My Songs. SAVE no longer triggers breakdowns, builds or drops. SELECT chooses a slot. SAVE copies, PLAY loads and EDIT reloads the active arrangement.
- Personal songs use two new backup objects. Existing genre banks keep their original format.
- The maintainer tested v0.9.5 on a physical M-VAVE FM-1. The unit reported `FM-1_821` after reboot.

## 0.9.4 — Vocal profiles, favorites and Humanize

- **Choose a singer.** On Vocal, turn K2 for AAH, OOH, HUM, MALE, FEM, HUSKY or CHOIR. The FM-1 remembers the voice across songs and restarts. Leave the controls idle for a few seconds before switching off.
- **Keep a performance or try another.** K1 selects OFF, KEEP or RAND. Hold **SEL** and turn **K1** for a new vocal seed or **K3** for variation. Hold SEL alone for 0.8 seconds and release to mute or restore the voice.
- **Edit one track at a time.** Turn SELECT past Bass line for Vocal, then Seeds. On Seeds, K1 picks the highlighted track. K2 adjusts variation, K3 locks the seed and K4 sets its number. Use **Global → SAVE** to store the piece and its seeds.
- **Mark favorites.** With FX closed, press **HOME + SAVE** to toggle the gold star. Hold **HOME** and turn **PRESETS** to browse favorites across genres.
- **Adjust Humanize.** On HOME, hold **SEL** and turn **K1** for timing and touch variation. The extra timing offsets leave the first step of each bar and the kick anchored.
- **Find VOX faster.** BASS and VOX have separate, fixed tabs. Press **ARP** for Jam.

**Upgrading from v0.9.3** · GEN is now RAND, SESS is KEEP and ORIG is OFF. The former Variation, Locks and Take IDs pages share one Seeds page. On first startup the opening piece supplies the voice. Later K2 choices are saved globally.

**Verification** · The maintainer tested the 0.9.3-voxmem release candidate on a physical M-VAVE FM-1. The unit reported `FM-1_821` after reboot. The v0.9.4 package was rebuilt from the same firmware sources with the release version and passed automated tests. The host tests cover all 220 pieces, 16 live change positions, 7,392 chord previews, the two VOX pages, seed recall, favorites, older settings records and voice persistence after a simulated reboot.

## 0.9.3 — VOX and independent takes

- **Hear a new lead in Verse.** VOX follows the chord chart with a wordless, synthesized melody. Try AAH, OOH and HUM. Connected notes glide, and longer notes develop a gentle vibrato.
- **Make space for your guitar.** Hold **SEL** alone for **0.8 seconds**, then release to mute VOX. Repeat to bring it back. Use **N** in the browser. SEL combinations still work.
- **Keep a take you like.** GEN picks a new unlocked take on PLAY and each full-song repeat. SESS keeps the vocal take while the backing varies slightly. ORIG restores the three-part arrangement.
- **Control each track.** Turn SELECT past Bass line for Vocal, Variation, Locks and Take IDs. Lock individual takes and use Global → SAVE to store the piece. [Read the VOX guide](VOX.md).
- The new touch variation affects drum accents, bass attack and keyboard touch. The keyboard eases back while the lead is audible.
- The 0.9.2-VOX3 development build was installed on a physical M-VAVE FM-1. After reboot the device reported `FM-1_821` over USB. The v0.9.3 package was rebuilt and verified with automated tests.

## 0.9.2 — Practice loops and twelve-bar blues

- Introduce the I-ON SIDE-B startup screen and the new live cheat sheet.
- The maintainer tested the 0.9.1-sideb candidate on a physical M-VAVE FM-1. The release package was rebuilt with the 0.9.2 version label. USB identity remains `FM-1_821`.

- Use twelve-bar BLUES rounds with a quick change in Chorus and Solo. Keep the factory Walk or Riff bass through these sections and align the fills with the turnaround.
- Recall the last genre and piece played. Browsing while stopped and cancelling a count-in leave the previous selection intact.
- Start on HOME with playback stopped. Choose a genre and piece, then press PLAY for the count-in.
- Map HOME to TEMPO, KEY, DYNAM and SONG. Default to FULL with a fresh count-in after Outro. REPEAT skips the count between passes. VERSE, CHORUS and SOLO loop one section. Use SEL + E4 for a repeating Verse after Intro. Changing genre or piece preserves the current mode during playback and while stopped, including changes queued with SEL + PRESETS.

## 0.9.1 — Band feel and MIDI foot control

- Give each genre its own timing and articulation. Rotate drum fills, vary bass approaches and refine factory chord choices, especially in pieces 04 and 08.
- Add Fuzz and Upright bass, refine Finger and Bridge and preserve the previous bass slot mappings.
- Refine keyboard touch, Suitcase tremolo, rotary organ movement, tape drift and acoustic drum transients.
- Add [MIDI foot control](MANUAL.md#midi-foot-controllers) for transport, sections, fills, breaks, solo extensions, endings and expression.

The maintainer tested the development build (0.9.0-dev) on an M-VAVE FM-1. The device reported FM-1_821 after reboot. The versioned release was rebuilt and checked against all 220 arrangements and 7,392 chord previews. Controller tests used simulated MIDI messages. A physical foot controller has not been verified.

## 0.9.0 — Live Band

- Power-on and local PLAY default to a one-bar count-in with four clicks in 4/4.
- Turn K3 for Band Dynamics and hold SEL while turning it for Motion.
- Song Mode adds a 16-bar guitar solo after the second Chorus. Genre-specific hits and chord choices shape the three-bar ending.
- Cue a break, stop time, half or double time, a drum solo or trading fours from HOME.
- Choose one of six meters while stopped. The count-in follows the meter.
- The opening screen uses a new LCD-resolution guitar.

The maintainer tested the Live Band candidate on a physical M-VAVE FM-1. The v0.9.0 build passed the installer checks, all 220 song arrangements, six meters, 16 live change positions and 7,392 chord previews.

## 0.8.0

- On BPM, SEL + F4 selects a 1-, 2- or 4-bar count-in or switches it off. PLAY cancels the count. External MIDI starts stay immediate.
- SEL + OCT− / OCT+ transposes the band and chart by semitones. SEL + A4 reverses the current transpose steps.
- Each of the 220 pieces now has one of five Intro arrangements. Painted Sky begins with a chord. Only 23 pieces open with an arpeggio.
- Drum fills lead into section changes. Bass pickups anticipate the next root, and keyboard voicings keep common tones and leave room for the bass.
- Fixed a live piece change that could count a partial bar as bar one and skip the fourth Intro chord.
- Automated tests covered all 220 pieces, 16 change positions within a bar and 7,392 chord previews. The maintainer tested v0.8.0 on a physical M-VAVE FM-1.

## 0.7.2

- Power-on now selects PSYROCK 01, Painted Sky. Stored edits for that slot survive a restart.
- Playback opens with a four-bar Intro and repeats Verse. Cue Intro, Verse, Pre-Chorus, Chorus, Bridge or Fill with SEL and white keys 1–6. The rhythm section, keyboard and chord chart follow the cue together.
- SEL + E4 on HOME toggles a 64-bar Song Mode with a three-bar Outro and automatic stop. Manual section cues leave Song Mode.
- HOME shows the section, bar count, next section and active chords. The eight group tabs keep their positions as you turn SELECT.
- The maintainer installed and tested v0.7.2 on an FM-1. The device returned FM-1_821 after restart. Automated tests covered the opening, manual cues and full song for all 220 pieces.

## 0.7.1

- Use FM-1_821 for the package and both USB identity replies. Check the boot screen for the version.
- Recognize UC25HQ80 and P25Q80 chips in the application. Unknown chips retain the RAM-only fallback.
- Tested on a physical FM-1 from stock V15 and custom firmware. Switching back to SLOOP 2.8.5 was successful. Both MIDI identity queries returned FM-1_821.

## 0.7.0

- HOME shows the generated progression from the first chord. With Loop off it shows three upcoming changes. The next chord in variation mode is chosen before it plays.
- The boot sequence shows the guitar, the project credit (now I-ON SIDE-B), youlsa@i-on.net and the PERF-1 base revision.
- The maintainer flashed and tested this build on the M-VAVE FM-1. Its firmware identity is `FM-1_7000700`.

## Earlier ROCK-1 development

The first six builds introduced the three-track arrangement, 22 rock genres, 220 piece titles, acoustic-style drum kits, bass guitar tones, keyboard parts and the HOME chord chart. The former Acid and Pluck slots remain silent for compatibility.

ROCK-1 started from [PERF-1 revision 3492f6a](https://github.com/dagnazty/PERF-1/tree/3492f6a), after the 0.16.3 release. The [upstream history](https://github.com/dagnazty/PERF-1/blob/3492f6a/docs/CHANGELOG.md) covers earlier development.
