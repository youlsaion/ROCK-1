# JAM Recorder

**v0.9.7** · Tested on a physical M-VAVE FM-1.

## Record, save and listen

1. Choose a genre piece or load a personal copy. Press **ARP** and select VOX, KEYS or BASS with **K1**.
2. Tap **REC**. From a stop, wait for the configured count-in. If the band is already playing, the take starts at the current song position.
3. Play the built-in keys. Hold **SEL** for accents. Switch instruments with K1 to record several parts in one pass.
4. Tap **REC** to finish the take while the band continues, or **PLAY** to stop both. Release the keys. Leaving Jam also ends recording.
5. Tap **SAVE** on any performance page to keep the arrangement and the take together. Saving during recording finishes the take. Wait for **SONG + JAM SAVED** or the blue note on HOME before changing songs or powering off.
6. Start the song again with **PLAY**. The band leaves the recorded instruments to you, including the silence before your first note. In Jam, **SEL + REC** mutes or restores the recorded part.

![Recording the 28th note, an unsaved performance on HOME and the same song after SAVE](img/rock-jam-recorder.png)

| Indicator | Meaning |
|---|---|
| ARM / REC | Waiting for the downbeat / recording |
| NEW / red note | A take is in memory. Save it before leaving the song. |
| JAM / blue note | The song has a stored performance. |
| Gray note | Take playback is muted. |
| EDITED / SAVED | Arrangement status. Check the note icon for the recording. |

## When both recordings are in use

All genre pieces and personal copies share two recording spaces. A new recording on a song that already has one replaces that song’s take when you save. To keep both versions, choose **Save As** before recording again.

![A pending take and the two steps for replacing an existing recording](img/rock-jam-full.png)

If **JAM MEMORY FULL** appears, check the song title, genre and piece number or M number, plus the note count. Turn **SELECT** to choose which recording to remove. Press **SAVE** once to check the prompt and again to confirm. The displaced song keeps its arrangement. **HOME** cancels. The pending take still needs saving.

## Manage a performance

Stop, release the keys and hold **SAVE** for 0.6 seconds. Turn **SELECT** to choose an action and tap **SAVE** to open it.

![Song Manager, copying to M01 and the recorded part in My Songs](img/rock-songs.png)

| Goal | Action |
|---|---|
| Save another version | Save As → choose an empty M slot → SAVE. The copy includes the linked JAM and becomes active. |
| Revisit a copy | My Songs → choose the M slot → PLAY. Press PLAY again to start. |
| Keep the old recording | Choose Discard new JAM to abandon a pending performance. |
| Remove a saved recording | Select Delete JAM and confirm. The backing arrangement stays. |
| Undo all pending edits | Reload discards unsaved arrangement changes and the pending JAM. |
| Reset a genre arrangement | Restore Original keeps the recording linked. |

## Timing, capacity and export

The recorder captures instrument, pitch, duration and accent at 96 ticks per quarter note. Chord tones count individually. Each take holds up to 1,400 notes or about 170 bars in 4/4, whichever comes first. A single note can last up to 16,383 ticks. Recording ends when playback loops. Use the internal clock to record. Playback follows tempo and key changes. Keep the original meter.

The recording excludes audio, knob movements, external MIDI input and generated accompaniment. For a complete MIDI arrangement, open [PC Song Manager](PC-SONG-MANAGER.md), connect the device, choose a title and click **Load Song → Download MIDI**. The same file contains the band and your JAM on separate tracks.
