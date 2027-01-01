# ROCK-1

**v1.0.6** · M-VAVE FM-1 · youlsa · I-ON SIDE-B

**Human Touch** works automatically during song playback. Try Backroad King in CLASSIC. Listen to the hats and bass in the first verse, then compare the second verse. In automatic accompaniment, keys leave space around the vocal line. Listen for a cymbal accent and a higher keyboard part as the band enters the final chorus. The tempo and bar count stay fixed.

[Watch the 72-second ROCK-1 1.0.6 tour on YouTube](https://www.youtube.com/watch?v=rnqX1Rev0xg)

Press **PLAY** to hear the current song or **SEL + PLAY** to start Smart DJ. Press **ARP** to play along on the FM-1 or a connected MIDI keyboard. Press **PLAY** again to stop.

The band has four tracks. Keyboard supplies harmony, Bass follows the chords, Drums uses six lanes and VOX adds an optional wordless melody. The browser emulator runs the same music engine.

![I-ON SIDE-B startup and Painted Sky on HOME](img/rock-screen.png)

### ROCK-1 cover and version

Turn **SELECT** all the way right, one click past JAM. The Midnight Stage cover shows the installed version at bottom left and the I-ON SIDE-B logo at bottom right. Turn one click left to return to JAM or tap **HOME** for the chord display.

![Midnight Stage cover with the version and the I-ON SIDE-B mark](img/rock-midnight-stage.png)

The cover stays on screen with the screensaver suspended. **PLAY** starts or stops the band. **SEL + PLAY** toggles Smart DJ. Hold **OCT−** or **OCT+** for 0.6 seconds to skip songs in Smart DJ. To check the DJ indicator or the current song, tap **HOME**. Leave the cover before adjusting K1–K4. Finish any JAM recording before leaving JAM.

## Bluetooth Audio

**One guitar amp. A whole band.** Plug your guitar into a Bluetooth guitar amp and send the backing band from your FM-1 to the same amp. You can also listen to Smart DJ on a Bluetooth speaker or headphones.

1. Put the receiver in audio pairing mode. On the FM-1, hold **GLO** and press **PLAY**.
2. For first pairing, turn **K1** right to scan. Choose a device with **K2** and press **SEL**.
3. Wait for **STREAMING**. Press **HOME** and then **PLAY** for the current song or **SEL + PLAY** for Smart DJ.

Use **K3** to line up the chord display with the sound. **K4** controls automatic reconnection. Bluetooth audio output is a hardware feature. Use wired audio for live JAM to avoid wireless delay.

The FM-1 sends stereo audio over Bluetooth Classic (A2DP/SBC). It does not receive audio from a phone. BLE MIDI keyboards use a separate connection. On an amp, select the audio pairing mode, which may be separate from its remote control app. Start at a low volume. The local output fades down as streaming begins and returns after disconnection.

| Control | What it does |
|---|---|
| GLO + PLAY | Open Bluetooth Audio without changing transport. You can also hold HOME and turn SELECT four steps clockwise. |
| K1 | Turn right to enable output. AUTO tries a saved speaker first. Turn left to switch output off and cancel retries. |
| K2 and SEL | While streaming, turn K2 to browse, then press SEL on SWITCH TO. For an undiscovered speaker, choose Scan again and press SEL. Scanning disconnects the current speaker. |
| K3 | Delay the on-screen chords and position by 0–500 ms in 10 ms steps. This does not shorten the audio delay. |
| K4 | Toggle AUTO. When enabled, the FM-1 retries the last saved receiver. Turning AUTO off stops automatic retries. |

**If the receiver is missing**, disconnect it from other audio sources, return it to pairing mode and use Scan again. For a fresh pairing, select Forget all and press SEL twice within 3.5 seconds. Turn K2 to cancel before confirming.

**Before switching off**, stop playback and wait for the save message to clear. Disconnect if prompted. Only the last successful pairing is retained across restarts. Song backups exclude the speaker bond. The web emulator uses your computer's audio output.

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

**Check the version first.** Choose the installer that matches your firmware on [GitHub Releases](https://github.com/youlsaion/ROCK-1/releases). This guide covers v1.0.6. The full-screen neck and green targets require v1.0.2. Check the installed version on the second startup screen. Shared backing links require PC Song Manager 1.0.1 or later.

**Back up before installing.** If you already run ROCK-1, stop playback and save any pending JAM. In the matching PC Song Manager, choose **Connect FM-1 → Save backup**. Keep the downloaded file. Close the manager before opening the installer. Flashing can erase data or leave the FM-1 unable to start.

**During installation**, the previous firmware may briefly show its own update screen. Once the ROCK-1 loader starts, the stage artwork appears. The two warnings read **DO NOT UNPLUG** and **DO NOT POWER OFF**. Progress follows the application sectors checked by the loader. Leave USB and power connected until the installer confirms the restart, even if the panel stays blank.

![ROCK-1 loader displaying installation progress on the FM-1](img/rock-update.png)

**After upgrading**, check My Songs, JAM note counts, titles and setlists first. If everything is present, keep the backup and skip restoration. A saved song file alone does not include the recording.

**To recover a library**, open the original `.p1bak` in Song Manager first and check the songs and recordings. Close other MIDI tools, stop playback and connect just one FM-1 running the matching ROCK-1 firmware. Use the **1.0 offline installer** to select the backup and restore it. Keep the current library download before confirming. The installer replaces whole records, including groups of songs. Missing records stay on the device. This is not a merge. Leave power and USB connected until the installer verifies each write and the FM-1 restarts. Reconnect and check both JAM recordings.

If verification fails, stop and keep both files. Earlier writes may already have completed. Check the actual library before retrying. Never restore a ROCK-1 backup to another firmware. Keep a separate backup for each firmware.

1. Connect the FM-1 directly with a USB data cable. Close other programs using its MIDI ports.
2. Open the standalone installer for the version you want in Chrome or Edge. Check the version and allow MIDI access with SysEx when prompted.
3. Select **Install**. Keep the page open, the USB cable connected and the power stable throughout the write and restart.
4. Wait for the installer to confirm the device has restarted. ROCK-1 reports `FM-1_821`. Read the version on the startup screen.

### Hardware compatibility

The optimized 1.0 release candidate completed [over eight hours of Smart DJ playback](MEMORY.md#smart-dj-on-the-10-release-candidate) on a physical M-VAVE FM-1 with no recorded crashes or missed audio buffers. Versions 0.7.1 through 1.0.4 share the fixed USB and package identity `FM-1_821`. Check the boot screen for the version. The application recognizes the Puya P25Q80 and UC25HQ80 flash IDs. For v0.7.1 the maintainer tested installation from stock V15 and custom firmware, and a return to SLOOP 2.8.5. Both MIDI identity queries were verified on hardware. Testing on both flash chip variants has not been confirmed.

### Recovering an FM-1 that won't start

If ROCK-1 still runs, hold **OCT− and OCT+** together for five seconds to enter update mode. Release early to cancel. If the screen shows **UBOOT**, reconnect the installer and retry with a known good package.

After repeated startup crashes the unit can enter safe mode. Note the displayed address for a bug report. USB remains available for reinstallation. **PLAY** retries startup.

If the unit only appears as USB device `4C4A:8057`, consult the [recovery notes](../BUILDING.md) before attempting a rescue. A damaged boot sector or power failure during a write can prevent recovery. Never interrupt an active write.

## 2. Choosing a piece

ROCK-1 opens the last genre piece or My Songs slot you played and waits on HOME. On first use, it selects **PSYROCK 01 · Painted Sky** (E Dorian, 104 BPM). The prompt alternates between selecting a piece and starting Smart DJ. Press **PLAY** to start with the current selection. The prompt disappears when the count-in or playback begins and stays hidden until the next boot.

Browsing while stopped or cancelling the count-in leaves the previous selection intact. Allow a few seconds without touching the controls for the automatic save before powering off. USB recording can delay the save. Playback starts from the beginning. Use SAVE separately to keep edits to the arrangement.

![Choose a piece, count in and play](img/rock-ready.png)

Hold **GLO** and turn **PRESETS** for the genre. Release GLO and turn PRESETS for the piece. During playback, **SEL + PRESETS** queues a change for the next bar. Each genre has ten slots and six drum patterns per piece.

In the browser, click **Switch on** and wait for the boot sequence. Choose a genre from the menu or hold **O** while turning PRESETS. **PLAY** stops playback or starts again from the beginning. Start at a low listening volume.

Try CLASSIC 01 for a Verse that changes chords every bar or BLUES 01 for a twelve-bar blues. The table at the end gives each bank’s scale and starting progression.

### Favorite pieces

With FX closed, hold **HOME** first and tap **SAVE** to add or remove the current piece. A gold star appears beside the title on HOME. Press the combination promptly, before holding HOME opens Settings. Marking a favorite stores only the slot reference. Use **SAVE** separately for edits to the piece.

Hold **HOME** and turn **PRESETS** to visit favorites in genre and piece order. Both directions wrap. With no favorites, the current piece stays selected. All 220 slots can be marked independently of the Set list. After changing favorites, stop playback and leave the controls idle for a few seconds before switching off.

![A favorite on HOME and the Humanize control](img/rock-favorites.png)

### Set list

SET LIST accepts genre pieces and My Songs together in **16 positions**. Two personal copies based on the same piece are independent. A favorite still marks a genre piece.

1. Tap **GLO** to open **SET LIST**. Choose a slot with **K1** or a white key.
2. Turn **K2** right on an empty slot to insert the current song. Use **K2** to choose a genre or **My Songs** after the last genre. Use **K3** to select a piece or occupied M slot. Turn K2 back to **Empty** to clear it.
3. Turn **K4 Play** on for list navigation. Turn **PRESETS**, hold **OCT− / OCT+** for 0.6 seconds, or use FOOT **CC 110 / 111** for previous / next. Turn K4 off to browse the genre again.
4. Hold **SEL** on SET LIST and turn **K1** for the next DJ source, **K2** for SMART, ORIGINAL or SHUFFLE and **K3** for the selected slot's AUTO or WAIT. An exclamation mark identifies WAIT. Save any pending performance before changing songs.
5. Choose **SETLIST**, then **SEL + PLAY** to start with the first filled slot. The list plays in order and wraps. On entering a WAIT slot after a transition, the band waits for **PLAY** or FOOT **CC 102**. The first song starts immediately when you start DJ.

![M02 and M01 in one set with CLASSIC 01. The exclamation mark on slot 2 cues a stop before M01.](img/rock-setlist.png)

Updating a song in place keeps its position. Replacing another arrangement with **Save As** clears its old setlist references. [Edit the order on a PC](PC-SONG-MANAGER.md#build-a-performance-setlist) with the matching Song Manager. The earlier v0.9.8 firmware supports genre pieces only.

## 3. Reading and editing chords

**HOME** shows the piece title, genre, current chord and progression. The highlighted cell follows playback. The panel beside the large chord shows the current section, bar count and next section. For example, **VERSE 03/08 > PRE** means bar 3 of Verse with Pre-Chorus next.

Turn **SELECT** for **HOME → KEYS → BASS → VOX → DRUMS → SPACE → MIXER → SET LIST → JAM → cover**. Nine fixed tabs show your position. The final stop is the cover. Tap **HOME** from any page to see the large chord again. Repeated taps stay on HOME.

Hold **SEL** and turn **SELECT** to cycle through details. Release SEL and turn SELECT to leave the entire group. For example, from Bass Envelope, one normal step right takes you to VOX.

| Main page | Detail order with SEL + SELECT |
|---|---|
| Keys | Envelope → LFO → Progression → Chords |
| Bass | Bass Line → Envelope → LFO |
| VOX | Seeds |
| Drums | Kit → Feel → Links → Drum Drift → Phrase → Sequencer → Groove → Steps |
| Space | Reverb |
| Mixer | Comp/Limit |
| Set List | Root / Filters |

On **Root / Filters**, K1 edits the song root. HOME K2 transposes playback. K2 here selects the DX/DY bank and K3–4 set Keys and Bass filters. On Keys or Bass, **SEL + K1** also changes that instrument’s filter. Restore a factory arrangement with the Song Manager action after stopping playback.

![Keys, Bass and Drums during playback](img/rock-tabs.png)

Press **LFO** from HOME for Vocal and again for Bass. Hold LFO for Seeds on Vocal or Bass Line on Bass. Tap **ARP** to open the JAM tab.

On a programmed chart of up to four slots, each small mark below a chord represents one bar. Longer charts use two rows. **SEL + HOME** switches between chord symbols and degrees.

![Painted Sky in E Dorian](img/rock-home.png)

### Programmed and generated changes in Verse

- **01–08** start with editable progressions. The chart wraps to the first slot at the end.
- **09–10** use Walk except in BLUES, where all ten factory pieces use an editable twelve-bar Verse. The engine prepares the whole two-, four- or eight-chord loop before the first change.
- **Loop off** keeps the current chord on the left with the next three changes beside it.
- **Variation (~)** permits a new choice on later passes. The next chord is committed in advance. Later cells can change.

Tap **EDIT** to advance at the next bar or immediately while stopped. On HOME, **REC** holds the current chord and lets the reverb ring. Press REC again to release it. A manual change or a drop can redirect a generated progression.

### Write your own progression

On HOME, tap **SEL + G3** to loop Verse. Hold **EDIT** until **PROGRESSION** appears. Use the first eight white keys to select a slot. On a new Walk piece the editor can show the chords already heard, while HOME previews the upcoming ones.

| Knob | Setting |
|---|---|
| K1 Chord | Choose a degree. Hold sustains the previous chord between populated slots. Trailing Hold slots are ignored. |
| K2 Type | Follow the piece or choose Triad, 7th, 9th, Sus, Dub, Fourths or 11th. |
| K3 Bars | Set the duration to 1, 2, 4 or 8 bars. |
| K4 Play | Walk generates changes. Loop plays your programmed slots in order. |

Changing Chord, Type or Bars selects Loop. Try CLASSIC 01 with I, VII, IV and I in slots 1–4, one bar each. Return to HOME and listen for E, D, A and E. Tap **SAVE** to keep your version in My Songs. Turn **K4** on HOME to **FULL** to resume the whole arrangement.

## 4. Keyboard, Bass and VOX

### Change the band's sounds

From HOME, open an instrument page, then **hold SEL and turn ALGORITHM** to hear the next or previous sound. You can do this during playback. Turning ALGORITHM alone changes the musical mode on these pages.

| Instrument | From HOME | Change the sound |
|---|---|---|
| Keyboard | Tap **ENV** | Turn **K3** or use **SEL + ALGORITHM** for 24 sounds. |
| Bass | Press **LFO twice** | Turn **K2** or use **SEL + ALGORITHM** for 9 basses. |
| Vocal | Press **LFO** | Turn **K2** or use **SEL + ALGORITHM** for 7 voices. |
| Drums | Press **SEQ** | Turn **K2** or use **SEL + ALGORITHM** to change all drums together. Choose from 22 kits. |

Already on Vocal? Tap **LFO once** for Bass. Tap it again to go back. Switching pages leaves the instruments playing with their current sounds. For a quick comparison, set Vocal K1 to KEEP during a Verse and turn K2 to change the singer without changing the melody.

### Keyboard

Tap **ENV** for Keys. Hold **ENV** to shape the envelope. Turn **K3** for a sound or use **SEL + ALGORITHM**. Hold **EDIT** for Progression or press **SEL + EDIT** for Chords. On Drums, hold SEL and turn SELECT two steps right for Feel. Set Comp to Auto for the genre’s accompaniment.

Saved songs keep their slot numbers. Slots 22 and 24 are now String Mach and Dream Keys.

- **Piano** — Studio Grand, Rock Piano, Upright, Honky Tonk, Felt Piano, CP Electric
- **Electric piano and clavinet** — Velvet Tine, Suitcase 73, Reed Amp, Dirty Wurli, Dyno EP, Clav D6
- **Organ** — B3 Clean, B3 Growl, B3 Gospel, B3 Perc, Rotary B3, Red Combo
- **Tape and ensemble** — Tape Str, Tape Flute, Tape Choir, String Mach, Tape Cello, Dream Keys

Try **Reed Amp** with a light touch and then accent a chord to bring out the attack. **Dirty Wurli** adds more grit. Hold a chord on **Rotary B3** to hear the moving stereo image. **Tape Str** swells in slowly while **String Mach** has a quicker, wider attack. Turn up Bright for more upper harmonics. The two waveform layers and the high register tables are generated offline.

### Bass

Press **LFO** from Vocal or turn **SELECT** one step past Keys for Bass. Turn **K2** to choose Finger, Flats, Pick, Hard Pick, Muted, Amp Grit, Deep, Soft OD or Upright. Older songs using Bridge now play Pick. Hold LFO to open Bass Line. Try Upright bass with Studio Grand in BLUES, Hard Pick with B3 Growl in HARD or Soft OD with Tape Str in STONER.

![Bass with Pick selected, followed by Bass Line](img/rock-bass-controls.png)

**Choose the sound on Bass.** Finger emphasizes the low end. Flats rounds off the attack. Pick and Hard Pick bring out the start of each note. Muted stops quickly, Deep softens the upper harmonics and Upright has a soft attack with a short tail. Muted and Upright now sit closer in level to the other sounds. For a little breakup, try Soft OD. For a rougher attack, switch to Amp Grit. Compare them with Pick on **HARD 01 · Amp Trouble** without changing K1.

![K2 selects Pick, Amp Grit or Soft OD at the same Bass level](img/rock-bass-tones.png)

**Shape the rhythm on Bass.** K1 sets level, K2 sound, K3 pattern and K4 length. Hold **LFO** to edit Cutoff, Resonance, Move and Glide. Shorten Length for a tighter pulse. A longer setting lets notes ring in open spaces. With Glide off, the player can shorten a note before the next stroke to keep repeated notes distinct, even on swung beats or just before a chord change.

The instruments use synthesis throughout. The organ and tape-keyboard names describe timbres. Factory bass parts start an octave down with zero LFO depth.

### VOX and seeds

Listen for a lower Verse, a higher sustained Chorus and a two-bar question and answer in the Bridge. The singer rests in the Solo. [How VOX builds a line](VOX.md) explains the difference between keeping a seed and recording exact notes.

HOME shows **K B D V** for Keyboard, Bass, Drums and VOX. Choose a piece, press PLAY and wait for Verse. VOX rests during Intro, Solo, Outro and live band cues.

Hold **SEL** alone for 0.8 seconds. Release when **RELEASE: VOX MUTE** appears. Repeat to hear VOX again. Pressing another button or key, or turning an encoder, cancels the toggle. In the web emulator, hold and release **N**.

![Holding and releasing SEL during Verse](img/rock-vox-toggle.png)

Turn SELECT one step past Bass to reach Vocal. K1 (MODE) selects RAND, KEEP or OFF. K2 selects AAH, OOH, HUM, MALE, FEM, HUSKY or CHOIR. Songs created in the PC studio recall their own singer. Tap SAVE to keep changes to that singer. For ordinary pieces, the current K2 voice stays selected when you switch pieces or genres, including through favorites or the Set list. The FM-1 automatically remembers K2 across power cycles. Stop playback and leave the controls idle for a few seconds before powering off. Mode, level, mix and seeds remain per piece. To compare voices on the same take, set K1 to KEEP and change K2 during Verse. K3 sets level and K4 switches between ON, MUTE and SOLO. SOLO here isolates VOX. The Song Mode Solo section instead leaves space for your guitar.

On Vocal, hold **SEL** and turn **K1** to request a new seed or **K3** to adjust variation.

![Vocal and Seeds](img/rock-vox.png)

Hold **LFO** or turn **SEL + SELECT** one step right for **Seeds**. Choose a track with K1. K2 changes variation, K3 toggles FREE or LOCK, and K4 sets the seed for the highlighted row. RAND picks new seeds for free tracks on each new pass. KEEP holds the vocal seed. OFF disables VOX and the added touch variation. Lock a track to retain its seed. Tap SAVE on HOME to keep these settings and seeds in My Songs. Older firmware may overwrite take data when saving. See the [VOX guide](VOX.md) for recall details.

## 5. Drum kits and sequencing

Tap **SEQ**. K1 sets level, K2 changes the kit, K3 sets swing and K4 chooses a pattern. The display shows kick, snare and hats. Hold **SEL** and turn **SELECT** one step right for Kit. Tap **F3 / G3 / A3 / B3** here to mute or unmute kick, snare, hats or tom. On Links, K3 controls Drive. On Kit, use **K1** for kick, **K2** for snare and rim, **K3** for both hats and **K4** for tom. Each group can come from a different kit. Under General MIDI mapping the rim uses note 37 and the tom uses 45.

![Drums and individual kit controls](img/rock-drum-controls.png)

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

### A–B repeat and Tempo Trainer

![JAM K4, the trainer settings and a one-bar loop at 80 BPM](img/rock-practice-loop.png)

1. On HOME, play a song in **FULL** or **REPEAT**. Use the internal clock and turn Smart DJ off.
2. Hold **SEL** and tap the **first black key** during the first bar you want. ROCK-1 marks the beginning of that bar as A.
3. Hold **SEL** and tap the **second black key** during the last bar. The band finishes that bar and returns to A. You can mark both ends in the same bar or cross section boundaries. The maximum range is 256 bars.
4. **SEL + third black key** clears both markers and continues at the original tempo. Stopping also clears them. Clear the loop before recording a JAM.

For a gradual speed increase, hold **HOME** and turn **SELECT** one step right to **TEMPO TRAINER**. Set **K1 Start** and **K2 Target** (70–190 BPM), **K3 BPM step** (OFF or 1–20) and **K4 Passes** (1–8). The first return to A uses Start. At 80 / 100 / 5 / 2, you hear 80, 80, 85, 85 and so on up to 100 BPM. With K3 OFF, A–B repeats at the song tempo. Trainer settings last until power-off and leave the saved tempo unchanged.

### Count-in

On HOME, close the FX menu. Hold **SEL** to see the shortcuts.

- **SEL + F4** (white key 8) cycles through Off, 1, 2 and 4 bars. Stop playback and press **PLAY** to hear the count for the selected meter. The first beat is accented. Press PLAY during the count to cancel. The choice lasts until power-off. Local PLAY defaults to one bar, with four beats in 4/4. External MIDI starts skip the count.
- Hold **HOME** to open **SETTINGS**. Turn **K3 (Sound)** to choose **HIHAT** (default) or **CLICK** (original metronome). HIHAT plays three closed hits and an accented open hit in 4/4. In every meter, the last pulse of each count-in bar is open. ROCK-1 remembers the sound across restarts. K4 selects Off, 1, 2 or 4 bars. Power-on always starts with one bar.

![SETTINGS K3 with HIHAT selected on the left and CLICK on the right](img/rock-count-sound.png)

In 4/4, let the open hi-hat ring on **4**. Start playing on **1** when the chord chart returns.

### Transposition

On HOME with FX closed, turn **K2 KEY** or use **SEL + OCT− / OCT+** to transpose by semitones. **SEL + A4** (white key 10) undoes the current sequence of changes. Loading another piece or editing Root on Global starts a new sequence. Tap **SAVE** to keep the new key in My Songs.

![One-bar count-in and transposition from E to F and back](img/rock-practice.png)

### Band dynamics and performance cues

On HOME, select BPM with FX closed. Turn **K3** to change DYNAM from 0 to 100. **SEL + K3** still changes Motion. The displayed value is the base setting. Song Mode softens Intro attacks by 20 points while retaining the base DYNAM value for rhythm and instrumentation. At DYNAM 50 you hear the full opening pattern. The last Chorus can reach 30 points above the base. The five ranges begin at 0, 20, 40, 60 and 80. Attacks change on the next step, density on the beat and arrangement on the bar. Start at 50.

![K3 dynamics, Solo, drum solo and a 6/8 count-in](img/rock-band.png)

Hold SEL and tap a key. A cue takes effect at the next bar or on PLAY. The underlying song keeps moving during breaks, drum solos and trades. Repeat a pending cue to cancel it. Outro takes priority.

| Key | Action |
|---|---|
| G4 | Leave Song Mode and loop a Solo (12 bars in BLUES, 16 elsewhere). Cue another section to exit. |
| B4 | Rest for one bar. Effects can ring out. |
| C5 | Play one ensemble hit and leave the rest of the bar open. |
| D5 | Cycle normal, half-time and double-time patterns at the same BPM. |
| E5 | Give the drums four bars. |
| F5 | Trade fours or eights. Play first, then let Keyboard answer. Press again to cancel. |
| G5 | While stopped, select 4/4, 3/4, 6/8, 12/8, 5/4 or 7/8. |

Tempo counts quarter notes. Count-in pulses per bar are 4, 3, 2, 4, 5 and 7 respectively. In compound meters the count marks dotted quarters. The 7/8 bass groups eighths as 2+2+3. Alternate meters use live accompaniment patterns. The saved sequencer stays at 16 steps and longer bars reuse steps 9–16 as needed. Dynamics, feel and meter are session settings.

### How the band follows the chart

On HOME with FX closed, hold **SEL** and turn **K1** to adjust Humanize. This edits the same 0–100 value as **Feel → K4**. Factory pieces start between 25 and 35 by genre. Punk, Metal and Thrash start at 25, Classic at 30, and Blues and Stoner at 35. Try 15 for a subtler feel. See [all 22 defaults](PIECES.md#humanize-by-style). Saved pieces keep their own settings. Higher settings increase the timing spread of bass, keys and drum hits around the groove and the dynamic range of take variation. The added delay skips the first step of each bar and the kick. MIDI clock and tempo stay fixed. Use **SAVE** to keep the setting with the piece.

The band adds a light snare pickup at four bars and a stronger snare and tom fill before a section change or at bar eight. Each genre cycles through eight variations drawn from a shared set of 16 fills. The chorus starts with a cymbal accent. Set **Humanize** to zero on Feel to disable these additions.

The bass approaches the upcoming root on the last beat or subdivision. Set **Move** to zero to bypass the new pickups.

Keyboard voicing favors common tones and avoids low clusters. Busy Verse and Chorus figures leave space at the end of alternate bars.

### Compare the Intros

Start each piece from a stop with **SONG FULL**, **DYNAM 50** and **Keyboard Comp Auto**. After the count-in, listen for the first instrument.

![HOME at the start of Painted Sky, Liquid Sun and Riptide Run with FULL and DYNAM 50](img/rock-intro-voices.png)

- **PSYROCK 01 · Painted Sky** opens on a sustained keyboard chord. The bass enters in bar two.
- **PSYROCK 03 · Liquid Sun** gives the first bar to the bass. Keyboard dyads answer in bar two.
- **SURF 01 · Riptide Run** leads with toms and kick. Bass and keys enter in the second half of the bar.

Use the four meters on HOME to follow the entrances. Tap **SEQ** to inspect the drum rhythm and **HOME** to follow the chords again.



The four-bar factory Intros end with a fill, a pause after beat three or a push into Verse. A shorter or longer Intro uses its actual final bar for that cue. Custom chords and section lengths still apply. If an opening sounds different, check the drum edits, bass pattern, manual Comp setting and DYNAM. Values below 40 simplify the parts. See the [piece list](PIECES.md) for all 220 arrangements.

After a live piece change, the next downbeat starts bar one. In CLASSIC 01, the final Bm lasts a full bar before Verse begins on E.

![Four complete Intro bars followed by Verse](img/rock-intro.png)

### Sections and Song Mode

**Song Mode is on at power-up.** Select a genre and piece, then press **PLAY**. The default FULL mode plays the whole arrangement, counts in again and repeats. Changing genre or piece preserves the current mode, even during playback. This also applies to changes queued with **SEL + PRESETS**. HOME shows the current section, bar number, section length and next section. LOOP means the current section will repeat. The chord chart follows the band. Verse uses the saved progression or generated walk. Other sections follow their generated or custom chord patterns. The table shows standard factory lengths. BLUES uses 12 bars each for Verse, Chorus and Solo. A My Songs arrangement can use a different order and lengths.

On HOME, hold **SEL** and tap a white key to switch at the next bar. For a temporary change, keep SEL down and hold one of the first six white keys, then release the key to return to the previous pattern. Picking a section manually exits Song Mode. A section chosen while stopped starts directly when you press PLAY.

| White key | Section | Bars | Band arrangement |
|---|---|---|---|
| 1 · F3 | Intro | 4 | A [piece-specific opening](PIECES.md) with a scored bass line, drums and keyboard part |
| 2 · G3 | Verse | 8 | The original groove and chord chart |
| 3 · A3 | Pre-Chorus (PRE) | 4 | Rising bass, offbeat chords and a drum pickup |
| 4 · B3 | Chorus | 8 | Driving bass, full chords and open hats |
| 5 · C4 | Bridge | 8 | Syncopated bass, split chords and tom accents |
| 6 · D4 | Fill | 1 | Two keyboard hits and a drum turnaround |
| 9 · G4 | Solo | 16 | Two passes through four chords. Keys support the downbeat and bass phrases change in four-bar groups. |

**Practicing a Solo.** On HOME, set K4 to **SOLO** to loop the section. For the regular backing, use **FULL** under GUITAR → Band and start at **DYNAM 50** on HOME. The singer rests, the keys play from bar one and the bass alternates between the kick pattern, the style’s groove and answering phrases. Listen for fifths and octave jumps at the ends of phrases. BLUES follows its own twelve-bar changes. TRIO, low dynamics and alternate feels can simplify the backing.

**SEL + E4** (white key 7) toggles Song Mode. While stopped, press PLAY to start. The SONG indicator marks full arrangement playback. The factory form lasts 80 bars, excluding the count-in. A custom order starts at its first enabled step.

On HOME, K1 adjusts TEMPO, K2 transposes KEY by semitones, K3 adjusts DYNAM and K4 selects SONG. Use SEL + A4 to undo transposition.

| K4 SONG | Playback |
|---|---|
| FULL | Default. Repeat the same piece with the selected count-in after the last enabled step. |
| REPEAT | Count in on the initial PLAY only. Jump directly from the last enabled step to the first. |
| VERSE, CHORUS, SOLO | Start with the selected section or switch on the next bar. Loop that section. |

### Guitar practice on FM-1

**Full-screen neck** — From any regular page, hold **SEL** and tap **ARP**. Repeat **SEL + ARP** to return to that page, or tap **HOME** for the main screen. The neck works in any song section. In the web emulator, hold **N** and tap **P**. **ARP** alone still opens JAM.

![SCALE shows the E Dorian notes and highlights C sharp before the change to A](img/rock-neck-scale.png)

![TONES keeps the Em chord tones and the upcoming C sharp target](img/rock-neck-tones.png)

In *Painted Sky*, turn K2 from SCALE to TONES. The E, G and B of Em remain visible. On the last beat before A, SCALE shows C♯ in green. TONES only marks targets that also belong to Em. Try moving from B at fret 12 on the B string to C♯ at fret 14 as the chord changes.

| Full-screen knob | Action |
|---|---|
| K1 Pattern | Cycle through A–E. MIDI CC 113 and 114 also change position. |
| K2 Show | Cycle SCALE, TONES, DEG and ARP DEG. DEG labels intervals from the song tonic. ARP DEG labels only current chord tones. R is the tonic, b3 the minor third. |
| K3 Land | Choose OFF, 1 BEAT (default) or 2 BEATS. |
| K4 Tempo | Change the playback tempo. |

![DEG and ARP DEG in the same position over E flat minor](img/rock-neck-degrees.png)

Follow the current chord at the top left. NEXT shows the upcoming chord when known. A dash means there is no confirmed change to show. Just before the change, green outlines suggest where to land. The compact guide uses two green dots beside the note. A red X still applies to the current chord. Wait for the change before sustaining that note.

**Regular HOME guide** — These settings are separate from the four full-screen knobs.

![GUITAR settings with the defaults on the left and Pattern B, Always, Trio and eight-bar trades on the right](img/rock-guitar.png)

Hold **HOME** to open Settings, then release it. Turn **SELECT** two clicks right from Settings, past Tempo Trainer to **GUITAR**. Return to HOME to follow the band. These choices last for the current session and leave saved arrangements intact.

| Knob | Choices | What to listen or look for |
|---|---|---|
| K1 Pattern | A–E | Start with A. Move one position at a time, keeping the notes common to both shapes. |
| K2 Guide | SOLO / ALWAYS / OFF | SOLO shows the neck during solos. ALWAYS follows the current chord during regular HOME playback. OFF keeps the chord display. |
| K3 Band | FULL / TRIO | TRIO leaves drums and bass behind your guitar. FULL restores the arrangement. |
| K4 Trade | 4 / 8 bars | On HOME, hold SEL and tap F5 (white key 15). Play for the selected length, then listen to Keyboard answer for the same length. Repeat the gesture to cancel. |

The diagram covers five frets in standard tuning, high E at the top. The ring marks the key center. Orange identifies the current chord root and blue marks other chord tones. Smaller dots show extra notes. Purple marks the blues flat fifth. Red **×** suggests a passing tone. Try holding a blue note over one chord and moving to the nearest orange note on the next.

![Painted Sky in E Dorian on frets 11–15, then the Bridge on HOME](img/rock-solo.png)

Turn K4 between FULL and REPEAT without interrupting the current bar. A manual section cue displays MANUAL. Press PLAY to stop or cancel a count. A foot controller ending stops after Outro. External MIDI clock retains control of the transport. With count-in off, FULL also restarts immediately.

Standard form: Intro 4 → Verse 8 → Pre 4 → Chorus 8 → Verse 8 → Pre 4 → Chorus 8 → Solo 16 → Bridge 8 → Fill 1 → Chorus 8 → Outro 3.

![Tin Roof Blues with a quick change on bar two of Chorus](img/rock-blues.png)

The default **BLUES** form also lasts 80 bars. After the four-bar Intro, play Verse, Chorus, Verse, Chorus and Solo, each for twelve bars. A one-bar Fill leads to the last twelve-bar Chorus and a three-bar Outro. Pre and Bridge are available as manual cues. The Chorus and Solo use a quick change to IV in bar two. HOME shows these rounds in four-bar groups. On the factory Mixolydian setting, the three principal chords use dominant sevenths. Older saved slots keep their own Verse and Bass settings.

![Bridge, Fill, Outro and the final chord on HOME](img/rock-ending.png)

At 104 BPM in 4/4 the song lasts about 3 minutes 5 seconds. Each genre has its own three-bar ending with a setup chord, a turnaround and coordinated final hits. The last bar resolves to the home chord. During Outro, HOME shows COUNT before a count-in, INTRO before a continuous repeat or END when playback will stop.

On a factory piece, **SEL + E4** switches from Song Mode to a four-bar Intro followed by a repeating Verse. For an immediate Verse loop, choose **VERSE** with HOME K4. Hold **HOME** and turn **SELECT** to adjust tempo. Keyboard Comp set to Auto and Bass set to Riff follow the arrangement. Custom comping and independent bass figures can override it.

### Recently Played

![Open Recently Played and turn K1 to select Radio in the DJ history](img/rock-recent.png)

Stop playback, release the keys and hold **SAVE**. Turn **SELECT** to **Recently Played** and press **SAVE**. Browse the last ten Smart DJ starts with SELECT, newest first. Songs skipped during count-in do not enter the list. HOME exits.

| Action | Result |
|---|---|
| PLAY | Start the source song in normal playback. Random parts can change. |
| GLO | Star the underlying genre piece. |
| SAVE | Copy the captured arrangement, instrument sounds, singer and four locked seeds to the first empty My Songs slot. A full library stays untouched. |
| K1 | Pick a profile for the next DJ session, even before the first song. |

History and the profile reset at power-off. Save a take before switching off. The copy captures the start of the performance. Later knob moves, live playing and JAM recordings stay out of the copy.

In **ALL**, SMART balances tempo and style. RADIO spreads genres out further. CHILL selects up to 105 BPM, DRIVE starts at 120 BPM, HEAVY focuses on hard rock and metal, and BLUES CLUB draws from blues and southern rock. Selection uses factory tempos. INSTRUMENTAL mutes the singer during DJ playback in any scope. The profile controls song choice independently of the SMART / ORIGINAL / SHUFFLE sound setting. SETLIST retains its order.

### Smart DJ and song navigation

![Smart DJ count-in, playback and the next title](img/rock-dj.png)

On HOME the genre and song title stay visible throughout the count-in. When you turn count-in off, look above the chord chart during the first bar of the Intro.

Open **SET LIST** with GLO and hold **SEL** while turning **K1**. Select **ALL** (default), **GENRE** (the current ten pieces), **FAV** (stars), **MY SONGS** (occupied personal slots) or **SETLIST** (performance order). Empty selections show EMPTY. Hold **SEL** and turn **K2** to cycle through SMART (default), ORIGINAL and SHUFFLE. Earlier two-mode builds stored SHUFFLE as the default, which now opens as SMART. Select SHUFFLE again for the full sound bank. The scope and sound option apply at the next DJ start.

On HOME, hold **SEL** and tap **PLAY** to start Smart DJ. In ALL, the current piece starts first if it matches the selected profile. Look for the yellow **DJ** badge beside the guitar in the header. The SONG knob also reads **DJ**. At the end of each full arrangement the count-in uses the incoming song’s tempo and your selected number of bars. OFF skips the count. This also applies to OCT song skips and immediate PRESETS changes during FULL playback. SEL + PRESETS keeps the next-bar transition without a count-in. In ALL, matching genre slots play in shuffled order, once each before the order repeats. If you start on an M slot, that copy takes its source piece’s place in the shuffle.

- Hold **OCT−** or **OCT+** for 0.6 seconds to move back or forward. Each hold moves one song. Returning to a song in the same shuffle recalls its sound choices.
- With Smart DJ off, the same holds follow the enabled Set list or genre and piece order. While stopped they just select a song. During playback they restart the selected piece in FULL mode. Close FX and leave the sequencer to use these shortcuts.
- Tap **PLAY** to stop, or press **SEL + PLAY** again to leave shuffle and continue in FULL. A requested Ending stops the band. External clock takes priority over automatic song changes.
- Factory pieces use the genre's acoustic kit. Keyboards and bass each cycle through three preset choices within the genre. ORIGINAL keeps the piece's instrument settings and your preferred singer or the singer stored with a PC song.
- SMART chooses from three keyboards, three basses and three complete acoustic kits for the current genre. SHUFFLE draws from the full sound bank.
- In both SMART and SHUFFLE, the choices follow playlist position. The first singer is MALE or FEM, then the two alternate. Going back to the same position restores the same choices. Brightness and Humanize each vary by up to six steps. Tempo, key, vocal enable and mix come from the piece. These changes are temporary unless you explicitly tap SAVE. Save your own edits before moving across genres.

For the earlier section-based mix, press PLAY on the Smart DJ settings page with shuffle off.

### Live Jam

![Jam instrument selection with K1](img/rock-jam.png)

**ARP** opens Jam. K1 selects **VOX**, **KEYS** or **BASS**. Each boot starts with VOX. K2 selects SCALE or HARP. KEYS and BASS also offer CHORDS. K3 shifts the octave. K2 and K3 control the built-in keys.

**K4 Ext MIDI** sets the external keyboard mode for both USB and Bluetooth. **FREE** (default) keeps chromatic notes, **SCALE** puts the song scale on the white keys and **CHORD** builds triads for KEYS or BASS. The instruments still use their own registers. Try a chromatic run in FREE, then turn K4 to SCALE and play the same keys.

**Playing in SCALE.** On the FM-1 use K2. On an external keyboard use K4. Start on middle C (the fifth white key from the left on the FM-1) for the song root. Move along the white keys for successive scale notes. The small marks on the panel display show the roots. With a pentatonic scale the root returns after five white-key steps. Black keys supply other pitches, so alternating white and black keys can reverse pitch direction. For a strictly ascending scale on every key, choose HARP on the panel.

**SCALE lights.** While the band plays, the brightest keys mark the current chord root. Other chord tones and scale notes glow at 20% brightness, except for caution notes. Unlit keys include caution notes and pitches outside both the chord and scale. You can still play them. Pressing any panel key lights it fully. When stopped, the song root shines brightest and all other scale notes glow at 20% brightness. The on-screen keyboard follows the same guide.

| Physical key | C | D | E | F | G | A | B | C |
|---|---|---|---|---|---|---|---|---|
| E Dorian | E | F# | G | A | B | C# | D | E |
| A minor pentatonic | A | C | D | E | G | A | C | D |

JAM records the resulting notes. Previously recorded notes keep their pitches. Very low or high notes can fold by octaves at the instrument's range limits.

The sustain pedal (CC64) holds notes until release. The modulation wheel (CC1) adds vibrato. JAM records the longer note durations, while pitch bend and wheel gestures are live only. Release the pedal before saving.

For a live vocal, press **LFO** and choose a singer with K2, then press **ARP**. Play while stopped or over the band. The most recent key takes priority. Release it to return to an earlier held note. Jam temporarily replaces the automatic vocal, even in Intro and with the generator off. Leaving Jam or selecting another instrument restores the automatic vocal controls. Hold SEL while playing for accents. Return to HOME before using SEL and the white keys for arrangement changes.

### Wireless JAM

**BLE MIDI keyboards and controllers.** Use v0.9.8 or later on an FM-1. Wireless JAM is unavailable on v0.9.7 and in the browser emulator.

Automatic scanning starts about two seconds after power-on. With Bluetooth enabled, the FM-1 runs audio on one core and uses a compact stereo reverb. Under heavy load it can mute the reverb return while the band keeps playing.

1. Power on the FM-1 and the keyboard in either order. Leave Bluetooth MIDI enabled on the keyboard. The FM-1 starts searching automatically. No computer, receiver or MIDI menu setup is needed.
2. Press **ARP on the FM-1** to open JAM. **BT...** means scanning, **LINK** means connecting and **BT ON** means MIDI is ready. You can enter JAM before the link is ready.
3. Turn **K1** to choose **VOX**, **KEYS** or **BASS**. Play with the band stopped, or press **PLAY** and join in. Listen through the FM-1. The wireless link carries MIDI only.
4. To record, tap **REC** and play after the count-in. Press **PLAY** to stop, release the keys and tap **SAVE**. A blue note on HOME confirms the saved take.

K4 selects the input mode. Velocity controls attack, and strikes at velocity 110 or higher record as accents. Leaving JAM, changing voices or losing the link releases held wireless notes. The FM-1 resumes searching after a disconnect. Wireless transport controls are not mapped.

**Compatibility.** ROCK-1 looks for the standard BLE MIDI service in a connectable advertisement or its scan response. The name can be anything, including blank. Only one wireless device connects at a time. If several are nearby, enable discovery on just the one you want. Bluetooth audio, proprietary wireless receivers and devices requiring a passcode or a companion app may not work. The SMK-25 II has been tested over Bluetooth and direct USB-C. Other models have not been verified on hardware.

**Troubleshooting.** If **BT...** persists, disconnect other Bluetooth hosts. On the SMK-25 II, hold **BT** to enable discovery. **BT OFF** means the radio has not started. This can also happen on a recovery boot after a radio startup error. For USB diagnostics from a computer, leave USB host off and run `python tools/fm1log.py --ble`. Link and MIDI counters reset at boot.

### Wired USB keyboard

**Connect the keyboard and press ARP on the FM-1.** JAM temporarily switches the FM-1 to USB host mode when no active computer connection is detected. You do not need to change Notes, the MIDI channel or the USB host setting. ROCK-1 looks for a USB MIDI 1.0 input regardless of brand. On a composite device, it prefers an interface that sends notes to the FM-1. Devices requiring a proprietary driver or offering only MIDI 2.0 UMP are not supported.

1. Use a class-compliant USB MIDI keyboard and a data cable. The FM-1 does not supply USB bus power. If direct connection fails, connect a powered hub’s upstream port to the FM-1 and plug the keyboard into the hub.
2. Press **ARP** and wait for **USB ON**. Allow a moment after unplugging a PC. If a PC is actively using the port, ROCK-1 keeps that connection and you can still use Bluetooth.
3. Choose **VOX**, **KEYS** or **BASS** with **K1**. Use **REC** to start recording. Play after the count-in, stop with **PLAY**, release the keys and press **SAVE**. The same note, duration and accent rules apply to USB and Bluetooth. Pitch bend works live on both inputs and is not stored in a take.
4. When a USB MIDI input is present it takes priority over Bluetooth to avoid duplicate notes. Unplug it to return to a connected wireless keyboard. Leave JAM with **HOME** before reconnecting a PC. A manually enabled USB host stays on.

**If USB ON never appears**, allow about five seconds for the initial retries. The FM-1 checks whether USB frames are advancing and tries a second host startup sequence if the keyboard does not answer. During a fresh JAM, check the line beside OCTAVE. You can also hold HOME, select MIDI IN and switch K3 USB host ON for a manual test. Switch it OFF again before reconnecting a PC.

| Display | What to check |
|---|---|
| USB PC | Disconnect the computer and return to JAM. |
| USB SEARCH | The host is looking for a device. Check the data cable, keyboard power and hub. |
| NO SOF | The host frame counter did not advance during the check. Try a powered USB data hub or powered OTG adapter. |
| NO ANSWER | The FM-1 could not read the first device descriptor. Note the E, L and D codes and try external USB power. |
| USB NO INPUT | A MIDI device connected without a usable MIDI input endpoint for the FM-1. |

The FM-1 does not power the USB bus. Even a battery-powered keyboard may require external USB power for data. If direct USB-C fails, try a powered data hub or powered OTG adapter.

Outside JAM, MIDI IN settings still apply. For example, set Notes to MPK for the existing keyboard and pad mappings, or FOOT for foot controls.

### JAM Recorder

![Recording, then HOME with a red unsaved note and a blue saved note](img/rock-jam-recorder.png)

1. Press **ARP**. Choose VOX, KEYS or BASS with **K1**. Tap **REC**. From a stop, wait for **ARM** to change to **REC** after the count-in. During playback, recording starts at the current position.
2. Play the built-in keys or a connected MIDI keyboard. Hold **SEL** for accents on the FM-1 or play at velocity 110 or higher on the external keyboard. You can switch instruments with K1 during the take. The counter includes every tone of a chord.
3. Tap **REC** to finish while the band continues, or press **PLAY** to stop both. **NEW** on Jam and a red note on HOME mean the take is unsaved.
4. Release the keys and tap **SAVE** on any performance page. This stores the current arrangement and its take. Saving during recording ends the take. Wait for the slot and title, such as **SAVED M01 Painted Sky**, or a blue note on HOME.
5. Start the same song again with **PLAY**. Your recorded instruments replace their automatic parts, including rests before the first note. Press **SEL + REC** in Jam to mute or restore the take. The muted note on HOME is gray.

![An unsaved take, the two recordings in memory and confirmation before replacing one](img/rock-jam-full.png)

**JAM MEMORY FULL** appears when a new recording or copy needs space and both recordings are in use. Choose the recording to remove with **SELECT**, check its song title and number, then press **SAVE** twice. The displaced song keeps its arrangement. **HOME** cancels. Saving a new performance on an already linked song updates that song’s recording directly.

Earlier JAM1 takes still play. New and edited takes use JAM2. Keep a pre-upgrade backup for older firmware. Each of the two recording slots holds up to 2,200 notes or about 341 bars in 4/4, whichever comes first. Use internal clock to record. Keep the original meter for playback. See the [JAM Recorder guide](JAM-RECORDER.md) for timing and storage limits.

### Effects and song controls

**FX** opens the effects menu. Tap a key to latch an effect or hold it for a temporary effect. **SEL + a key** opens that effect’s settings. Use **OCT−** in the FX menu to clear effects.

Tap **SAVE** to store the current song and JAM. Hold **SAVE** for 0.6 seconds while stopped to open **SONG MANAGER**.

### Band Mix

Hold **GLO** while tapping a white key. Release GLO to return to the page you were using. A track solo isolates a part. **HOME K4 SOLO** loops the guitar solo section.

![Band Mix and the Smart DJ settings](img/rock-band-mix.png)

| Action | Drums | Bass | Keys | VOX |
|---|---|---|---|---|
| Mute | F3 | G3 | A3 | B3 |
| Solo | C4 | D4 | E4 | F4 |

**G4** clears track mutes and solos while preserving latched effects and knob positions. It leaves the vocal mode, its own mix setting and JAM playback controls alone. Tap **A4** in time for tempo. On **Mixer**, tap C5, C♯5, D5 or D♯5 for a scene, or hold for 0.6 seconds to store one. B3 switches between Undo and Redo when available.

### Settings and shortcuts

Hold **HOME**, release it and turn **SELECT**. The eight pages wrap in both directions.

| Page | Controls |
|---|---|
| Settings | Theme, tuning, count sound and bars |
| Tempo Trainer | Start, target, increment and passes |
| Guitar | Pattern, guide, band and trade interval |
| Smart DJ | K1 source, K2 sounds, K3 AUTO / WAIT for the slot selected by K4 |
| USB & MIDI | USB level, MIDI output, map and audio layout |
| MIDI In | Keyboard or foot control, channel, USB host and knob CCs |
| Display | Zoom, saver, lights and scanlines |
| System Health | CPU, XRUN, crash count and stack space |

**SEL + PLAY** starts full-song Smart DJ. **PLAY** alone keeps its usual transport function in settings. The old Auto DJ MIDI pad and CC 62 now use full songs. GLO + F5 no longer starts a second DJ. Smart DJ shares its options with Set List.

Hold **FX** for effect details. Turn SELECT through the effects to Scream and Auto FX. DJ Snips remains the fourth FX bank. Visuals appear through the Display saver. Repeated HOME taps no longer enter Perform or a visualizer.

### Stereo reverb

In v1.0.2 the keys, snare and hi-hats send more sound to the room. Listen to the tail after a snare hit while adjusting the overall level.

Close the FX menu and turn **SELECT** to the **FX** tab. Its two pages control the sound of the whole band. On **Space**, K3 sets how much signal goes to the reverb. K4 changes how long the tail lasts. Try **Reverb 65** and **Size 75** to hear the differences clearly.

![Space and its Reverb detail page](img/rock-space.png)

Hold SEL and turn SELECT one step right to **Reverb**. Keep the other knobs steady and turn **K1** while listening to the space after a snare hit.



| K1 type | What to listen for |
|---|---|
| ROOM | Short, close reflections. Try it on a blues shuffle. |
| STAGE | More space between reflections, with a clear backbeat. |
| PLATE | A bright, dense tail behind the snare or vocal. |
| HALL | A long, soft decay that blends sustained keyboard chords. |

**K2 Damping** softens the high frequencies as the sound fades. **K3 Predelay** sets the gap before the reverb begins, from 6 to 30 ms. **K4 Width** spreads the reflections between the speakers. At zero the reverb is centered. The curve illustrates the selected profile.

Version 1.0 replaces the earlier Plate, Shimmer and Gated choices with these four profiles. Check the type and width when revisiting an older arrangement. Under heavy CPU load, the FM-1 can temporarily mute the reverb to keep the dry band playing.

### MIDI foot controllers

Hold **HOME** for settings and turn **SELECT** to **MIDI IN**. Set **Notes** (K1) to **FOOT** and choose **Channel** (K2) to match the pedal or select All. In the browser, also click **Connect MIDI**. A MIDI Learn assignment takes priority over a pedal command.

For a class-compliant USB MIDI controller connected directly to the FM-1, use a powered hub and enable **USB host** (K3). Switch it off before connecting to a computer. The FM-1 starts in USB device mode after each power cycle.

Configure four momentary switches to send 127 on press and 0 on release. A tap acts on release. Holding for 600 ms triggers the second action once and cancels the tap.

| Switch | MIDI CC | Tap | Hold |
|---|---|---|---|
| A | 80 | Play, stop or cancel the count-in | Start the ending at the next bar (three bars by default) |
| B | 81 | Queue a fill | Cue a one-bar break |
| C | 82 | Chorus | Verse |
| D | 83 | Loop Solo | Repeat the current Solo once at its configured length |

To keep the automatic arrangement, let Song Mode reach Solo on its own and hold D during the solo. One extension can be pending at a time. After the extra Solo, playback continues to the next enabled step. In the factory form this is Bridge, or Fill in BLUES. Tapping D instead leaves Song Mode and loops Solo until you cue another section. Tap C to go to Chorus or hold C to return to Verse.

Use **CC 11** for an expression pedal. Its full travel controls Band Dynamics from 0 to 100. For switches that only send a press, send a value of 64 or higher on **CC 102–109** for Play/Stop, Fill, Chorus, Solo loop, Ending, Break, Verse and Extend respectively. From v0.9.9 onward, **CC 110** selects the previous song and **CC 111** the next.

The 1.0.1 FOOT profile also accepts these single-action controls. Send 127 once per press and 0 on release.

| CC | Action |
|---|---|
| 112 | Switch the guide between Always and Off. From Solo, the first press chooses Always. |
| 113 / 114 | Next / previous guitar pattern, wrapping between A and E. |
| 115 / 116 | Toggle Trio / cue or cancel an exchange of fours or eights. |
| 117 | Mark A, mark B, then clear the inclusive loop. Use local FULL playback with DJ off. |
| 118 | Repeat the current section, then press again to release. Clear A–B first. Excludes Outro, endings, DJ and extended solos. |
| 119 | Toggle the trainer increment between zero and the last positive step (initially 5 BPM). Set A–B and a target above the starting speed. |

## 7. Storage and compatibility

### Song Manager on the FM-1

Tap **SAVE** on a genre piece to keep your version in the first free **My Songs** slot. **SAVED M01** means M01 is now active. Tap **SAVE** again to update M01. With Set list off, PRESETS browses the original genre pieces.

![SAVED M01 for Painted Sky, My Songs in Song Manager, and the saved take in M01](img/rock-save.png)

Stop and hold **SAVE** for 0.6 seconds. Turn **SELECT** to **My Songs**, tap **SAVE** and select M01. Press **PLAY** once to load it and again to listen.

**MY SONGS FULL** means all 18 slots are occupied. A tap leaves them intact. Stop, hold **SAVE** and open **Save As**. Choose a destination, check its title and press **SAVE** twice to replace it. This also replaces any JAM linked to the destination.

**EDITED** marks pending changes. **SAVED** identifies a stored arrangement. The note icon shows whether the song has a JAM recording. An **M01–M18** tag identifies a personal copy. **S01–S16** shows the active setlist position.

Stop playback, release the keys and hold **SAVE** for 0.6 seconds. Turn **SELECT** to choose an action, press **SAVE** to open it or **HOME** to cancel.

![Save As copies M01 to M02 with an independent JAM](img/rock-songs.png)

| Action | How to use it |
|---|---|
| Save As | Turn SELECT to choose M01–M18. Press SAVE to copy the arrangement, title and linked JAM. An occupied slot requires confirmation. The copy becomes active. |
| My Songs | Select an M slot and press PLAY to load it. Press PLAY again on HOME to start. |
| Rename | SELECT moves the cursor. K1 changes a character. EDIT clears it. SAVE stores up to 12 characters. Clear all characters to restore the original title. |
| Reload | Press SAVE to discard unsaved edits, including a pending JAM, and reload the current song. |
| Delete JAM | Confirm with SAVE to remove only the recording. If a new take is pending, Discard new JAM brings back the previously saved take. |
| Restore Original | Confirm with SAVE to reset the genre arrangement. Its JAM stays linked. For M slots use Reload. |

![Rename a copy, reload the saved version or delete just the recording](img/rock-reload.png)

**18 personal arrangements share two recording spaces with the genre pieces.** Saving a genre piece with a previously stored JAM to an empty M slot moves the recording link to that slot and reuses its recording space. Copying from one M slot to another with Save As needs a separate recording space. If both are occupied, check the replacement prompt before continuing. To keep a new performance independent of an existing recording, make a copy before playing.

Startup recalls the last song played. To revisit a personal copy, open **My Songs**. Favorites and Set list entries point to the original genre pieces.

### PC Song Manager

**PC Song Manager** · Use the paired local PC Song Manager and matching firmware. In Chrome or Edge, start with **+ New Song** or open a library arrangement with **Edit Song**.

**Song order** holds up to 24 steps. Drag a step, use **Earlier** or **Later**, or choose **Insert after**, **Duplicate** or **Remove**. Repeated sections start with shared chords and always share length. **Off** skips every occurrence. **Restore default order** clears unique chords and local key shifts while keeping shared chords and lengths.

Choose **Verse 2 → Make unique** in the order to change only the second Verse. **Use shared chords** reconnects it. A unique Verse uses 10 of 46 bytes. Choose **Step key** on any step to transpose it by up to six semitones either way. For example, **+2 st** on the final Chorus lifts it a whole tone. The next step returns to the song key unless it has its own shift. A Step key change leaves the recorded JAM notes in place. Transposing the whole song also transposes JAM playback. [Try the Pedalboard arrangement](PC-SONG-MANAGER.md#play-the-pedalboard-demo).

![Pedalboard with a whole-tone lift in Chorus 2](img/rock-pc-lift.png)

![The second Verse starts at bar 13 in this 88-bar arrangement](img/rock-pc-studio.png)

Select a step to edit its **Chord progression** and **Length**. Verse **Auto** follows the programmed slots. **Fit to Verse** shortens the slots to fit a fixed Verse. Other sections use one cell per bar. **Restore Auto** restores generated chords. Click **Load Song** once. Further edits refresh the chart and MIDI automatically. Select a step in **Song order** and click its loop button, such as **Loop Verse**, to rehearse that occurrence. Click again to stop. The loop always uses ROCK-1 sounds. Exports cover the whole song.

Stop the FM-1, save any pending JAM and close the device menu. Choose **Connect FM-1 → My Songs**, select the slot and click **Edit Song**. The original style stays fixed. **Update Mxx** replaces that slot and keeps the JAM at its original times. **Save As** writes a separate arrangement without the recording. Check the fit of recorded notes after changing the order or length.

Use **Save song** to keep an editable `.rock1song` file and **Open song** to reopen it. This file contains the arrangement only. Use **Save backup** to preserve JAM recordings as well. To send a copy, stop the FM-1, save any JAM and exit the device menu. **Connect FM-1**, select a free M01–M18 destination and choose **Send to FM-1**. Allow the backup download and wait for verification. On the FM-1 hold **SAVE**, open **My Songs**, turn **SELECT** and press **PLAY**. After an interruption, reconnect and check My Songs before retrying. See the [studio guide](PC-SONG-MANAGER.md).

### Listen, export and back up

**Load Song → Download WAV** saves a stereo 44.1 kHz, 16-bit mix with the linked JAM and one second of decay. It uses ROCK-1 sounds even when GM is selected. Choose WAV to keep the sound or MIDI to edit individual notes and tracks.

For offline use, extract the entire Offline Studio ZIP. Open `manager/ROCK-1-Song-Manager.html` in Chrome or Edge. Keep the sibling `emu` directory in place for **Open in Emulator**. After loading a song, click a section heading to loop it or mark a range with **A–B**. Open **Tempo Trainer** to raise the tempo across passes. In **Mixer**, reset the mix before a full export or use **Download stems ZIP** for separate parts. [Rehearsal and setlist workflow](PC-SONG-MANAGER.md#rehearsal-and-live-performance)

Use PC Song Manager v1.0.4 or later for JAM2 recordings. [Open PC Song Manager](https://youlsaion.github.io/ROCK-1/manager/) and check the version in the footer, or get the matching PC Song Manager ZIP from [GitHub Releases](https://github.com/youlsaion/ROCK-1/releases), extract it and open **ROCK-1-Song-Manager.html**. Select **Connect FM-1** and allow MIDI SysEx, or choose **Open backup** to use a local file. The web app starts in **All songs** and switches to **Saved on FM-1** or **Saved in backup** after reading the library. The original v1.0.1 ZIP starts in **Saved**. The blue note counts the individual notes in a JAM recording. **All songs** includes all 220 genre pieces.

![The Saved library and a chord chart for an 80-bar performance](img/rock-pc-manager.png)

- **Listen** — Choose **Load Song**, then **Play MIDI**. ROCK-1 uses the firmware sounds. GM plays the MIDI through a General MIDI synth. Click any bar to jump there. **Pause** holds your place and **Resume** continues. **Stop** returns to the beginning.
- **Practice** — The yellow bar and underlined chord follow playback. Clear **Follow chart** to scroll independently. The Solo Guide stays visible. Choose **Pattern A–E** for the five-fret shape you want to play and print. On the computer, open **Guitar Practice** for a full-screen guide, a 24-fret view and live mutes. **Land on** sets the green target cue in v1.0.2. **Share backing** copies the arrangement and practice settings into a link. See the [Song Manager guide](PC-SONG-MANAGER.md#guitar-practice).
- **Export** — **Download MIDI** saves one Type 1 file with separate tracks for the band and any JAM parts. It includes tempo, meter, section markers and chord text. Your player supplies the instrument sounds. **Print / PDF** opens the browser print dialog. **Chord sheet** downloads a text chart. The chart and MIDI follow the same pass without a count-in. RAND parts can differ from an earlier live performance.
- **Rename** — Choose **Rename**, edit the title and click **Apply**. Repeat for other songs, then click **Sync FM-1**. This sends names only. Look for **NAME UPDATED** on the device and **✓ Synced** on the PC. Keep playing if the hardware supports seamless writes. If busy, stop and retry.
- **Back up** — Choose **Save backup** before changing firmware. Keep a copy of the original file before editing. A full backup restore through a compatible installer still requires a restart. See the [PC Song Manager guide](PC-SONG-MANAGER.md).

A genre arrangement saved by an earlier version still takes precedence over its factory settings. Saving to a new M slot leaves the genre arrangement intact. Older sound numbers can select different instruments in ROCK-1. The former Acid and Pluck positions are silent to preserve storage and routing compatibility. The old Pad part is now Keyboard.

Browser storage is separate from the FM-1 and from PERF-1. A different browser profile or site address can have a different set of saves. Back up pieces before clearing browser data.

## 8. Factory progressions

Tempo ranges cover the factory bank. Degrees and durations describe the Verse of piece 01. Count degrees within the listed scale. Repeated degrees occupy separate slots. For example, VII in E Mixolydian is D.

| Genre | Style | BPM | Scale | Chord degrees | Bars per chord |
|---|---|---:|---|---|---:|
| CLASSIC | Classic rock | 110–124 | Mixolydian | 1–7–4–1 | 1 |
| BLUES | Blues rock | 88–102 | Mixolydian | 1–1–4–1–5–4–1–5 | 2–2–2–2–1–1–1–1 |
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
| POST | Post-rock | 80–94 | Lydian | 1–2–5–2 | 2 |
| SHOEGAZ | Shoegaze | 114–128 | Lydian | 1–2–2–2 | 2 |
| GLAM | Glam rock | 116–130 | Mixolydian | 1–7–4–5 | 1 |
| POPPUNK | Pop punk | 160–174 | Ionian | 1–5–6–4 | 1 |
| METAL | Heavy metal | 144–158 | Aeolian | 1–6–7–1 | 1 |
| THRASH | Thrash metal | 176–190 | Phrygian | 1–2–1–7 | 1 |
| DOOM | Doom metal | 70–84 | Phrygian | 1–2–6–1 | 2 |
| STONER | Stoner rock | 86–100 | Aeolian | 1–7–4–3 | 2 |

For BLUES 01, the first two slots hold I for four bars in total. Play IV for two bars and I for two, then V, IV, I and V for one bar each. The quick change to IV in bar two belongs to Chorus and Solo.

### Factory arrangements

These are the starting tempo, drum kit and Verse keyboard part for piece 01 in each genre.

| Genre | Style | BPM | Kit | Keyboard | Part |
|---|---|---:|---|---|---|
| CLASSIC | Classic rock | 116 | Maple | B3 Clean | Chord and high reply |
| BLUES | Blues rock | 94 | Club | Upright | 12-bar shuffle or walking bass |
| HARD | Hard rock | 128 | Arena | B3 Growl | Strong chords and offbeats |
| PUNK | Punk rock | 178 | Fast Birch | Rock Piano | Short outer notes |
| GRUNGE | Grunge | 102 | Basement | Reed Amp | Low chords with space |
| INDIE | Indie rock | 124 | Dry Maple | Suitcase 73 | Rising and falling arpeggios |
| ALT | Alternative rock | 110 | Studio | Dirty Wurli | Syncopated chords |
| GARAGE | Garage rock | 148 | Garage | Red Combo | Offbeat organ |
| SURF | Surf rock | 154 | Surf | B3 Perc | High chord answers |
| PSYROCK | Psychedelic rock | 104 | Vintage | Tape Flute | Flute melody |
| PROG | Progressive rock | 132 | Prog | Tape Str | 3+3+2 arpeggios |
| FUNKROK | Funk rock | 108 | Pocket | Clav D6 | Sixteenth-note offbeats |
| SOUTH | Southern rock | 112 | Southern | B3 Gospel | Gospel chords |
| FOLK | Folk rock | 98 | Felt | Felt Piano | Folk arpeggios |
| POST | Post-rock | 86 | Hall | Studio Grand | Sustained arpeggios |
| SHOEGAZ | Shoegaze | 120 | Wash | Dream Keys | Full-bar sustain |
| GLAM | Glam rock | 122 | Stadium | Honky Tonk | Alternating bass notes and chords |
| POPPUNK | Pop punk | 166 | Pop Birch | CP Electric | Downbeats and short replies |
| METAL | Heavy metal | 150 | Iron | String Mach | Low riff |
| THRASH | Thrash metal | 182 | Speed | Rock Piano | Clipped riff |
| DOOM | Doom metal | 76 | Doom | Tape Choir | Long low and high notes |
| STONER | Stoner rock | 92 | Desert | Tape Cello | Low chords with a high reply |

## 9. Troubleshooting

- **Saved on FM-1 is empty.** If you have no saved songs or JAM takes, choose **Browse all songs** to see the factory library.
- **Send to FM-1 is disabled.** Use matching firmware and manager, connect via USB and check for a free M slot. Sync pending titles. For **Update Mxx**, open the original from the connected device and make a change.
- **Sync FM-1 is disabled.** Connect over USB with v0.9.7 or later, then apply a changed title. An opened backup is for local editing only.
- **My recording is missing.** Check the song number and M tag. A gray note means muted. Use SEL + REC in Jam. If the meter changed, restore the meter used while recording.
- **A pedal responds only every other press.** Set it to momentary mode. Use 127 on press and 0 on release. For a controller that sends only one message, use CC 102–109.
- **A pedal changes the wrong parameter.** Check the MIDI IN channel and any MIDI Learn assignments. A learned control takes priority.
- **The solo keeps looping.** A tap on D starts a manual loop. Hold C to return to Verse. For a single extension, start Song Mode and hold D during its scheduled Solo.
- **No sound in the browser.** Click Switch on, check PLAY and the output volume, then check the track mutes.
- **A section keeps repeating.** A manual section cue exits Song Mode. If SONG is off, tap **SEL + E4** on HOME to run the complete song. A manually selected Fill repeats every bar until you cue another section.
- **One chord keeps playing.** If Freeze is on, tap **REC** again on HOME. Check the programmed slot durations and inspect Hold slots. A one-slot programmed loop repeats a single chord.
- **The title matches but the arrangement sounds different.** Check for an existing save in that slot before resetting anything.
- **The installer cannot see the FM-1.** Check the data cable, close competing MIDI applications and grant SysEx access.
- **Reporting a problem.** Include the version, device or browser, genre, piece number, tempo and steps to reproduce. Contact [youlsa](mailto:youlsa@i-on.net).

ROCK-1 derives from PERF-1 0.16.3+ at revision 3492f6a. See [LICENSING.md](../LICENSING.md) for credits and distribution terms.
