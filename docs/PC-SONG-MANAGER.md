# ROCK-1 PC Song Manager

**ROCK-1 1.0.6 · PC Song Manager and FM-1 firmware**

Click **ROCK-1 ↗** in the header to open the [GitHub project](https://github.com/youlsaion/ROCK-1) in a new tab.

Choose **ROCK-1** to hear the v1.0.4 bass sounds, drum fills and keyboard responses. In the song editor, adjust **Humanize** to change timing and accents. Factory settings range from 25 to 35. WAV export uses the same engine. GM playback uses a separate synthesizer. A MIDI file carries notes and timing, so the receiving instrument determines the final sound. Open the local `ROCK-1-Song-Manager.html` in desktop Chrome or Edge. You can compose and export without a device. For USB transfer, use an FM-1 running v0.9.9 or later for setlists or v0.9.8 and later for individual songs. Earlier builds may lack support for custom lengths, song order or individual section changes.

## Rehearsal and live performance

### Quick Play

![Quick Play with the Dorian filter and Painted Sky loaded](img/rock-quick-play.png)

Press **▶** beside a title to load and play immediately. Selecting another play button cancels the previous load. Choose **Recently played** for the last ten library entries on this browser. The FM-1 keeps a separate DJ history.

**Filters** combines tonic, major or minor family, BPM limits, scale and difficulty. Blues selects the blues genre. Pentatonic includes songs whose Verse roots fit the corresponding major or minor pentatonic scale, even in a seven-note mode. Use **I V vi IV** or **1 5 6 4** to find consecutive Verse degrees. Easy means up to 110 BPM and four different Verse degrees. Moderate goes up to 145 BPM and five degrees. Other songs fall under Fast / complex. **Random** starts one matching song.

### Guitar Practice

![Drop D with minor pentatonic scale degrees over E minor](img/rock-guitar-degrees.png)

Pick **Auto**, a pentatonic scale, **Blues**, **Full scale** or **Arpeggio** without restarting playback. Arpeggio shows only the current chord tones. **Degrees** counts from the tonic, so A minor pentatonic reads R, ♭3, 4, 5, ♭7. Green rings indicate suggested next notes within the selected view.

Choose **Standard**, **Drop D** or **Half step down** and a capo from 0 to 12. Fret numbers count from the nut. The left edge labels show the pitches at the capo. A covered shape moves up the neck. **Left-handed** reverses the fret order. These preferences stay in your browser and do not transpose the band or change the printed chart.


Choose **Load Song → Guitar Practice**. Use **Full screen** for a music stand. The large chord is playing now. NEXT follows the chart, including the jump back to A on a loop. **Close** returns to the chart while the music continues. **Stop** ends playback.

![Guitar Practice showing Painted Sky across all 24 frets with the VOX track muted](img/rock-guitar-practice.png)

1. Choose a five-fret **Pattern A–E** or **Full · 24 frets**. The leftmost column in Full is the open string. High E is at the top. Orange is the chord root, turquoise marks other chord tones and a yellow ring marks the tonic. Try the × notes in passing.
2. Press **Play**. Tap **Mark A** during the first bar of a phrase and **Mark B** during the last. Both bars are included. **Loop Solo** jumps to the first solo if the arrangement has one. **Tempo Trainer** lets you enter exact bar numbers and speeds.
3. Tap a track under **Mute** to make room for your part. Mute Keys and VOX for a trio with your guitar. Use **Mixer** to adjust levels. These controls also affect exports. Reset the mixer before exporting a full band.

**Land on (v1.0.2)** — In Guitar Practice, choose **Last beat**, **Last 2 beats** or **Off**. A green ring marks the next chord’s thirds and sevenths. If neither is in the voicing, the guide picks a nearby chord tone. For Am7 → D7, try landing on F♯ or C as D7 starts. A × inside the ring means the note is still a passing tone over the current chord. At the end of an A–B loop the targets follow the jump back to A.

![Pattern A in Painted Sky with C sharp highlighted in green before Em changes to A](img/rock-guitar-landing.png)

Try **PSYROCK 01 · Painted Sky** in Pattern A. Near the end of bar 2, the two green circles mark C♯ on the B and D strings. Play either one when the large chord changes to A. For the same exercise on FM-1, press **SEL + ARP**. See [Full-screen neck](MANUAL.md#guitar-practice-on-fm-1).

### Share a backing

Open **Share backing** and scan the QR code or choose **Copy link**. The QR code is generated locally and requires the v1.0.5 web player or later. On a phone, **Play Along** starts the shared practice range. **Guitar Practice** opens the neck and **Open Song Manager** takes you to the editor. Playback waits for your tap.

![Play Along on a phone with the first four bars of Painted Sky](img/rock-play-along.png)

The link holds one arrangement, including its title, key, tempo, section edits, mixer settings, pattern and trainer range. It excludes JAM notes, unrelated songs and the device backup. Anyone with the link can read the arrangement. No upload is needed.

Open the link in Chrome or Edge to start [Song Manager](https://youlsaion.github.io/ROCK-1/manager/) with an editable copy. To use it offline, open the standalone HTML file, choose **Open link**, paste the entire URL and click **Open pasted link**. Plain copied links work from 1.0.1 onward. Neither starts playback or writes to the FM-1. Press **Play** for the whole song or **Loop** for the shared range. If a messaging app cuts off a long link, send the song file instead.

### Repeat and speed up

1. Select a song and click **Load Song**. Click the heading above a section to loop that occurrence, including any local chords and key change.
2. For a custom passage, click **A–B** and click its first and last bars. Both ends are included. A second way is to click the first bar and Shift-click the last. The yellow line shows the range. **Loop** restarts it.
3. Open **Tempo Trainer**. For example, set bars 9–12, start 80 BPM, goal 120 BPM, add 5 BPM every 2 loops. Check **One-bar count-in** for a lead-in and click **Start loop**. Set start and goal equal for a steady tempo. The allowed range is 70–190 BPM and a loop can last up to five minutes.
4. The chart and guitar guide follow the band. The trainer renders ROCK-1 sounds at each tempo to preserve pitch. If a faster pass needs more time to render, the band repeats at the current tempo until a complete loop boundary. Use **Pause**, **Resume** or **Stop** as usual.

![Repeat bars 9–12 twice at each tempo, from 80 to 120 BPM.](img/rock-pc-trainer-rc1.png)

Practice does not change the saved song. Exports use the full arrangement at the song tempo.

### Mixer and stems

Click **Mixer** after loading a song. Each row has **M** for mute, **S** for solo and a volume slider. Solo several parts to hear them together. Mute wins over solo. **Reset** restores all tracks to 100%. Changing the mix during playback restarts the current bar or loop. The mix stays local to this tab.

- **Download MIDI** includes the audible tracks, with levels applied to note velocities. For example, solo Bass to export just bass and the tempo and chord information.
- **Download WAV** renders the current stereo ROCK-1 mix. Choosing GM changes playback only.
- **Download stems ZIP** renders one aligned 44.1 kHz, 16-bit stereo WAV per selected part with notes. A recorded JAM replaces the corresponding automatic part. The files are rendered separately through the effects, so their sum can differ from the stereo mix. Leave the dialog open while rendering.

![Bass soloed for listening and export. Reset brings back the full band.](img/rock-pc-mixer-rc1.png)

### Build a performance setlist

1. **Connect FM-1** with firmware v0.9.9 or later. Finish any pending name sync, stop playback and save your JAM first.
2. Open **Setlist** at the top of the library. Choose up to 16 entries. You can repeat songs and mix factory pieces with personal arrangements. Use the arrows to swap neighbors. Empty positions are skipped.
3. **Live navigation** routes PRESETS and long OCT presses through the setlist. Choose **SETLIST** as the DJ source for automatic playback in order. SMART (default) varies sounds within each genre. Choose ORIGINAL to keep the arrangement sounds or SHUFFLE to use the full bank. Use a matching firmware and editor for all three choices. Check **Wait** on a destination to cue it silently after a transition.
4. **Send setlist to FM-1** downloads a backup, checks the current library, writes just the setlist settings and verifies them. No restart is required. If the library has changed, reconnect to refresh it. Closing without sending discards the staged changes.
5. When working from a backup containing global settings, **Download backup** creates a separate copy with the new list. Keep your original backup. The installer overwrites entire records present in the backup. A My Songs bank can replace nine slots.

<img src="img/rock-pc-setlist-rc1.png" width="390" alt="SETLIST and SMART selected. Whiskey Mile waits for PLAY in slot 2.">

## Play a song in the web emulator

Choose **Open in Emulator** on a library song or draft. Allow the new tab. The arrangement goes into a free My Songs slot. If audio is blocked, switch on the emulator. Press **Play** when the title appears. The editable arrangement travels without a recorded JAM.

To bring a performance back, stop and **Save** in the emulator, then choose **Edit in Song Manager**. A new tab opens the saved arrangement with its library and linked JAM for local editing and export. Unsaved edits stay in the emulator. This does not connect to or write to a physical FM-1.

![Day Trip in the emulator with Edit in Song Manager below the keyboard](img/rock-pc-emu-rc1.png)

A shared FM-1 can contain unrelated settings and CLASSIC records. For the two recognized formats, Song Manager shows a warning and uses defaults for those records while retaining the originals in its backup. The emulator asks before skipping them. Keep the original file, as a backup exported from the emulator contains only supported records.

Extract the Offline Studio ZIP and keep the two apps in the sibling `manager/` and `emu/` directories. For separate downloads or a blocked pop-up, use the file workflow below.

Both tools also accept v0.9.8 song files. In Song Manager, choose **Save song ↓** to download an editable `.rock1song`. In the emulator, click **Switch on**, wait for HOME and choose **Open song**. The emulator loads a new copy into the first empty My Songs slot. Press **Play**. Importing another revision uses another slot.

For an external keyboard, click **Connect MIDI**, allow access and select the input. Press **Jam**. K1 chooses the instrument and K4 selects Free, Scale or Chord (Keys and Bass only). Use **Rec** to record, **Play / Stop** to stop and **Save** to keep the take. Use **Release notes** if a key sticks.

**Save backup** downloads a `.p1bak` with the saved arrangements, JAM takes and settings. Use **Open backup** in Song Manager to export the performance as MIDI. **Restore backup** replaces the emulator library after confirmation. Browser storage is local to the page and browser profile. Keep a backup before moving the HTML file, clearing browser data or changing computers.

![An emulator backup opened in Song Manager. M01 contains eight JAM notes and is ready for MIDI or WAV export.](img/rock-pc-roundtrip.png)

## Start here

| What you want to do | Where to start |
| --- | --- |
| Write a song | **+ New Song** → choose **Genre** and **Style** first |
| Revise a song you sent to the FM-1 | **Connect FM-1 → My Songs → select M01–M18 → Edit Song** |
| Rearrange a factory or saved genre piece | Select it in the library → **Edit Song** → **Save As · New M slot** |
| Resume a draft on your PC | **Open song** → choose a `.rock1song` file |
| Explore a device backup offline | **Open backup** → choose a `.p1bak` file |
| Listen, print or export without editing | Select a song → **Load Song** → **Play MIDI**, **Download MIDI**, **Download WAV** or **Print / PDF** |

**Which version am I using?** Check the version in the footer. Use v1.0.4 or later for JAM2 recordings. It also opens older JAM1 backups. Version 1.0.2 adds **Land on** inside **Guitar Practice**. The earlier v1.0.1 ZIP does not include it. Save any draft before refreshing an old browser tab. Download links are listed at the end of this guide.

**Before connecting**, stop the band, save any pending JAM, leave the JAM screen with HOME and close the FM-1 song menu. Turn off manual USB host mode if you enabled it. Use a USB data cable and close other tools using the MIDI ports. Choose **Connect FM-1** and allow MIDI SysEx. Select **Save backup** to keep a copy of the device library.

## Arrange a song

**Song order** controls when a section plays. **Chord progression** controls what it plays. For example, you can move just the second Verse. Verse chords start out shared. Each occurrence can have its own chords and key. The length still applies to all Verses.

### Try a second Verse and a longer Solo

**1. Set up the band.** Choose **+ New Song → PSYROCK → Painted Sky**. Name the song *Midnight Run* and set **Tempo** to 120 BPM. Leave the key at E and the mode at Dorian.

**2. Repeat the Verse.** Select step **02 · Verse** in **Song order** and press **Duplicate**. The new Verse starts at bar 13. Under **Length**, choose **Auto · match slots**. Four two-bar slots make an eight-bar Verse. The full song now has 13 steps and 88 bars, about 2:56 in 4/4.

![Midnight Run with the second Verse selected at bar 13. All three Verses share the eight-bar loop.](img/rock-pc-studio.png)

**3. Extend the Solo.** Select **Solo** at step 09 and choose **Length → 32 bars**. Select bar 1 and choose degree IV. The Solo changes to **Custom**. Its 16-bar pattern plays twice. The full song now lasts 104 bars, about 3:28.

![The 32-bar Solo uses a 16-bar pattern. Restore Auto returns its chords to the generated progression.](img/rock-pc-section.png)

**4. Rehearse one occurrence.** Click **Load Song**. Select step **03** in the order and press **Loop Verse** to hear the second Verse from bar 13. Using the Verse tab instead selects the first Verse. Click the loop button again to stop.

**5. Save the arrangement.** Choose **Save song** to keep the order, chords, lengths and band settings. Use **Download MIDI** to take the entire performance into your DAW.

![After loading, Reload Song, Loop Verse and the full-song export buttons are available.](img/rock-pc-exports.png)

### Play the Pedalboard demo

This 29-bar example uses **+ New Song → SHOEGAZ → Pedalboard** in E Lydian at 120 BPM. It is a custom arrangement. If you already have **Pedalboard.rock1song**, use **Open song** to load it. Otherwise follow these steps.

1. In **Song order**, use **Remove**, **Earlier** and **Later** to build the eight steps below. Remove both Pre-choruses, Bridge and one Chorus. Keep two Verses and two Choruses. Put Solo between the Verses and both Choruses after Fill.
2. Set **Length** to four bars for Intro, Verse, Solo, Chorus and Outro. Leave Fill at one bar. Each length applies to every occurrence of that section.
3. On Verse 1, set slots 1 and 2 to I and II, two bars each. Leave slots 3–8 at their defaults. With Length fixed at four bars, only the first two slots play. Leave the other section patterns on Auto.
4. Give Verse 2 its own chords and raise Chorus 2 by two semitones as described below. Click **Load Song**, then click bar 13 or 22 to check the changes.

| Starts at bar | Step | Length | What to listen for |
| --- | --- | --- | --- |
| 1 | Intro | 4 | E · E · F# · F# |
| 5 | Verse 1 | 4 | E · E · F# · F# |
| 9 | Solo | 4 | E · E · F# · F#. Follow the blue dots on the FM-1. |
| 13 | Verse 2 | 4 | B · F# · E · E |
| 17 | Fill | 1 | B leads into the chorus. |
| 18 | Chorus 1 | 4 | B · B · E · E |
| 22 | Chorus 2 | 4 | Db · Db · Gb · Gb |
| 26 | Outro | 4 | F# · F# · B · E. The key returns to E Lydian. |

![Pedalboard on HOME](img/rock-pedal-home.png) ![Solo guide in E Lydian](img/rock-pedal-solo.png) ![Second Chorus in Gb Lydian](img/rock-pedal-chorus.png)

### Give Verse 2 its own chords

1. In **Song order**, select **Verse 2**. The Verse tab below the order selects the first occurrence.
2. Click **Make unique**. Edit the chord slots and their durations. After loading the song, click **Loop Verse** to rehearse that occurrence. Select Verse 1 to check the original progression.
3. **Use shared chords** reconnects this step to the shared progression and keeps its key shift. **Undo** recovers the local edits.

For *Pedalboard*, use degrees **V, II, I, I** with one bar per slot. Set slots 5–8 to **Hold / empty**. The step reads **Unique**. The first Verse keeps its shared chords.

![Step 04 at bar 13 with an independent progression and 10 of 46 bytes used](img/rock-pc-unique.png)

**Length** remains shared. **Auto · match slots** follows the shared Verse. A shorter local loop repeats and a longer loop is cut at the section boundary. A unique progression uses 2 bytes plus 1 per pattern cell, or 10 bytes for a Verse. The 46-byte meter covers unique chords only. When full, the editor rejects the change and keeps your previous arrangement.

### Lift the last Chorus

Select the last **Chorus** in **Song order**. Set **Step key** to **+2 st** for a whole tone up, or **+1 st** for a semitone. The chord names change immediately. You can leave chords shared. A local shift can range from −6 to +6 semitones on any of the 24 steps. Each shift starts from the song key. Set the Outro to the same shift to keep the lift through the ending, or leave it on **Original** to return to the song key.

![Step 07 at bar 22 with shared Chorus chords shifted up two semitones](img/rock-pc-lift.png)

**Load Song** renders the changes into the backing, MIDI and chord sheet. The live guitar guide follows the key during playback. Use FULL or REPEAT on the FM-1 to hear the order. Recorded JAM notes keep their original timing and do not follow local key changes. Check them before updating an existing song. Use this manager and the matching firmware to reopen songs with variations.

### Change the order

| Control | What it changes |
| --- | --- |
| Drag a step, **Earlier** or **Later** | Moves one occurrence. The start bars update automatically. |
| Section menu → **+ Insert after** | Adds the chosen section after the highlighted step. Inserting an Off section enables every occurrence of that section. |
| **Duplicate** | Places the same section immediately after the selected step. Shared steps stay linked. A unique step gets an independent copy, including its key shift. |
| **Remove** | Removes only that occurrence. The section remains available in the editor. |
| **Length → Off** | Skips all occurrences of that section and keeps their places in the order. |
| **Restore default order** | Clears unique chords and step keys. Keeps shared chords, lengths and sounds. |
| **Undo / Redo** | Steps through edits, including order and length changes. |

You can use up to **24 steps**, including Off steps. Keep at least one enabled step. A section marked **Outside full song** can still be edited. To hear it in the song, insert it if absent or enable its length if Off.

A song can start on a Chorus, repeat a section consecutively, or finish on a Solo. An Outro in the middle plays its ending pattern and continues to the next step. The last enabled step determines where a full pass ends.

## Create a song

1. Press **+ New Song**. A selected library piece supplies the starting factory style. Give the song a name of up to 12 printable ASCII characters. Choose **Genre** and **Style** first. Changing Genre or Style resets the band, chords, section lengths, order and step variations. **Undo** restores the previous draft.
2. Set the key, mode and tempo (70–190 BPM). Changing key transposes the progression. Switching to a pentatonic mode maps degrees VI and VII back to I and II.
3. Select one of eight Verse slots. Pick a degree, chord type and duration of 1, 2, 4 or 8 bars. **Chord** plays a quick pitch reference. **Copy →** duplicates a slot into the next position. **Move** swaps neighbors. Hold sustains the previous chord between occupied slots. Trailing empty slots do not add bars. A dashed border marks a partially played slot or one outside the Verse. **Fit to Verse** shortens slot durations to fit all programmed chords within the current Verse. It keeps the section length unchanged. Use **Undo** to restore the previous timing.
4. By default each Verse lasts eight bars, or twelve in BLUES. Short progressions repeat. Longer progressions stop at the section boundary. Choose Intro, Pre-chorus, Chorus, Solo, Bridge, Fill or Outro to edit the other sections. Each cell covers one bar. Choose **Hold** to continue the preceding chord.
5. Expand **Band settings** to change the kit, swing, ghost notes, humanization, bass sound and line, keyboard sound and comping, levels, motion and singer. **Make Another Take** changes the Seed while keeping your harmony and instruments. Undo returns to the previous take. A new composition locks the four track seeds for recall. **Make Another Take** also replaces and locks all four seeds when editing a device song. It leaves the recorded JAM untouched.
6. Click **Load Song** once. Further edits stop playback and automatically rebuild the chart and MIDI after a brief pause. **Reload Song** runs the preview again on demand. **Cancel** stops the current render. Select a section and click its loop button, such as **Loop Chorus**, to repeat the selected occurrence with ROCK-1 sounds. Click it again to stop. **Play MIDI** plays the full song. MIDI, text and print exports always cover the full arrangement.
7. Use **Save song** to keep an editable `.rock1song` on your PC. **Open song** loads it later. The file includes the versioned settings and a reference record for compatibility checks. It excludes JAM notes and device backups. Keep the editable file even after sending a copy to the device.

### Automatic and custom sections

A new song uses the Verse loop or Walk. The other sections start in **Auto**. The first edit captures its current progression. A dot marks the edited section. Changing the Verse still updates automatic sections. **Restore Auto** removes just the selected override. Undo and Redo include section changes.

### Set the length of a section

Select a tab and use **Length**. The total includes every repeated section and estimates one pass at the current tempo and meter, excluding count-in. A change to Chorus length applies to every Chorus, including unique steps.

| Section | Length in bars |
| --- | --- |
| Intro | Off, 2, 4, 8, 16 |
| Verse | Auto, 4, 8, 12, 16, 24, 32 |
| Pre-chorus | Off, 2, 4, 8 |
| Chorus | 4, 8, 12, 16 |
| Solo | Off, 4, 8, 12, 16, 24, 32 |
| Bridge | Off, 4, 8, 12, 16 |
| Fill | Off, 1, 2 |
| Outro | 2, 3, 4, 8 |

- **Default** is available for every section and uses the original style. BLUES uses twelve bars for Verse, Chorus and Solo. Choose a numeric length to include Pre-chorus or Bridge in a blues song.
- **Auto** on Verse follows the programmed duration through the last occupied slot. Five two-bar chords give ten bars per Verse. Walk uses the default until a progression is enabled.
- **Off** skips that section in a full performance. Its chart remains available for manual cues. Select a length to bring it back.
- Long sections repeat the displayed pattern. A longer Outro holds the opening chord until its last two bars. Shortening a section hides the unused bars. **Restore Auto** resets the chord pattern independently of length.
- JAM notes keep their original times. Changes to earlier sections may shift the backing under them. Use **Save As** to preserve a recorded arrangement. In 4/4 a JAM can cover up to 341 complete bars or 2,200 notes, whichever comes first.

Older songs without a custom order keep the default sequence. Existing section edits and lengths still apply. Use the latest manager to reopen custom arrangements.

### Send a new copy to FM-1

Choose **Save song** first to keep an editable draft. **Send to FM-1** and **Save As · New M slot** both require an empty M slot. **Update Mxx** can replace the connected original even if all 18 slots are full. A backup file alone cannot authorize a write.

Stop playback and recording, save any pending JAM, and exit the FM-1 song menu. Choose **Connect FM-1**, allow SysEx and select an empty M01–M18 slot. **Send to FM-1** starts a backup download before it writes the new arrangement. Allow downloads and keep the cable connected. The manager reads the bank and names back before confirming success. On the stopped FM-1, release the keys and hold **SAVE** for 0.6 seconds. Select **My Songs**, tap **SAVE** and choose the M number shown on the PC. Press **PLAY** once to load the copy and again to hear it. No restart is needed.

If USB is interrupted, reconnect and check My Songs before retrying. The song and its title use separate writes. If only the title failed, use **Sync FM-1** to retry it. To replace an existing song, open its device slot as described below.

### Edit a song from the FM-1

Use a matching Song Manager and firmware with editing support. Stop playback, save any pending JAM and close the song menu. Connect the FM-1, choose **My Songs**, select a song and click **Edit Song**. The original style stays fixed. Change the chords, tempo, singer or band settings and audition the arrangement.

- **Update Mxx** replaces the selected device slot after confirmation. The JAM stays linked. Transposing the entire song shifts JAM playback. A local **Step key** change leaves the recorded notes alone. Moving or resizing sections does not move the JAM with them. Check the fit before replacing the song.
- **Save As · New M slot** copies the arrangement to an empty slot. The recording stays with the original. Use it for factory pieces, saved genre pieces and backup arrangements. A reopened draft may show **Send to FM-1** instead. Either action creates a copy.
- **Save song** keeps an editable .rock1song file on your computer. It contains the arrangement only. To update an original slot later, reopen that slot from the connected FM-1.

After an update, look for **Mxx saved and verified**. Reload the M slot from **My Songs** on the FM-1 before listening. No restart is needed.

### If a transfer control is unavailable

| What you see | What to do |
|---|---|
| Edit Song asks about pending names | Sync staged titles to the connected FM-1. For an offline backup, save the edited backup and reopen it. |
| Send or Save As is disabled | Finish any render, check the firmware message, sync pending names and select an empty slot. |
| Update Mxx is missing | Reconnect, choose the original M slot under My Songs and click Edit Song. Opening a draft or backup does not reconnect it to the original. |
| Update Mxx is disabled | Make a change to the name or arrangement and wait for processing to finish. |
| The library changed while editing | Save the draft on your PC, reconnect and reopen the current device song before editing again. |
| The song was saved but the title failed | Keep the device connected and retry the name with Sync FM-1. |

### Which action should I use?

| Goal | Action | Result |
| --- | --- | --- |
| Continue composing later | Save song → Open song | One editable .rock1song on your PC |
| Hear a different performance | Make Another Take | A new seed with the same chords and sounds. Undo returns to the previous take. |
| Play a new song on hardware | Send to FM-1 | A new M slot with its own singer and locked seeds |
| Replace a connected song | Edit Song → Update Mxx | Keeps the JAM linked to the original slot |
| Keep the original and edit a copy | Edit Song → Save As · New M slot | A separate arrangement without the original JAM |
| Change an existing title | Rename → Apply → Sync FM-1 | Titles only |
| Keep a copy of the device library | Save backup | A .p1bak file with the stored arrangements, titles and JAM data |
| Keep the ROCK-1 sound | Load Song → Download WAV | A stereo mix of the band and linked JAM |
| Edit the performance in a DAW | Load Song → Download MIDI | One multitrack .mid file |

In **Band settings**, choose a bass line independently of the instrument sound. Adjust swing and ghost notes for the drums, Comp for the keyboard and Singer for VOX. Section looping uses the ROCK-1 sound engine even if GM was selected. The loop does not shorten exports. See [how the vocal line is generated](VOX.md#how-vox-builds-a-melody).

## Choose a source

- **Connect FM-1** loads the connected device's saved arrangements, titles, favorites, setlist, personal copies and JAM performances. Save pending edits, close other MIDI tools and allow MIDI with SysEx. Use one connected FM-1 running ROCK-1 v0.9.7 or later. Writing an arrangement from the PC requires v0.9.8 or later.
- **Open backup** loads a local ROCK-1 `.p1bak` file. You can work without USB. A backup only contains the data the installer captured.
- **SAVED M01** on the FM-1 means the song is in **My Songs → M01**. On the FM-1, Save As between M slots also copies a linked JAM and needs space for that recording. PC Save As copies only the arrangement.
- The web app opens in **All songs**. **Connect FM-1** switches to **Saved on FM-1** after a successful read. **Open backup** switches to **Saved in backup**. Both show saved arrangements, personal copies and pieces with JAM takes. Disconnecting returns to **All songs** with a local copy of your data. Save a backup before closing to keep unsynced edits. The original v1.0.1 ZIP uses **Saved** for both sources and opens there by default. When the library is empty, click **Browse all songs**. Choose **All songs** to browse all 220 genre pieces and any personal copies. Filter by genre, Saved, My Songs, JAM takes, Favorites or Setlist. A blue **♪ 70** badge means the JAM take contains 70 recorded notes. Search checks both the original and edited title.

![Saved on FM-1 with six arrangements and the 80-bar Cactus Fuzz chart. A blue note marks each recorded part.](img/rock-pc-manager.png)

## Rename a song

1. Select the song. An M number refers to a personal copy. Renaming the copy leaves the genre piece alone.
2. Click **Rename**, enter up to 12 printable ASCII characters and click **Apply**. **Use original** clears the custom title when you apply it.
3. Click **Save edited backup** to keep a local copy. Downloading a backup keeps your edits on disk. It does not sync titles or clear the pending changes in this tab. Keep the original backup too.
4. To sync, start from **Connect FM-1** on v0.9.7 or later, make the edits and click **Sync FM-1**. The manager compares device data with its initial read. If the saved library changed, it stops before writing. Save your local edits as a backup and read the device again.
5. Keep USB connected. The manager sends only the title bank and reads it back. Look for **NAME UPDATED** on the FM-1 and **✓ Synced** on the PC. You can rename another song immediately. Click **Disconnect** before using another MIDI tool.

![The new title Desert Drive is staged on the PC. Sync FM-1 is available.](img/rock-pc-rename.png)

![After the title is verified, the PC shows Synced and the device stays connected.](img/rock-pc-sync.png)

These examples use an FM-1 backup and a simulated USB connection. The example rename leaves the physical library unchanged.

The band can keep playing on hardware that supports seamless flash writes. If the FM-1 is busy, close the device rename editor, stop recording or playback, then click **Sync FM-1** again. Your staged titles stay on the PC. A full backup restore through the installer still requires a restart. [Review the recovery steps](MANUAL.md#1-installation-and-recovery) before restoring. A backup can replace a whole song bank. Keep both the original file and the pre-restore copy.

If you opened a backup from disk, **Sync FM-1** is unavailable. To change titles on a device, connect it and edit the titles in the live library.

## Export one performance

Select a song and click **Load Song**. The offline engine runs one FULL arrangement through the last enabled step without a count-in. It uses a repeatable seed. The chart and MIDI refer to the same pass. A live RAND performance can differ. The FM-1 saves the arrangement and JAM notes, not a recording of every generated event.

| Button | Result |
|---|---|
| Play MIDI / Pause / Resume / Stop | Listen on your PC before downloading. Choose **ROCK-1** (default) or **GM** beside Play MIDI. Switching engines restarts playback from the beginning. |
| Download WAV | A stereo 44.1 kHz, 16-bit PCM mix of the full arrangement, including a linked JAM and one second of decay. Uses ROCK-1 sounds even when GM is selected. Click the progress button to cancel. |
| Download MIDI | Standard MIDI file, type 1, 96 ticks per quarter. Includes tempo, meter, section markers, chord text and separate tracks for the band and any recorded JAM parts. |
| Print / PDF | Use the browser print dialog to print or save a PDF. Choose A4 and disable headers and footers. |
| Chord sheet | UTF-8 text chart with section names and numbered bars. An @ number marks a change within the bar. |

**ROCK-1** runs the firmware sound engine on your PC with the song's instrument settings. **GM** plays the exported MIDI file through the bundled WebAudio TinySynth synthesizer. Both work offline and include recorded JAM parts. The selector affects playback only. Your DAW may use different sounds.

**Printing and DAW import.** Choose A4 and check the first page for the title, scale and fret numbers. The printed guide keeps the opening key and the selected pattern even during a key change. Printing from a later bar returns you to that passage afterward. For MIDI import, enable the file tempo and meter in your DAW. Chords are text events and sections are markers. Generated keyboard notes shorter than three ticks can be extended to 12 ticks, stopping at the next attack or the end. Drum notes end at the next strike of the same key if it comes within ten ticks. JAM keeps its recorded start and duration.

In Cakewalk Sonar, open the MIDI as a project and choose **Views → Markers** to see sections and chord text. Place all WAV stems at bar 1, beat 1. Keep leading silence, including the vocal entrance after the Intro. Mute the MIDI instruments when auditioning the WAV tracks. Export all files from the same loaded take. A new My Songs copy can generate different parts from the factory piece.

Recorded voices replace the corresponding automatic parts, including rests. JAM pitches follow the song key and instrument register. A linked take supplies the meter. If a recorded part seems silent, check where the first played note falls. Silence before that note is part of the take. Other songs use 4/4 because the live meter control is temporary. If a recording extends beyond the last enabled step, its remaining notes stay in the MIDI. Synth timbre, effects, bends and live knob movements are not encoded. Your DAW or General MIDI player supplies the sounds.

Click any bar to start from its first beat, even while paused. You can also focus a bar with Tab and press Enter or Space. **Pause** holds your exact position. **Resume** continues from there. **Stop** resets the preview. The first jump to a later bar can take a few seconds with ROCK-1. Downloads use the full song length and the selected mix.

The current bar turns yellow. The line below it shows progress through the bar. When a bar contains several chords, the active one is underlined. The controls show the section, bar number and chord. Clear **Follow chart** to scroll freely while the highlight keeps moving. Turn it back on to return to the current bar. Playback indicators stay off the printed chart.

![Playback paused on Am at bar 45 of Wrong Exit](img/rock-pc-solo.png)

## Play a guitar solo

The Solo Guide stays below the playback controls as the chord chart scrolls. Its heading and first line give the song's mode and notes. **Base** identifies the pentatonic fingering. **Extra notes** lists the small dots that extend it. For example, Dirty Wah in Eb Dorian adds F and C to Eb minor pentatonic. Its chart uses DbM7 throughout, including the printed chart, text export and MIDI chord labels.

The guide starts on **Pattern A**. Choose **Pattern A–E** beside Solo Guide to explore the five connected pentatonic positions. Each diagram spans five frets. The upper note on each string becomes the lower note of the next position. Shapes above fret 17 move down an octave. Switching positions keeps playback running. **Print / PDF** uses your current selection. The FM-1 has its own A–E setting under GUITAR. The printed diagram follows the chart selection. Guitar Practice has its own selector.

In A Dorian, Pattern A spans frets 4–8. The main pentatonic shape stays on frets 5–8. Fret 4 adds B on the G string and F# on the D string. Smaller dots can also show notes from the adjacent position.

The diagram uses standard tuning, with high E at the top. Follow the two large dots on each string. In Pattern A on low E, the minor root sits under your index finger and the major root under your little finger. Smaller dots add notes from the piece. Blues uses minor pentatonic with the flat fifth in purple. During playback, teal highlights chord tones within the guide. The gold ring marks the key center. The fingering stays fixed through chord changes in the same key. A Step key change moves the guide to the new key.

**Print / PDF** always prints the stable scale diagram with filled roots and a list of target notes for each Solo chord. A **×** marks a scale note one semitone above the current chord's root, major third or perfect fifth, unless it belongs to the chord. Try it as a passing tone. For example, A can rub against G# over E major, then become a target over D major.

![Pattern C for the same Am chord](img/rock-pc-pattern-c.png)

For a paper copy like the example below, return to Pattern A before printing. The printed guide stays readable without the playback colors.

![Top of the printed Wrong Exit chart with Pattern A and Solo chord targets](img/rock-pc-print.png)

## Downloads

[Open PC Song Manager](https://youlsaion.github.io/ROCK-1/manager/) in desktop Chrome or Edge. For offline use, [download the latest stable PC Song Manager ZIP from Releases](https://github.com/youlsaion/ROCK-1/releases), extract it and open **ROCK-1-Song-Manager.html**. Both versions run the ROCK-1 engine locally. You choose when to download files or sync titles to the FM-1.



## Build and check

Run `python tools/song_manager.py` with clang and wasm-ld available, or use `python tools/song_manager.py --zig PATH_TO_ZIG`. The standalone file appears in `build/manager/`. Use `--pack-only` after changes limited to the web interface. Run `node tests/song_manager_test.cjs` to check the engine, MIDI output and simulated USB name sync. Run `node tests/create_song_test.cjs` for template packing, file validation, seed changes and simulated single-song transfers.
