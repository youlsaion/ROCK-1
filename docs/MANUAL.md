# ROCK-1

**v0.9.7** · M-VAVE FM-1 · Nate Park · I-ON SIDE-B

ROCK-1 has four tracks. VOX plays an optional, wordless lead. Keyboard plays the harmony, Bass outlines the chord changes and Drums provides six independent lanes. The same engine runs in the browser emulator.

![I-ON SIDE-B startup and Painted Sky on HOME](img/rock-screen.png)

## Contents

1. Installation and recovery
2. Choosing a piece
3. Reading and editing chords
4. Keyboard, Bass and VOX
5. Drum kits and sequencing
6. Live performance
7. Storage and compatibility
8. Factory progressions
9. Troubleshooting

---

## 1. Installation and recovery

Before changing firmware, use **Save backup** in [PC Song Manager](https://youlsaion.github.io/ROCK-1/manager/) to keep JAM recordings and custom titles.

Back up anything you want to keep. Use only an FM-1 package from a trusted build. The maintainer tested v0.9.7-frets on a physical M-VAVE FM-1, including a Smart DJ session of over eight hours. The release uses the same firmware source with the final version label. Flashing can still erase data or leave a unit unable to start.

1. Connect the FM-1 directly with a USB data cable. Close other programs using its MIDI ports.
2. Open the [v0.9.7 standalone installer](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.7/ROCK-1-0.9.7-Install.html) in Chrome or Edge. Check the version and allow MIDI access with SysEx when prompted.
3. Select **Install**. Keep the page open, the USB cable connected and the power stable throughout the write and restart.
4. Wait for the installer to confirm the device has restarted. The firmware identity is `FM-1_821`. This ID is shared with v0.7.1 and v0.7.2. Read the version on the startup screen.

### Recovering an FM-1 that won't start

If ROCK-1 still runs, hold **OCT− and OCT+** together for five seconds to enter update mode. Release early to cancel. If the screen shows **UBOOT**, reconnect the installer and retry with a known good package.

After repeated startup crashes the unit can enter safe mode. Note the displayed address for a bug report. USB remains available for reinstallation. **PLAY** retries startup.

If the unit only appears as USB device `4C4A:8057`, consult the recovery notes in BUILDING.md before attempting a rescue. A damaged boot sector or power failure during a write can prevent recovery. Never interrupt an active write.

## 2. Choosing a piece

ROCK-1 opens the last genre piece or My Songs slot you played and waits on HOME. On first use, it selects **PSYROCK 01 · Painted Sky** (E Dorian, 104 BPM). The animated prompt shows the controls for choosing a genre and piece. Press **PLAY** to start with the current selection. The prompt disappears when the count-in or playback begins and stays hidden until the next boot.

Browsing while stopped or cancelling the count-in leaves the previous selection intact. Allow a few seconds without touching the controls for the automatic save before powering off. USB recording can delay the save. Playback starts from the beginning. Use SAVE separately to keep edits to the arrangement.

![Choose a piece, count in and play](img/rock-ready.png)

Hold **GLO** and turn **PRESETS** for the genre. Release GLO and turn PRESETS for the piece. **SEL + PRESETS** queues a change for the next bar. Each genre has ten slots and six drum patterns per piece.

In the browser, click **Switch on** and wait for the boot sequence. Choose a genre from the menu or hold **O** while turning PRESETS. **PLAY** stops playback or starts again from the beginning. Start at a low listening volume.

Try CLASSIC 01 for a one-bar pulse or BLUES 01 for a twelve-bar turnaround. The table at the end gives each bank’s scale and starting progression.

### Favorite pieces

With FX closed, press **HOME** and tap **SAVE** together to add or remove the current piece. A gold star appears beside the title on HOME. Press the combination promptly, before holding HOME opens Settings. Marking a favorite stores only the slot reference. Use **SAVE** separately for edits to the piece.

Hold **HOME** and turn **PRESETS** to visit favorites in genre and piece order. Both directions wrap. With no favorites, the current piece stays selected. All 220 slots can be marked independently of the Set list. After changing favorites, stop playback and leave the controls idle for a few seconds before switching off.

![A favorite on HOME and the Humanize control](img/rock-favorites.png)

## 3. Reading and editing chords

**HOME** shows the piece title, genre, current chord and progression. The highlighted cell follows playback. The panel beside the large chord shows the current section, bar count and next section. For example, **VERSE 03/08 > PRE** means bar 3 of Verse with Pre-Chorus next.

Turn **SELECT** to move through the 27 pages. The eight fixed tabs are **BPM · KEYS · BASS · VOX · DRM · FX · MIX · GLO**. The underline marks the current page within a group.

![Bass line, Vocal and Drums with fixed tabs](img/rock-tabs.png)

Press **LFO** for Vocal. Turn SELECT right for Seeds or left for Bass line. Press **ARP** for Jam or turn SELECT past Set list. Jam has its own page title and no tab.

On a programmed chart of up to four slots, each small mark below a chord represents one bar. Longer charts use two rows. **SEL + HOME** switches between chord symbols and degrees.

![Backroad King in E Mixolydian](img/rock-home.png)

### Programmed and generated changes in Verse

- **01–08** start with editable progressions. The chart wraps to the first slot at the end.
- **09–10** use Walk except in BLUES, where all ten factory pieces use an editable twelve-bar Verse. The engine prepares the whole two-, four- or eight-chord loop before the first change.
- **Loop off** keeps the current chord on the left with the next three changes beside it.
- **Variation (~)** permits a new choice on later passes. The next chord is committed in advance. Later cells can change.

Tap **EDIT** to advance at the next bar or immediately while stopped. On HOME, **REC** holds the current chord and lets the reverb ring. Press REC again to release it. A manual change or a drop can redirect a generated progression.

### Write your own progression

Cue Verse with **SEL + G3** to hear your edits. Hold **EDIT** or press **ENV** five times from HOME. Pick a slot with the first eight white keys. On a new Walk piece the editor can show the chords already heard, while HOME previews the upcoming ones.

| Knob | Setting |
|---|---|
| Chord | Select a scale degree. Hold extends the previous chord. |
| Type | Follow the piece or choose Triad, 7th, 9th, Sus, Dub, Fourths or 11th. |
| Bars | Set the duration to 1, 2, 4 or 8 bars. |
| Play | Walk generates changes. Loop plays your programmed slots in order. |

Changing Chord, Type or Bars selects Loop. Try degrees I, VII, IV and I in E Mixolydian with one bar each. Return to HOME to follow E, D, A and E. Store the piece to keep your changes.

## 4. Keyboard, Bass and VOX

Press **ENV** for Keyboard. Turn **SEL + ALGORITHM** to audition sounds. Repeated presses open Keys env, Keys LFO, Chords and Progression. On the Feel page, set **Comp** to **Auto** for the genre’s accompaniment.

- **Piano** — Grand, Rock Piano, Upright, Honky Tonk, Felt Piano, Bright CP
- **Electric Piano & Clavinet** — Rhodes, Suitcase, Wurli, Bark EP, Soft EP, Clavinet
- **Organ** — Hammond, B3 Drive, B3 Gospel, B3 Perc, B3 Rotary, Combo Organ
- **Mellotron** — Mello Str, Mello Flute, Mello Choir, Mello Brass, Mello Cello, Mello Orch

Listen for the pulse of Suitcase, the moving sound of B3 Rotary and the gentle pitch drift of the Mellotron family. Chord notes vary in strength and timing to bring out the upper voice.

Turn **SELECT** one step past Progression for Bass. Choose Finger, Flats, Pick, Hard Pick, Muted, Amp Grit, Bridge, Deep, Fuzz or Upright. Continue with SELECT for Bass env, Bass LFO and Bass line. Try Upright bass with Grand in BLUES, Hard Pick with B3 Drive in HARD or Fuzz with Mello Str in STONER.

The instruments use synthesis throughout. The organ and tape-keyboard names describe timbres. Factory bass parts start an octave down with zero LFO depth.

### VOX and seeds

HOME shows **K B D V** for Keyboard, Bass, Drums and VOX. Choose a piece, press PLAY and wait for Verse. VOX rests during Intro, Solo, Outro and live band cues.

Hold **SEL** alone for 0.8 seconds. Release when **RELEASE: VOX MUTE** appears. Repeat to hear VOX again. Pressing another button or key, or turning an encoder, cancels the toggle. In the web emulator, hold and release **N**.

![Holding and releasing SEL during Verse](img/rock-vox-toggle.png)

Turn SELECT one step past Bass line to reach Vocal. K1 (MODE) selects RAND, KEEP or OFF. K2 selects AAH, OOH, HUM, MALE, FEM, HUSKY or CHOIR. The current K2 voice stays selected when you switch pieces or genres, including through favorites or the Set list. The FM-1 automatically remembers K2 across power cycles. Stop playback and leave the controls idle for a few seconds before powering off. Mode, level, mix and seeds remain per piece. To compare voices on the same take, set K1 to KEEP and change K2 during Verse. K3 sets level and K4 switches between ON, MUTE and SOLO. SOLO here isolates VOX. The Song Mode Solo section instead leaves space for your guitar.

On Vocal, hold **SEL** and turn **K1** to request a new seed or **K3** to adjust variation.

![Vocal and Seeds](img/rock-vox.png)

Turn SELECT once more for **Seeds**. Choose a track with K1. K2 changes variation, K3 toggles FREE or LOCK, and K4 sets the seed for the highlighted row. RAND picks new seeds for free tracks on each new pass. KEEP holds the vocal seed. OFF disables VOX and the added touch variation. Lock a track to retain its seed. Tap SAVE on HOME to store the piece with its settings and seeds. Older firmware may overwrite take data when saving. See the [VOX guide](VOX.md) for recall details.

## 5. Drum kits and sequencing

Tap **SEQ** to return to the first Drums page. Turn SELECT right twice for Kit. **SEL + ALGORITHM** changes the entire kit. The knobs let you combine kick, snare and rim, hats and tom from different kits. Under General MIDI mapping the rim uses note 37 and the tom uses 45.

Hold **SEQ** to edit a pattern. The lanes are kick, snare, rim, closed hat, open hat and tom. Tap SEQ to return to Drums.

| Control | Action in the sequencer |
|---|---|
| OCT− / OCT+ | Select the previous or next lane |
| White keys 1–16 | Toggle a hit on the selected lane |
| Knobs 1–4 | Set level, tuning, decay and pattern |
| SEL + white keys 1–6 | Choose a pattern to edit |
| SEL + black keys 1–6 | Copy the current pattern to that destination |
| SEL + OCT− | Clear the selected lane |
| SEL + OCT+ | Restore the piece’s lane |

For a simple backbeat, put the snare on steps 5 and 13 and the kick on 1 and 9. Add closed hats on the odd steps. Try another kick on 11. Save only after listening through a complete loop.

## 6. Live performance

### Count-in and transposition

On HOME, select **BPM** and close the FX menu. Hold **SEL** to see the shortcuts.

- **SEL + F4** (white key 8) cycles through Off, 1, 2 and 4 bars. Stop playback and press **PLAY** to hear the count for the selected meter. The first beat is accented. Press PLAY during the count to cancel. The choice lasts until power-off. Local PLAY defaults to one bar, with four clicks in 4/4. External MIDI starts skip the count.
- **SEL + OCT− / OCT+** changes the root in semitone steps. Chord names, keyboard, bass and scale follow. **SEL + A4** (white key 10) reverses the current sequence of steps. Loading another piece or editing Root on Global starts a new sequence. To keep the new key, store the piece on Global.

![One-bar count-in and transposition from E to F and back](img/rock-practice.png)

### Band dynamics and performance cues

On HOME, select BPM with FX closed. Turn **K3** to change DYNAM from 0 to 100. **SEL + K3** still changes Motion. The displayed value is the base setting. Song Mode adds section offsets, starting 20 points lower in Intro and reaching 30 points above the base in the last Chorus. The five ranges begin at 0, 20, 40, 60 and 80. Attacks change on the next step, density on the beat and arrangement on the bar. Start at 50.

![K3 dynamics, Solo, drum solo and a 6/8 count-in](img/rock-band.png)

Hold SEL and tap a key. A cue takes effect at the next bar or on PLAY. The underlying song keeps moving during breaks, drum solos and trades. Repeat a pending cue to cancel it. Outro takes priority.

| Key | Action |
|---|---|
| G4 | Leave Song Mode and loop a Solo (12 bars in BLUES, 16 elsewhere). Cue another section to exit. |
| B4 | Rest for one bar. Effects can ring out. |
| C5 | Play one ensemble hit and leave the rest of the bar open. |
| D5 | Cycle normal, half-time and double-time patterns at the same BPM. |
| E5 | Give the drums four bars. |
| F5 | Trade fours. Play over bass and drums for four bars, then let Keyboard answer for four bars. |
| G5 | While stopped, select 4/4, 3/4, 6/8, 12/8, 5/4 or 7/8. |

Tempo counts quarter notes. Count-in clicks per bar are 4, 3, 2, 4, 5 and 7 respectively. In compound meters the stick marks dotted quarters. The 7/8 bass groups eighths as 2+2+3. Alternate meters use live accompaniment patterns. The saved sequencer stays at 16 steps and longer bars reuse steps 9–16 as needed. Dynamics, feel and meter are session settings.

### How the band follows the chart

On HOME with FX closed, hold **SEL** and turn **K1** to adjust Humanize. This edits the same 0–100 value as **Feel → K4**. Start near 15 for subtle variation. Higher settings increase the timing spread of bass, keys and drum hits around the groove and the dynamic range of take variation. The added delay skips the first step of each bar and the kick. MIDI clock and tempo stay fixed. Use **SAVE** to keep the setting with the piece.

The band adds a light snare pickup at four bars and a stronger snare and tom fill before a section change or at bar eight. Each genre cycles through eight variations drawn from a shared set of 16 fills. The chorus starts with a cymbal accent. Set **Humanize** to zero on Feel to disable these additions.

The bass approaches the upcoming root on the last beat or subdivision. Set **Move** to zero to bypass the new pickups.

Keyboard voicing favors common tones and avoids low clusters. With Comp set to Auto, each piece has a fixed opening. Painted Sky starts with a full chord. Other pieces use two-note riffs, syncopated chords, a bass and drums lead-in or a broken chord. Busy Verse and Chorus figures leave space at the end of alternate bars.

After a live piece change, the next downbeat starts bar one. In CLASSIC 01, the final Bm lasts a full bar before Verse begins on E.

![Four complete Intro bars followed by Verse](img/rock-intro.png)

### Sections and Song Mode

**Song Mode is on at power-up.** Select a genre and piece, then press **PLAY**. The default FULL mode plays the whole arrangement, counts in again and repeats. Changing genre or piece preserves the current mode, even during playback. This also applies to changes queued with **SEL + PRESETS**. HOME shows the current section, bar number, section length and next section. LOOP means the current section will repeat. The chord chart follows the band. Verse uses the saved progression or generated walk. The other sections use temporary changes in the current scale and leave the saved chart intact.

On HOME, hold **SEL** and tap a white key to switch at the next bar. Hold one of the first six keys for a temporary change. Picking a section manually exits Song Mode. A section chosen while stopped starts directly when you press PLAY.

| White key | Section | Bars | Band arrangement |
|---|---|---|---|
| 1 · F3 | Intro | 4 | A piece-specific keyboard entrance over sparse bass and drums |
| 2 · G3 | Verse | 8 | The original groove and chord chart |
| 3 · A3 | Pre-Chorus (PRE) | 4 | Rising bass, offbeat chords and a drum pickup |
| 4 · B3 | Chorus | 8 | Driving bass, full chords and open hats |
| 5 · C4 | Bridge | 8 | Syncopated bass, split chords and tom accents |
| 6 · D4 | Fill | 1 | Two keyboard hits and a drum turnaround |
| 9 · G4 | Solo | 16 | Two passes through four chords. The keys leave space, then answer the guitar. |

**SEL + E4** (white key 7) toggles Song Mode. While stopped, press PLAY to start. During playback the Intro starts on the next bar. The SONG indicator marks the full 80-bar arrangement.

On HOME, K1 adjusts TEMPO, K2 transposes KEY by semitones, K3 adjusts DYNAM and K4 selects SONG. Use SEL + A4 to undo transposition.

| K4 SONG | Playback |
|---|---|
| FULL | Default. Repeat the same piece with the selected count-in after each Outro. |
| REPEAT | Count in on the initial PLAY only. Go directly from Outro to Intro. |
| VERSE, CHORUS, SOLO | Start with the selected section or switch on the next bar. Loop that section. |

During a **Solo** section, HOME shows pentatonic Pattern A across five frets in standard tuning, high E at the top. Follow the two large dots per string. On low E, play the root with your index finger for MIN A or BLUES A and your little finger for MAJ A. A yellow ring marks the key center. Small dots add scale notes and neighboring positions and purple marks the blues flat fifth. Blue highlights chord tones within the pattern. A red **×** suggests a passing tone. The usual HOME display returns when Solo ends or you stop.

![A Dorian on frets 4–8 over Am7, D7 and GM7, then HOME after the Solo](img/rock-solo.png)

Turn K4 between FULL and REPEAT without interrupting the current bar. A manual section cue displays MANUAL. Press PLAY to stop or cancel a count. A foot controller ending stops after Outro. External MIDI clock retains control of the transport. With count-in off, FULL also restarts immediately.

Standard form: Intro 4 → Verse 8 → Pre 4 → Chorus 8 → Verse 8 → Pre 4 → Chorus 8 → Solo 16 → Bridge 8 → Fill 1 → Chorus 8 → Outro 3.

![Tin Roof Blues with a quick change on bar two of Chorus](img/rock-blues.png)

**BLUES** keeps the same 80-bar total. After the four-bar Intro, play Verse, Chorus, Verse, Chorus and Solo, each for twelve bars. A one-bar Fill leads to the last twelve-bar Chorus and a three-bar Outro. Pre and Bridge are available as manual cues. The Chorus and Solo use a quick change to IV in bar two. HOME shows these rounds in four-bar groups. On the factory Mixolydian setting, the three principal chords use dominant sevenths. Older saved slots keep their own Verse and Bass settings.

![Bridge, Fill, Outro and the final chord on HOME](img/rock-ending.png)

At 104 BPM in 4/4 the song lasts about 3 minutes 5 seconds. Each genre has its own three-bar ending with a setup chord, a turnaround and coordinated final hits. The last bar resolves to the home chord. During Outro, HOME shows COUNT before a count-in, INTRO before a continuous repeat or END when playback will stop.

Switch Song Mode off for a four-bar Intro followed by a repeating Verse. Hold **HOME** and turn **SELECT** to adjust tempo. Keyboard Comp set to Auto and Bass set to Riff follow the arrangement. Custom comping and independent bass figures can override it.

### Smart DJ and song navigation

![Smart DJ count-in, playback and the next title](img/rock-dj.png)

On HOME the genre and song title stay visible throughout the count-in. When you turn count-in off, look above the chord chart during the first bar of the Intro.

On HOME, hold **SEL** and tap **PLAY** to start Smart DJ. The current piece starts from the beginning. Look for the yellow **DJ** badge beside the guitar in the header. The SONG knob also reads **DJ**. After each natural Outro the count-in uses the incoming song’s tempo and your selected number of bars. OFF skips the count. This also applies to OCT song skips and immediate PRESETS changes during FULL playback. SEL + PRESETS keeps the next-bar transition without a count-in. The 220 genre slots play in shuffled order, once each before the order repeats. If you start on an M slot, that copy takes its source piece’s place in the shuffle.

- Hold **OCT−** or **OCT+** for 0.6 seconds to move back or forward. Each hold moves one song. Returning to a song in the same shuffle recalls its sound choices.
- With Smart DJ off, the same holds follow genre and piece order. While stopped they just select a song. During playback they restart the selected piece in FULL mode. Close FX and leave the sequencer to use these shortcuts.
- Tap **PLAY** to stop, or press **SEL + PLAY** again to leave shuffle and continue in FULL. A requested Ending stops the band. External clock takes priority over automatic song changes.
- Each song gets a different keyboard, bass, acoustic kit and singer. Brightness and Humanize vary slightly. Tempo, key, vocal enable and mix come from the piece. These changes are temporary unless you explicitly tap SAVE. The singer preference stays global. Save your own edits before moving across genres.

For the earlier section-based mix, press PLAY on the Smart DJ settings page with shuffle off.

### Live Jam

![Jam instrument selection with K1](img/rock-jam.png)

**ARP** opens Jam. K1 selects **VOX**, **KEYS** or **BASS**. Each boot starts with VOX. K2 selects SCALE or HARP. KEYS and BASS also offer CHORDS. K3 shifts the octave.

For a live vocal, press **LFO** and choose a singer with K2, then press **ARP**. Play while stopped or over the band. The most recent key takes priority. Release it to return to an earlier held note. Jam temporarily replaces the automatic vocal, even in Intro and with the generator off. Leaving Jam or selecting another instrument restores the automatic vocal controls. Hold SEL while playing for accents. Return to HOME before using SEL and the white keys for arrangement changes.

### JAM Recorder

![Recording, then HOME with a red unsaved note and a blue saved note](img/rock-jam-recorder.png)

1. Press **ARP**. Choose VOX, KEYS or BASS with **K1**. Tap **REC**. From a stop, wait for **ARM** to change to **REC** after the count-in. During playback, recording starts at the current position.
2. Play the built-in keys. Hold **SEL** to accent a note. You can switch instruments with K1 during the take. The counter includes every tone of a chord.
3. Tap **REC** to finish while the band continues, or press **PLAY** to stop both. **NEW** on Jam and a red note on HOME mean the take is unsaved.
4. Release the keys and tap **SAVE** on any performance page. This stores the current arrangement and its take. Saving during recording ends the take. Wait for **SONG + JAM SAVED** or a blue note on HOME.
5. Start the same song again with **PLAY**. Your recorded instruments replace their automatic parts, including rests before the first note. Press **SEL + REC** in Jam to mute or restore the take. The muted note on HOME is gray.

![An unsaved take, the two recordings in memory and confirmation before replacing one](img/rock-jam-full.png)

**JAM MEMORY FULL** appears when a new recording or copy needs space and both recordings are in use. Choose the recording to remove with **SELECT**, check its song title and number, then press **SAVE** twice. The displaced song keeps its arrangement. **HOME** cancels. Saving a new performance on an already linked song updates that song’s recording directly.

Two songs can each keep up to 1,400 notes, or about 170 bars in 4/4. Use internal clock to record. Keep the original meter for playback. See the [JAM Recorder guide](JAM-RECORDER.md) for timing and storage limits.

### Effects and song controls

**FX** opens the effects menu. Tap a key to latch an effect or hold it for a temporary effect. **SEL + a key** opens that effect’s settings. Use **OCT−** in the FX menu to clear effects.

Tap **SAVE** to store the current song and JAM. Hold **SAVE** for 0.6 seconds while stopped to open **SONG MANAGER**.

Press **HOME** again from Tempo for Perform. Hold GLO for the mix controls. Double-tap HOME to open the separate visualizers or hold HOME for settings.

### MIDI foot controllers

Hold **HOME** for settings and turn **SELECT** to **MIDI IN**. Set **Notes** (K1) to **FOOT** and choose **Channel** (K2) to match the pedal or select All. In the browser, also click **Connect MIDI**. A MIDI Learn assignment takes priority over a pedal command.

For a class-compliant USB MIDI controller connected directly to the FM-1, use a powered hub and enable **USB host** (K3). Switch it off before connecting to a computer. The FM-1 starts in USB device mode after each power cycle.

Configure four momentary switches to send 127 on press and 0 on release. A tap acts on release. Holding for 600 ms triggers the second action once and cancels the tap.

| Switch | MIDI CC | Tap | Hold |
|---|---|---|---|
| A | 80 | Play, stop or cancel the count-in | Start the three-bar ending at the next bar |
| B | 81 | Queue a fill | Cue a one-bar break |
| C | 82 | Chorus | Verse |
| D | 83 | Loop Solo | Repeat the current Solo once (BLUES 12 bars, others 16) |

To keep the automatic arrangement, let Song Mode reach Solo on its own and hold D during the solo. One extension can be pending at a time. After the extra solo the band moves to Bridge, or to Fill in BLUES. Tapping D instead leaves Song Mode and loops Solo until you cue another section. Tap C to go to Chorus or hold C to return to Verse.

Use **CC 11** for an expression pedal. Its full travel controls Band Dynamics from 0 to 100. For switches that only send a press, send a value of 64 or higher on **CC 102–109** for Play/Stop, Fill, Chorus, Solo loop, Ending, Break, Verse and Extend respectively.

## 7. Storage and compatibility

### Song Manager on the FM-1

Tap **SAVE** to update the active genre piece or personal copy. **EDITED** marks pending changes. **SAVED** identifies a stored arrangement. The note icon shows whether the song has a JAM recording. An **M01–M18** tag identifies a personal copy. **S01–S16** shows the active setlist position.

Stop playback, release the keys and hold **SAVE** for 0.6 seconds. Turn **SELECT** to choose an action, press **SAVE** to open it or **HOME** to cancel.

![Song Manager, Save As and My Songs with a recorded part on M01](img/rock-songs.png)

| Action | How to use it |
|---|---|
| Save As | Turn SELECT to choose M01–M18. Press SAVE to copy the arrangement, title and linked JAM. An occupied slot requires confirmation. The copy becomes active. |
| My Songs | Select an M slot and press PLAY to load it. Press PLAY again on HOME to start. |
| Rename | SELECT moves the cursor. K1 changes a character. EDIT clears it. SAVE stores up to 12 characters. Clear all characters to restore the original title. |
| Reload | Press SAVE to discard unsaved edits, including a pending JAM, and reload the current song. |
| Delete JAM | Confirm with SAVE to remove only the recording. If a new take is pending, Discard new JAM brings back the previously saved take. |
| Restore Original | Confirm with SAVE to reset the genre arrangement. Its JAM stays linked. For M slots use Reload. |

![Rename a copy, reload the saved version or delete just the recording](img/rock-reload.png)

**18 personal arrangements share two recording spaces with the genre pieces.** A copy that includes a take needs its own space. If both are occupied, check the replacement prompt before continuing. To keep a new performance independent of an existing recording, make a copy before playing.

PRESETS browses genre pieces. Open My Songs to revisit a personal copy. Startup recalls the last song played. A favorite bookmarks a genre piece. A setlist orders genre pieces. Neither stores a separate arrangement.

### PC Song Manager

[Open PC Song Manager](https://youlsaion.github.io/ROCK-1/manager/) in desktop Chrome or Edge. For offline use, [download the ZIP](https://github.com/youlsaion/ROCK-1/releases/download/v0.9.7/ROCK-1-0.9.7-PC-Song-Manager.zip), extract it and open **ROCK-1-Song-Manager.html**. Select **Connect FM-1** and allow MIDI SysEx, or choose **Open backup** to use a local file. **Saved** opens first. The blue note counts the individual notes in a JAM recording. **All songs** includes all 220 genre pieces.

![The Saved library and a chord chart for an 80-bar performance](img/rock-pc-manager.png)

- **Listen** — Choose **Load Song**, then **Play MIDI**. ROCK-1 uses the firmware sounds. GM plays the MIDI through a General MIDI synth. Click any bar to jump there. **Pause** holds your place and **Resume** continues. **Stop** returns to the beginning.
- **Practice** — The yellow bar and underlined chord follow playback. Clear **Follow chart** to scroll independently. The Solo Guide stays visible. Choose **Pattern A–E** for the five-fret shape you want to play and print. The FM-1 shows Pattern A during Solo.
- **Export** — **Download MIDI** downloads one multitrack file with the band and JAM. **Print / PDF** opens the browser print dialog. **Chord sheet** downloads a text chart. The chart follows the same performance as the MIDI. RAND parts can differ from an earlier live performance.
- **Rename** — Choose **Rename**, edit the title and click **Apply**. Repeat for other songs, then click **Sync FM-1**. This sends names only. Look for **NAME UPDATED** on the device and **✓ Synced** on the PC. Keep playing if the hardware supports seamless writes. If busy, stop and retry.
- **Back up** — Choose **Save backup** before changing firmware. Keep a copy of the original file before editing. A full backup restore through a compatible installer still requires a restart. See the [PC Song Manager guide](PC-SONG-MANAGER.md).

A stored slot overrides the factory piece. Older sound numbers can select different instruments in ROCK-1. The former Acid and Pluck positions are silent to preserve storage and routing compatibility. The old Pad part is now Keyboard.

Browser storage is separate from the FM-1 and from PERF-1. A different browser profile or site address can have a different set of saves. Back up pieces before clearing browser data.

## 8. Factory progressions

Tempo ranges cover the factory bank. Degrees and durations describe the Verse of piece 01. Count degrees within the listed scale. For example, VII in E Mixolydian is D.

| Genre | Style | BPM | Scale | Chord degrees | Bars per chord |
|---|---|---:|---|---|---:|
| CLASSIC | Classic rock | 110–124 | Mixolydian | 1–7–4–1 | 1 |
| BLUES | Blues rock | 88–102 | Mixolydian | 12-bar blues | 2 then 1 |
| HARD | Hard rock | 122–136 | Aeolian | 1–7–6–4 | 1 |
| PUNK | Punk rock | 172–186 | Ionian | 1–4–5–4 | 1 |
| GRUNGE | Grunge | 96–110 | Aeolian | 1–3–6–4 | 2 |
| INDIE | Indie rock | 118–132 | Ionian | 1–5–6–4 | 1 |
| ALT | Alternative rock | 104–118 | Dorian | 1–4–7–3 | 1 |
| GARAGE | Garage rock | 142–156 | Mixolydian | 1–4–1–5 | 1 |
| SURF | Surf rock | 148–162 | Aeolian | 1–4–6–5 | 1 |
| PSYROCK | Psychedelic rock | 98–112 | Dorian | 1–4–1–7 | 2 |
| PROG | Progressive rock | 126–140 | Dorian | 1–7–4–5 | 1 |
| FUNKROK | Funk rock | 102–116 | Dorian | 1–4–1–7 | 1 |
| SOUTH | Southern rock | 106–120 | Mixolydian | 1–7–4–1 | 2 |
| FOLK | Folk rock | 92–106 | Ionian | 1–6–4–5 | 1 |
| POST | Post-rock | 80–94 | Lydian | 1–4–5–2 | 2 |
| SHOEGAZ | Shoegaze | 114–128 | Lydian | 1–4–2–4 | 2 |
| GLAM | Glam rock | 116–130 | Mixolydian | 1–7–4–5 | 1 |
| POPPUNK | Pop punk | 160–174 | Ionian | 1–5–6–4 | 1 |
| METAL | Heavy metal | 144–158 | Aeolian | 1–6–7–1 | 1 |
| THRASH | Thrash metal | 176–190 | Phrygian | 1–2–1–7 | 1 |
| DOOM | Doom metal | 70–84 | Phrygian | 1–2–6–1 | 2 |
| STONER | Stoner rock | 86–100 | Aeolian | 1–7–4–3 | 2 |

## 9. Troubleshooting

- **Saved looks empty on the PC.** Connect the device or open a backup. Choose Browse all songs to start with the factory library.
- **Sync FM-1 is disabled.** Connect over USB with v0.9.7 or later, then apply a changed title. An opened backup is for local editing only.
- **My recording is missing.** Check the song number and M tag. A gray note means muted. Use SEL + REC in Jam. If the meter changed, restore the meter used while recording.

- **A pedal responds only every other press.** Set it to momentary mode. Use 127 on press and 0 on release. For a controller that sends only one message, use CC 102–109.
- **A pedal changes the wrong parameter.** Check the MIDI IN channel and any MIDI Learn assignments. A learned control takes priority.
- **The solo keeps looping.** A tap on D starts a manual loop. Hold C to return to Verse. For a single extension, start Song Mode and hold D during its scheduled Solo.

- **No sound in the browser.** Click Switch on, check PLAY and the output volume, then check the track mutes.
- **A section keeps repeating.** A manual section cue exits Song Mode. If SONG is off, tap **SEL + E4** on HOME to run the complete song. A manually selected Fill repeats every bar until you cue another section.
- **One chord keeps playing.** Release REC, check the programmed slot durations and inspect Hold slots. A one-slot programmed loop repeats a single chord.
- **The title matches but the arrangement sounds different.** Check for an existing save in that slot before resetting anything.
- **The installer cannot see the FM-1.** Check the data cable, close competing MIDI applications and grant SysEx access.
- **Reporting a problem.** Include the version, device or browser, genre, piece number, tempo and steps to reproduce. Contact [Nate Park](mailto:youlsa@i-on.net).

ROCK-1 derives from PERF-1 0.16.3+ at revision 3492f6a. See LICENSING.md for credits and distribution terms.
