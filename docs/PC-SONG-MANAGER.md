# ROCK-1 PC Song Manager

[Open PC Song Manager](https://youlsaion.github.io/ROCK-1/manager/) in desktop Chrome or Edge. For offline use, [download the ZIP](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.7/ROCK-1-0.9.7-PC-Song-Manager.zip), extract it and open **ROCK-1-Song-Manager.html**. Both versions run the ROCK-1 engine locally. Your songs stay on your computer.

**v0.9.7** · The maintainer tested this build on a physical FM-1.

## Choose a source

- **Connect FM-1** loads the connected device's saved arrangements, titles, favorites, setlist, personal copies and JAM performances. Save pending edits, close other MIDI tools and allow MIDI with SysEx. Use one connected FM-1 running ROCK-1 v0.9.7.
- **Open backup** loads a local ROCK-1 `.p1bak` file. You can work without USB. A backup only contains the data the installer captured.
- **Saved** opens by default and shows saved arrangements, personal copies and pieces with JAM takes. When the library is empty, click **Browse all songs**. Choose **All songs** to browse all 220 genre pieces and any personal copies. Filter by genre, Saved, My Songs, JAM takes, Favorites or Setlist. A blue **♪ 70** badge means the JAM take contains 70 recorded notes. Search checks both the original and edited title.

![Saved opens with six songs in this example. A blue note beside M01 shows 53 JAM notes.](img/rock-pc-manager.png)

## Rename a song

1. Select the song. An M number refers to a personal copy. Renaming the copy leaves the genre piece alone.
2. Click **Rename**, enter up to 12 printable ASCII characters and click **Apply**. **Use original** clears the custom title when you apply it.
3. Click **Save edited backup** to keep a local copy. Changes remain in the browser tab until you save them or sync them. Keep the original backup too.
4. To sync, start from **Connect FM-1** on v0.9.7 or later, make the edits and click **Sync FM-1**. The manager compares device data with its initial read. If the saved library changed, it stops before writing. Save your local edits as a backup and read the device again.
5. Keep USB connected. The manager sends only the title bank and reads it back. Look for **NAME UPDATED** on the FM-1 and **✓ Synced** on the PC. You can rename another song immediately. Click **Disconnect** before using another MIDI tool.

![The new title Desert Drive is staged on the PC. Sync FM-1 is available.](img/rock-pc-rename.png)

![After the title is verified, the PC shows Synced and the device stays connected.](img/rock-pc-sync.png)

These examples use an FM-1 backup and a simulated USB connection. The example rename leaves the physical library unchanged.

The band can keep playing on hardware that supports seamless flash writes. If the FM-1 is busy, close the device rename editor, stop recording or playback, then click **Sync FM-1** again. Your staged titles stay on the PC. A full backup restore through the installer still requires a restart.

The v0.9.7-song and v0.9.7-pc builds support reading and export in this manager. Live sync requires v0.9.7 or later. Sync is deliberately unavailable for a file opened from disk so another device's titles cannot replace your library.

## Export one performance

Select a song and click **Load Song**. The offline engine runs one FULL arrangement through the Outro without a count-in. It uses a repeatable seed. The chart and MIDI refer to the same pass. A live RAND performance can differ. The FM-1 saves the arrangement and JAM notes, not a recording of every generated event.

| Button | Result |
|---|---|
| Play MIDI / Pause / Resume / Stop | Listen on your PC before downloading. Choose **ROCK-1** (default) or **GM** beside Play MIDI. Switching engines restarts playback from the beginning. |
| Download MIDI | Standard MIDI file, type 1, 96 ticks per quarter. Includes tempo, meter, section markers, chord text and separate tracks for the band and any recorded JAM parts. |
| Print / PDF | Use the browser print dialog to print or save a PDF. Choose A4 and disable headers and footers. |
| Chord sheet | UTF-8 text chart with section names and numbered bars. An @ number marks a change within the bar. |

**ROCK-1** runs the firmware sound engine on your PC with the song's instrument settings. **GM** plays the exported MIDI file through the bundled WebAudio TinySynth synthesizer. Both work offline and include recorded JAM parts. The selector affects playback only. Your DAW may use different sounds.

Recorded voices replace the corresponding automatic parts, including rests. JAM pitches follow the song key and instrument register. A linked take supplies the meter. Other songs use 4/4 because the live meter control is temporary. If a recording extends beyond the Outro, its remaining notes stay in the MIDI. Synth timbre, effects, bends and live knob movements are not encoded. Your DAW or General MIDI player supplies the sounds.

Click any bar to start from its first beat, even while paused. You can also focus a bar with Tab and press Enter or Space. **Pause** holds your exact position. **Resume** continues from there. **Stop** resets the preview. The first jump to a later bar can take a few seconds with ROCK-1. Downloads always include the full arrangement.

The current bar turns yellow. The line below it shows progress through the bar. When a bar contains several chords, the active one is underlined. The controls show the section, bar number and chord. Clear **Follow chart** to scroll freely while the highlight keeps moving. Turn it back on to return to the current bar. Playback indicators stay off the printed chart.

![Playback paused on Am at bar 45 of Wrong Exit](img/rock-pc-solo.png)

## Play a guitar solo

The Solo Guide stays below the playback controls as the chord chart scrolls. Its heading and first line give the song's mode and notes. **Base** identifies the pentatonic fingering. **Extra notes** lists the small dots that extend it. For example, Dirty Wah in Eb Dorian adds F and C to Eb minor pentatonic. Its chart uses DbM7 throughout, including the printed chart, text export and MIDI chord labels.

The guide starts on **Pattern A**. Choose **Pattern A–E** beside Solo Guide to explore the five connected pentatonic positions. Each diagram spans five frets. The upper note on each string becomes the lower note of the next position. Shapes above fret 17 move down an octave. Switching positions keeps playback running. **Print / PDF** uses your current selection. The FM-1 stays on Pattern A.

In A Dorian, Pattern A spans frets 4–8. The main pentatonic shape stays on frets 5–8. Fret 4 adds B on the G string and F# on the D string. Smaller dots can also show notes from the adjacent position.

The diagram uses standard tuning, with high E at the top. Follow the two large dots on each string. In Pattern A on low E, the minor root sits under your index finger and the major root under your little finger. Smaller dots add notes from the piece. Blues uses minor pentatonic with the flat fifth in purple. During playback, teal highlights chord tones within the guide. The gold ring marks the key center. The fingering stays fixed through chord changes.

**Print / PDF** always prints the stable scale diagram with filled roots and a list of target notes for each Solo chord. An **×** marks a scale note one semitone above the current chord's root, major third or perfect fifth, unless it belongs to the chord. Try it as a passing tone. For example, A can rub against G# over E major, then become a target over D major.

![Pattern C for the same Am chord](img/rock-pc-pattern-c.png)

For a paper copy like the example below, return to Pattern A before printing. The printed guide stays readable without the playback colors.

![Top of the printed Wrong Exit chart with Pattern A and Solo chord targets](img/rock-pc-print.png)

## Build and check

Run `python tools/song_manager.py` with clang and wasm-ld available, or use `python tools/song_manager.py --zig PATH_TO_ZIG`. The standalone file appears in `build/manager/`. Use `--pack-only` after changes limited to the web interface. Run `node tests/song_manager_test.cjs` to check the engine, MIDI output and simulated USB name sync.
