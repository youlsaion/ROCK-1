# JAM Recorder

<!-- footer: ROCK-1 v1.0.5 · I-ON SIDE-B · youlsa@i-on.net -->

**v1.0.5** · Each slot holds 2,200 notes, the same capacity as v1.0.4. Back up both takes before upgrading. Keep that backup if you might return to v1.0.3.

The recorder saves the notes you play on VOX, KEYS and BASS. It can keep **two performances of up to 2,200 notes each** across the entire library. The 18 My Songs slots hold arrangements.

## Record, save and listen

1. Choose a genre piece or load a personal copy. Use the internal clock. If you marked an A–B loop, clear it on HOME with **SEL + black key 3**.
2. Press **ARP**. Choose VOX, KEYS or BASS with **K1**. Use **K2** for the panel layout or **K4** for an external keyboard. For [Bluetooth](MANUAL.md#wireless-jam) or [USB](MANUAL.md#wired-usb-keyboard), wait for **BT ON** or **USB ON**.
3. Release the keys and tap **REC**. From a stop, **ARM** changes to **REC** on the first downbeat. With the default 4/4 count, come in after the open hi-hat. If the band is playing, recording starts immediately at the current song position.
4. Play your part. Hold **SEL** for accents on the FM-1 or play at velocity 110 or higher on an external keyboard. Release the keys and sustain pedal before switching instruments with K1. You can play several instruments in one pass.
5. Release the keys and pedal. Press **PLAY** to stop both the take and the band. To let the band continue, tap **REC** instead. Leaving JAM also ends recording. Look for **NEW** or a red note on HOME.
6. Tap **SAVE** on a performance page. Wait for **SAVED** and the M number. Check that the note on HOME turns blue. If you see **RETRY JAM SAVE**, the arrangement was saved but the take still needs saving. Stay on the song and tap **SAVE** again.
7. From a stop, press **PLAY** on HOME. The recorded parts replace their automatic counterparts, including rests before your first note. In JAM, **SEL + REC** mutes or restores the take. Return to HOME to release manual control of the selected instrument.

![Recording 12 notes, an unsaved performance on HOME and the same song after SAVE](img/rock-jam-recorder.png)

| Indicator | Meaning |
|---|---|
| ARM / REC | Waiting for the downbeat / recording |
| NEW / red note | A take is in memory. Save it before leaving the song. |
| JAM / blue note | The song has a stored performance. |
| Gray note | Take playback is muted. |
| EDITED / SAVED | Arrangement status. Check the note icon for the recording. |

## Find a saved performance

Tap **SAVE** on a genre piece to keep your version in the first free **My Songs** slot. **SAVED M01** means M01 is now active. Tap **SAVE** again to update M01. With Set list off, PRESETS browses the original genre pieces.

![SAVED M01 for Painted Sky, My Songs in Song Manager, and the saved take in M01](img/rock-save.png)

Stop playback, release the keys and hold **SAVE** for 0.6 seconds. Turn **SELECT** to **My Songs**, tap **SAVE** and select the M number shown when you saved. Press **PLAY** once to load it and again to listen.

**MY SONGS FULL** means all 18 slots are occupied. A tap leaves them intact. Stop, hold **SAVE** and open **Save As**. Choose a destination, check its title and press **SAVE** twice to replace it. This also replaces any JAM linked to the destination.

## Before recording again

Recording a second pass starts a fresh take. To add a different instrument in the same take, switch K1 while recording.

- **REPLACE TAKE?** A take is still unsaved. Tap REC again within 1.8 seconds to discard it and start over. To keep it, let the prompt expire and save first.
- The note counter and bar turn yellow at 1,120 notes (80%) and red at 1,330 (95%).
- **JAM FULL** appears at 2,200 notes. Release the keys to finish recording. You can keep playing over the band. Further notes stay out of the take. Tap **SAVE** before changing songs.
- **SAVE JAM ON** names the song that owns a pending take. Return to that song before saving.
- **JAM MEMORY FULL** means both recording slots are occupied. Check the replacement choices below.

---

## When both recordings are in use

Saving a new take on an M slot with a linked JAM replaces its previous recording. To keep both, first check that one recording slot and one M slot are free. Before recording again, use **Save As** on the FM-1 to copy the original to the empty M slot. The copy becomes active and uses the second recording slot. Record and save on that copy.

If earlier firmware saved a JAM against a genre piece, saving that piece to an empty M slot moves the link to the new slot. The notes stay in the same recording space.

![A pending take and the two steps for replacing an existing recording](img/rock-jam-full.png)

If **JAM MEMORY FULL** appears, check the song title, genre and piece number or M number, plus the note count. Turn **SELECT** to choose which recording to remove. Press **SAVE** once to check the prompt and again to confirm. Removing a JAM frees only its recording slot. Overwriting an occupied M slot with Save As also replaces its arrangement. **HOME** cancels. The pending take still needs saving.

## Manage a performance

Stop, release the keys and hold **SAVE** for 0.6 seconds. Turn **SELECT** to choose an action and tap **SAVE** to open it.

![Song Manager, copying M01 to M02 and the recorded part in My Songs](img/rock-songs.png)

| Goal | Action |
|---|---|
| Save another version | Save As → choose an empty M slot → SAVE. The copy includes the linked JAM and becomes active. |
| Revisit a copy | My Songs → choose the M slot → PLAY. Press PLAY again to start. |
| Keep the old recording | Choose Discard new JAM to abandon a pending performance. |
| Remove a saved recording | Select Delete JAM and confirm. The backing arrangement stays. |
| Undo all pending edits | Reload discards unsaved arrangement changes and the pending JAM. |
| Reset a genre arrangement | Restore Original keeps the recording linked. |

## Add a JAM to a song from the PC

In [PC Song Manager](PC-SONG-MANAGER.md), **Send to FM-1** creates an arrangement in an empty My Songs slot. The editable `.rock1song` file contains no JAM notes. Load the new M slot on the FM-1, press **ARP**, choose the instrument with K1 and tap **REC**. Stop with **PLAY**, release the keys and tap **SAVE**. The two JAM recording slots are shared across the entire library.

Leave JAM with **HOME** before connecting the FM-1 to the computer. Reconnect in PC Song Manager to read the saved take. **Update Mxx** keeps its timing, even if you move sections. Whole-song transposition shifts JAM playback. A **Step key** change leaves the recorded notes unchanged. Listen before updating.

**Save As on the PC** creates an arrangement without the JAM. **Save As on the FM-1** copies the linked JAM too. Choose **Save backup** on the PC to preserve both arrangements and recordings.

## Timing, capacity and export

Both slots read the original JAM1 recordings and backups. Loading a take leaves its stored data untouched. Saving a new or modified take uses JAM2. Use the updated Song Manager, emulator and installer to open or restore these backups. Keep your original backup if you plan to return to earlier firmware, which cannot read JAM2.

The recorder captures instrument, pitch, duration and accent at 96 ticks per quarter note. Chord tones count individually. Each take holds up to 2,200 notes or about 341 bars in 4/4, whichever comes first. A single note can last up to 16,383 ticks. Recording ends when playback loops. Use the internal clock to record. Playback follows tempo and key changes. Keep the original meter.

Pitch bend, modulation and knob movements are live only. Sustain extends the recorded note lengths. For separate band and JAM tracks, choose **Load Song → Download MIDI**. To hear the ROCK-1 sounds in a stereo mix, choose **Download WAV**. In **Mixer**, solo JAM to hear the recording or select **Download stems ZIP** for aligned audio tracks. Reset the mixer before exporting the full band. Generated keyboard timing corrections do not alter recorded JAM gates.
