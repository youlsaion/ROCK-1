# ROCK-1 · VOX and seeds

**v1.0.6** · The FM-1 synthesizes a wordless lead locally. It uses no recorded vocals, lyrics or network service.

## Hear the band respond

With automatic keyboard accompaniment, listen for shorter chords under a vocal phrase and a small answer when the singer pauses. In a full song with repeated choruses, the singer can vary the last chorus. **Variation** on VOX shapes the melody. **SEL + K1** on HOME adjusts the feel of the band.

## Hear the singer

1. On HOME, choose **PSYROCK 01 · Painted Sky** and set **K4 SONG** to **FULL**. Press **PLAY** and wait for Verse. The automatic singer rests during Intro, Solo, Outro and live band cues.
2. Press **LFO** to open Vocal. Choose **RAND** with K1, a voice with K2, a comfortable level with K3 and **ON** with K4. The **V** meter on HOME shows the vocal level.
3. Hold **SEL** alone for 0.8 seconds and release at **RELEASE: VOX MUTE**. Repeat to bring the singer back. In the browser, hold and release **N**. Moving another control while holding SEL cancels the shortcut.

![Mute the automatic vocal by holding and releasing SEL during Verse](img/rock-vox-toggle.png)

## Vocal and Seeds

Hold **LFO** on Vocal for Seeds. Hold SEL and turn SELECT one step left to return. From HOME, tap **LFO** for Vocal and tap it again for Bass. Further taps alternate between Vocal and Bass.

![Vocal with MALE in RAND mode and the Seeds page with VOX selected](img/rock-vox.png)

| Page | K1 | K2 | K3 | K4 |
|---|---|---|---|---|
| Vocal | OFF / KEEP / RAND | Voice | Level | ON / MUTE / SOLO |
| Seeds | Track | Variation (0–100) | FREE / LOCK | Seed (0–9999) |

**MUTE** silences the automatic singer and keeps the band playing. **SOLO** isolates VOX, so the Intro can be silent. For guitar practice, leave Vocal K4 on ON and set **HOME K4 → SOLO** to loop the instrumental Solo section. **OFF** disables the automatic singer and the extra variation in the band’s touch. Choose KEEP or RAND before using the mute shortcut.

## How VOX builds a melody

The automatic singer uses a lower register in the Verse and holds notes longer in the Chorus. Swing styles use shorter Verse gates and a later response than a straight sixteenth-note pickup. The Bridge alternates two chord-tone figures. A held pitch can continue through another attack on the same note. At phrase ends the singer leaves space before the next downbeat.

These rules apply to generated notes. Playing VOX in JAM follows your keys. KEEP recalls the seed, so moving between firmware versions can change how a saved idea sounds. Export MIDI to keep the exact notes of a particular PC render.

Listen to the first Verse. The voice often starts a bar with a long note, adds a second note around the middle and brings back the same rhythm a few bars later. The chord underneath may have changed by then.

1. **Build a four-bar idea.** A seeded generator chooses when to sing and how far to move up or down. It favors nearby chord tones. Sometimes the final bar returns to the starting position.
2. **Fit it to the harmony.** The idea stores relative movement. At each note the engine lays out the current chord tones across octaves and finds the corresponding pitch. At the edge of its range the line turns back.
3. **Bring the idea back in the Verse.** An eight-bar phrase can repeat the four-bar idea with a different ending. The engine has two themes and uses an A–A–B–A pattern across groups of phrases. Choruses have a separate four-bar hook. Its rhythm and relative pitches come from the VOX seed and variation. Repeated Choruses reuse the idea over the current chords, even after a key change. With variation enabled, the last repeated Chorus can add a short answer near the end.
4. **Give it a voice.** The synth shapes vowels with resonant filters and adds transitions, breath and vibrato. The automatic singer leaves the Intro, Solo and Outro open.

**Try it.** In PC Song Manager, choose **+ New Song**, click **Load Song → Play MIDI** and listen to Verse. Change **Band settings → Singer**, wait for the chart to refresh and play the same bar again. Click **Make Another Take** to hear a different performance over the same chords. The seed drives the choices locally. No online model, recorded vocal or lyric track is involved.

The motif engine comes from ROCK-1’s PERF-1 lineage. For implementation details see [theme generation and playback](../firmware/src/dsp/amb.c) (`mo_make`, `mo_step`, `cm_step`) and [seed and voice handling](../firmware/src/dsp/takes.h) (`take_step`, `take_filter`).

## Choose a voice

On Vocal, turn **K2**. On either VOX page, hold **SEL** and turn **ALGORITHM**. Set K1 to **KEEP** before comparing voices so the melody stays familiar.

| Voice | What changes |
|---|---|
| AAH / OOH / HUM | Open vowel, rounded vowel or closed-mouth hum. |
| MALE | An octave below FEM, with a slower attack and deeper, slower vibrato. |
| FEM | The original register, brighter harmonics, light breath and faster vibrato. |
| HUSKY | Uneven pulses, breath noise and mild distortion. |
| CHOIR | Two slightly detuned voices join the center voice about 14 and 31 ms later. Try stereo headphones. |

The register change in MALE is part of the sound. The exported MIDI notes stay at their original pitch. Connected notes glide into each other. A gap allows a fresh attack.

## Keep a melody or ask for another

A seed is a number that guides one track’s musical choices. On **Seeds**, select VOX, DRUMS, BASS or KEYS with K1. The other knobs affect only the selected row. The default variations are 75, 25, 30 and 25 respectively.

1. **Try a new melody each pass.** On Vocal, set K1 to RAND. On Seeds, choose VOX, set Variation above zero and K3 to FREE. Compare the number on two consecutive starts of the same piece. A new seed can still produce a similar phrase.
2. **Keep the singer and vary the band.** Set Vocal K1 to KEEP. The VOX seed stays fixed. Free backing tracks can still vary drum attack, bass pick attack and keyboard touch.
3. **Keep one backing part consistent.** On Seeds, select the track and set K3 to LOCK. A zero Variation setting also holds an existing seed. Locking the seed does not freeze Humanize, generated chord changes or live cues.
4. **Request one new idea.** On Vocal, hold SEL and turn K1, even in KEEP or with VOX locked. Look for **ON PLAY** while stopped or **NEXT PHRASE** during playback. **SEL + K3** adjusts vocal variation without changing the level.

**NEXT PLAY** summarizes the vocal setting. A saved song can recall its stored seeds on the first pass even when the display says RANDOM. Later full starts and repeats can refresh free seeds. Changing sections within a pass keeps the current seeds. On Seeds, K4 selects 1–9999. Zero requests a new seed. For a specific repeatable starting point, set a number while stopped and lock the track.

## Save and recall

Tap **SAVE** to store the arrangement and seeds in the first free My Songs slot or update the active M slot. To hear it again, stop, release the keys and hold **SAVE** for 0.6 seconds. Choose **My Songs → SAVE**, select the M number and press **PLAY** to load. Press PLAY again to listen. **Reload** discards pending edits to the current song, including an unsaved JAM.

- **Ordinary pieces** start with MALE or FEM on a fresh FM-1 setup. All seven K2 voices remain available. Your selection carries across pieces, genres and restarts. Stop and leave the controls idle for a few seconds before powering off. RAND changes the melody while keeping your voice selection.
- **Smart DJ** in SMART or SHUFFLE starts with MALE or FEM and alternates by playlist position. ORIGINAL keeps your usual voice or the singer stored in a PC composition.
- **New PC compositions** store their own singer and start with all four seeds locked. Tap SAVE to keep a voice change on the FM-1. For fresh vocal ideas, set Vocal to RAND and the VOX row to FREE with Variation above zero.
- **A recorded VOX performance** replaces the automatic melody, including rests. To compare it with the automatic singer, press **ARP**, tap **SEL + REC** to mute the recording and return to HOME. This mutes the whole JAM, including any recorded Keys or Bass.

## Play a vocal line yourself

Press **LFO** and turn K2 to choose a singer. Press **ARP** and select VOX with K1. Play the keys for a live lead, even during an Intro. Leaving Jam returns control to the automatic singer unless a recorded VOX part is active. Press SEL + REC in Jam to mute or restore a take. In Smart DJ, a new song can change the singer temporarily.

To record your own notes, tap **REC** in JAM, play after the count if starting from a stop, release the keys and pedal, then press **PLAY** to stop. Tap **SAVE** and check the M number and blue note on HOME. The [PC Song Manager](PC-SONG-MANAGER.md) exports a recorded lead on its own JAM VOX track in the full MIDI file.

![VOX, KEYS and BASS in Jam](img/rock-jam.png)

## If VOX is silent

Return to HOME to leave manual control. Wait for Verse. If Freeze is active, tap REC on HOME to release it. Press LFO and check Vocal K1, K3 and K4. If the song has a JAM, check for a recorded VOX part. See the [JAM Recorder guide](JAM-RECORDER.md) for the note colors and recording limits.
