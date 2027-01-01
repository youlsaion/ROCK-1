# ROCK-1 quick reference

<!-- footer: ROCK-1 v1.0.6 · I-ON SIDE-B · youlsa@i-on.net -->

[Watch the 72-second ROCK-1 1.0.6 tour on YouTube](https://www.youtube.com/watch?v=rnqX1Rev0xg)

**[Bluetooth Audio](MANUAL.md#bluetooth-audio) on the FM-1** — Put the speaker in pairing mode. Press **GLO + PLAY**, turn **K1** right, choose with **K2** and press **SEL**. Wait for **STREAMING**. Use wired output for live JAM.

## On HOME

ROCK-1 waits for **PLAY** with the last piece or My Songs slot selected. First use opens PSYROCK 01, Painted Sky. Press **PLAY** for the current song or **SEL + PLAY** for Smart DJ.

**FULL** repeats the arrangement with a count-in. **REPEAT** skips the count between passes. **03/08** means bar 3 of 8. **>** points to the next section. **LOOP** means it repeats. Factory BLUES pieces use 12-bar Verse, Chorus and Solo sections.

| Control | Action |
|---|---|
| Hold SEL alone for 0.8 s, then release | Mute or restore VOX. Use N in the browser. |
| PLAY | Start, stop or cancel the count-in |
| SEL + PLAY | Start Smart DJ or return to FULL |
| GLO + PRESETS | Change genre |
| SELECT past JAM | Show the cover and version. Turn left once for JAM or tap HOME for chords. |
| SEL + ARP | Toggle the full-screen guitar neck (v1.0.2). Tap HOME to go to the main screen. |
| HOME + SAVE | Hold HOME first, then tap SAVE to toggle the favorite star. |
| HOME + PRESETS | Browse favorites in either direction across all genres |
| SEL + K1 | Turn K1 on HOME to adjust Humanize (0–100). Factory defaults vary by style from 25 to 35. Feel K4 adjusts the same setting. |
| PRESETS | Select piece 01–10 or browse the active Set list |
| SEL + PRESETS | During playback, queue a piece for the next bar |
| K1 TEMPO / HOME + SELECT | Adjust tempo |
| K2 KEY | Shift the band by semitones |
| K3 DYNAM / SEL + K3 | Band dynamics / Motion |
| K4 SONG | FULL (default), REPEAT, VERSE, CHORUS or SOLO |
| SEL + HOME | Switch between chord names and degrees |
| EDIT | Advance on the next bar or immediately while stopped |
| Hold EDIT | Verse progression. White keys 1–8 select slots. K1–K4 set degree, type, bars and playback |
| REC | Freeze or release the chord |
| SEL + white keys 1–6 | Queue Intro, Verse, Pre-Chorus, Chorus, Bridge or Fill |
| SEL + E4 (white key 7) | Toggle Song Mode. From FULL on factory pieces, play Intro then loop Verse |
| SEL + G4 (9) | Loop Solo at its configured length |
| SEL + B4 (11) / C5 (12) | One bar of rest / one downbeat hit then rest |
| SEL + D5 (13) | Cycle normal, half and double time |
| SEL + E5 (14) / F5 (15) | Four bars of drums / trade fours or eights with Keyboard |
| SEL + G5 (16) | Cycle meter while stopped |
| SEL + F4 (white key 8) | Cycle count-in for the next PLAY start through Off, 1, 2 or 4 bars |
| SEL + OCT− / OCT+ | Transpose the piece by one semitone on Tempo |
| SEL + A4 (white key 10) | Undo the current sequence of transpose steps |
| GLO (Set List) | K1 slot, K2 genre or My Songs, K3 piece or M slot, K4 Play for live navigation |
| SEL held on Set list | K1 DJ source, K2 SMART / ORIGINAL / SHUFFLE, K3 AUTO / WAIT on arrival |
| FOOT CC 110 / 111 | Previous / next song. CC 102 resumes a WAIT cue |
| Hold GLO | Band Mix · F3–B3 mute · C4–F4 solo · G4 all on · A4 tap tempo |
| Hold HOME | Settings · K3 count sound · K4 bars · three clicks right for Smart DJ |
| FX | Effects · hold for details |
| ARP | Jam K1 selects VOX (startup default), KEYS or BASS. K2 selects the key layout and K3 shifts octaves |

Use SEL shortcuts on HOME with FX closed. Count-in defaults to one bar, three closed hi-hats and one open hi-hat in 4/4. Hold HOME and use SETTINGS K3 to choose HIHAT or CLICK. The sound is saved across restarts. The number of bars resets to one at startup. Press PLAY during the count to cancel. External MIDI starts skip the count.

Hold **SEL** and tap white key 1–6 to loop a section, or hold the key for a temporary change. Manual selection exits Song Mode. Return to **FULL** with K4.

**Smart DJ** shuffles ALL, GENRE, FAV or MY SONGS. SETLIST plays in order. SMART (default) varies sounds within the genre. ORIGINAL keeps saved sounds. SHUFFLE uses the full bank. Look for **DJ** and the title during the count or first Intro bar. Each new count uses the incoming tempo. Hold **OCT− / OCT+** for 0.6 s for previous / next. Outside shuffle, these holds follow normal piece order. Close FX and leave the sequencer first.

**Keep a DJ take.** Stop, hold SAVE, choose Recently Played and press SAVE. SELECT browses ten entries. PLAY restarts a song, GLO stars it, SAVE keeps the starting sounds and seeds in a free My Songs slot. K1 chooses the next DJ profile. History clears at power-off.

## Repeat a passage

On HOME, play FULL or REPEAT with internal clock and Smart DJ off. Then hold **SEL** and tap black key **1** for the first bar, **2** for the last bar and **3** to clear. For speed practice, hold **HOME**, turn SELECT one step right and set **Start / Target / BPM step / Passes**. Step OFF keeps the song tempo. [Live performance](MANUAL.md#6-live-performance)

## Play a MIDI keyboard

**Bluetooth** — Turn on both devices, press **ARP on the FM-1** and wait for **BT ON**. Use **K1** for VOX, KEYS or BASS. Play alone or press **PLAY** to join the band. If **BT...** persists, disconnect other hosts and make sure the keyboard advertises BLE MIDI.

**USB** — Connect a class-compliant USB MIDI 1.0 keyboard, press **ARP** and wait for **USB ON**. Use a powered hub if needed. USB takes priority over Bluetooth. Both record with **REC**. [Wireless and USB setup](MANUAL.md#wireless-jam)

K4 sets the external layout. FREE and SCALE work on all voices. CHORD is for KEYS and BASS. In SCALE, middle C plays the root and the white keys play successive scale notes. Use K2 for the same layout on the FM-1. CC64 sustains notes and CC1 adds vibrato. In SCALE, the brightest LEDs show the chord root. Unlit keys are still playable.

---

## Record a JAM

| Control | Action |
|---|---|
| ARP → K1 | Choose VOX, KEYS or BASS |
| REC in Jam | Clear A–B first. Record after the count or join a running song. Tap again to finish |
| PLAY during recording | Stop both. NEW or a red note means unsaved |
| Release keys → SAVE | Check the M number and blue note. Saving on a linked M slot replaces its old take |
| From stop → HOME → PLAY | Hear the recording with the band from the start |
| SEL + REC in Jam | Mute or restore the recording |

**REPLACE TAKE?** REC again discards the unsaved take. **JAM MEMORY FULL** means both 2,200-note slots are occupied. SELECT picks a take to replace. SAVE twice confirms. HOME cancels. [Recording guide](JAM-RECORDER.md)

## Edit and save

**Turn SELECT** · HOME · KEYS · BASS · VOX · DRUMS · SPACE · MIXER · SET LIST · JAM · cover

Hold **SEL** and turn **SELECT** for details. Release SEL to move between groups.

| Control | Action |
|---|---|
| ENV | Keys. Hold ENV for Envelope, hold EDIT for Progression, SEL + EDIT for Chords |
| LFO | Toggle Vocal / Bass. Hold LFO on Vocal for Seeds |
| LFO twice from HOME | Bass · K1 level · K2 sound · K3 pattern · K4 length |
| Hold LFO on Bass | Bass Line · K1 Cutoff · K2 Resonance · K3 Move · K4 Glide |
| Seeds K1 / K2 / K3 / K4 | Track / Variation / Lock / Seed |
| Vocal SEL + K1 / SEL + K3 | New vocal seed / Vocal variation |
| Vocal K1 / K2 | RAND, KEEP or OFF / AAH, OOH, HUM, MALE, FEM, HUSKY or CHOIR |
| Vocal K2 on FM-1 | Ordinary pieces share a voice. PC-created songs recall their own singer. Tap SAVE to keep edits |
| Vocal K3 / K4 | Level / ON, MUTE or SOLO |
| SEQ | Drums · K2 kit. Hold SEL and turn SELECT for Kit, Feel and advanced editing |
| SEL + ALGORITHM | Change the sound or whole kit. Also use Keyboard K3, Bass K2 or Vocal K2 |
| Hold SEQ | Drum sequencer. OCT− / OCT+ selects a lane. White keys toggle steps 1–16 |
| FX tab → Space | K3 Reverb level · K4 Size |
| Space → SEL + SELECT → Reverb | K1 Room / Stage / Plate / Hall · K2 Damping · K3 Predelay · K4 Width |
| Tap SAVE | Save a genre piece and JAM to the first free My Songs slot. On M01–M18, update that slot |
| Stop → hold SAVE for 0.6 s | Open SONG MANAGER. SELECT chooses an action and SAVE opens it |
| Save As → SELECT → SAVE | Copy with JAM. Replacing an occupied M slot also replaces its linked JAM |
| My Songs → SELECT → PLAY | Load the selected copy. Press PLAY again to start |
| Rename | SELECT moves, K1 changes a character, EDIT clears and SAVE stores |
| Reload | Discard pending song edits and unsaved JAM after confirmation |
| Delete JAM | Keep the arrangement. Discard new JAM instead restores the previous take |
| Restore Original | Reset a genre arrangement and keep its recording |

### Guitar solo

**Full screen (v1.0.2)** — Hold **SEL** and tap **ARP**. Repeat to return to your previous page. In the emulator use **N + P**. K1 selects Pattern A–E, K2 cycles SCALE / TONES / DEG / ARP DEG, K3 sets LAND to OFF, 1 BEAT or 2 BEATS and K4 controls tempo. Play a green target as the next chord arrives. Tap **HOME** to exit.

**Play with the band.** Try CLASSIC 01 with HOME K4 on SOLO and K3 at 50. The keys start in bar one. Listen for changes in the bass every four bars. Set HOME K4 back to FULL to play the whole song.

**Regular HOME guide** — Set HOME K4 to **SOLO** to loop the Solo. Hold HOME until Settings opens, release it and turn SELECT two clicks right to GUITAR. K1 chooses A–E, K2 shows the guide in Solo, always or never, K3 selects FULL or TRIO and K4 chooses fours or eights for SEL + F5. The ring marks the tonic, orange marks the chord root, blue marks other chord tones and × suggests a passing note.

### PC Song Manager

- **+ New Song** starts from a style. **Edit Song** opens a library arrangement.
- **Song order** → drag, duplicate or insert up to 24 steps. Repeats share **Length**.
- **Verse 2 → Make unique** changes only its chords. **Use shared chords** links them again.
- **Chorus → Step key → +2 st** raises this occurrence by a whole tone. The next step uses its own setting.
- Verse **Auto** follows the slot lengths. **Off** skips a section. **Restore default order** clears unique chords and step keys.
- **Load Song** → select a step → click its loop button. Edits refresh the chart and MIDI.
- **Save song** stores the arrangement only. **Save backup** includes JAM.
- Stop and **Connect FM-1**. **Send to FM-1 / Save As** uses a free slot without JAM. **Update Mxx** keeps the take.

Start in **All songs**. **Connect FM-1** opens **Saved on FM-1**. **Open backup** opens **Saved in backup**. A blue note shows the JAM note count. [PC guide](PC-SONG-MANAGER.md)

- **Load Song → Play MIDI** or click a bar. Choose ROCK-1 or GM. Pause and Resume keep your place.
- **A–B** → first bar → last bar. Click a section heading to loop it. **Tempo Trainer** raises BPM after the chosen number of loops.
- **Mixer** → M mutes, S solos. **Download stems ZIP** exports the audible parts separately.
- **Setlist** → choose up to 16 songs. Check **Wait** on a destination to pause before it. Stop the band before sending.
- **Open in Emulator** sends the arrangement. Save there, then choose **Edit in Song Manager** to bring back a linked JAM.
- **Download MIDI** separates band and JAM tracks. **Download WAV** saves the ROCK-1 stereo mix.
- **Guitar Practice → Land on** sets green target cues to the last beat, last two beats or Off (v1.0.2).
- **Guitar Practice** → A–E or 24 frets → Play → Mark A / Mark B. **Share backing** creates a link. Open it in a browser or paste it into **Open link** offline.

- **Print / PDF** prints the chart with the selected Pattern A–E. **Chord sheet** saves text.
- **Rename → Apply → Sync FM-1** updates names over USB without restarting. Wait for **✓ Synced**.

### MIDI pedals

Hold HOME and select MIDI IN. Set Notes to FOOT. Use momentary switches with 127 on press and 0 on release. Hold for 600 ms for the second action.

| CC | Tap | Hold |
|---|---|---|
| 80 | Play/Stop | Ending |
| 81 | Fill | Break |
| 82 | Chorus | Verse |
| 83 | Loop Solo | Extend the current Song Mode Solo once |

CC 112 toggles the guide, 113 / 114 step forward / back, 115 toggles Trio, 116 trades solos, 117 sets or clears A–B, 118 loops the section and 119 toggles the trainer step. CC 11 controls Band Dynamics. See the [controller setup](MANUAL.md#midi-foot-controllers) for USB host and single-action switches.
