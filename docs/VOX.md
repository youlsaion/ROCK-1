# ROCK-1 v0.9.7 · VOX and seeds

The V meter on HOME shows the new instrumental voice. Start a song and listen for it in Verse. Intro, Solo, Outro and live band cues leave space for the player. The AAH, OOH and HUM settings shape three vocal formants on a single synth voice. Connected notes glide briefly without a fresh attack. Longer vowels acquire a little vibrato, and a gap allows the voice to start again cleanly. There are no recordings, sung words or network calls.

## Navigation

**BASS** and **VOX** have separate, fixed tabs. Press **LFO** to open Vocal. Press **ARP** to play the selected singer by hand. Jam starts on VOX after boot. Turn K1 to switch to KEYS or BASS. The two marks under VOX correspond to Vocal and Seeds.

![Vocal and Seeds](img/rock-vox.png)

## VOX Personality

Turn **K2** on Vocal to change the sound of the current take. **SEL + ALGORITHM** also cycles through the seven choices on the VOX pages. AAH, OOH and HUM keep the original vowel sounds. MALE sounds an octave below FEM with a slower attack and a deeper, slower vibrato. FEM keeps the original register and adds bright upper harmonics, light breath and faster vibrato. HUSKY adds irregular pulses, breath noise and a soft drive. CHOIR layers two slightly detuned voices around the centre voice. They enter about 14 and 31 ms later. Use stereo headphones to hear the spread. The mono USB vocal stem contains the centre mix. All four profiles follow the same take and preserve its note sequence.

The FM-1 remembers the last **K2** voice automatically across pieces, genres, favorites, Set list entries and power cycles. No **SAVE** is needed. Before switching off, stop playback and leave the controls idle for a few seconds so the write can finish. Restoring a single factory piece leaves the global voice unchanged. Mode, level, mix and seeds still belong to the piece.

On the first startup after upgrading from firmware without a global voice setting, the opening piece supplies its saved voice or AAH.

## Quick controls on Vocal

**K1 (MODE)** chooses OFF, KEEP or RAND. **NEXT PLAY** shows whether the vocal seed will change or stay fixed. A seed is the number that drives the variation for one track.

Hold **SEL** and turn **K1** to request a new vocal seed, even when keeping the current one. While stopped, the new take starts on PLAY. Hold **SEL** and turn **K3** to change vocal variation without changing volume. Only **Seeds**, the second VOX page, shows the seed numbers.

## Reload a saved piece

While stopped, hold **SAVE** for 0.6 seconds to open Song Manager. Choose **Reload** with SELECT, press **SAVE** and confirm to discard pending changes, including an unsaved JAM. To load an M slot, open **My Songs** with SAVE, turn **SELECT** and press **PLAY**. The live K2 voice follows you.

## Quick mute

Hold **SEL** alone for 0.8 seconds, then release when the VOX prompt appears. Repeat to turn the voice back on. In the browser, hold and release **N**. Using any key, button or encoder while holding SEL cancels the toggle, even after the prompt appears. This changes Vocal K4 directly, so muting does not start a new take. From SOLO the first hold and release mutes the voice and restores the backing. In OFF select RAND or KEEP first.

## Quick comparison

1. Turn SELECT past Bass line to Vocal. Set K1 to RAND and K4 to ON.
2. Play the same piece twice from the start. Compare the VOX seeds and listen for different phrasing over the same chart.
3. Switch to KEEP to retain the vocal take while the backing touch changes. Use MUTE for guitar practice. SOLO isolates VOX, so the instrumental intro will be quiet.
4. Tap **SAVE** on HOME to store the piece with its settings and four seeds.
5. Restore a saved piece to hear the stored seeds on its first pass. Lock the parts you want to keep across further repeats.

## SELECT pages between Bass line and Drums

| Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| Vocal | OFF / KEEP / RAND | AAH / OOH / HUM / MALE / FEM / HUSKY / CHOIR | Level | ON / MUTE / SOLO |
| Seeds | Track | Variation (0–100) | FREE / LOCK | Seed (0–9999) |

On **Seeds**, use K1 to highlight VOX, Drums, Bass or Keys. The other three knobs edit only that row. For example, to keep the bass part, select BASS with K1 and turn K3 to LOCK. Set K4 to zero to request a new seed for the highlighted track.

**RAND** requests a fresh unlocked take when playback starts from the top and when FULL or REPEAT restarts a song. It keeps the same take through section changes. **KEEP** retains the vocal seed. **OFF** disables VOX and the new touch variation. Use OFF to compare with the previous firmware.

Each free track has its own seed from 1 to 9999. Select zero for a new seed. For a clean replay, set the seed while stopped, then start from the beginning. LOCK retains that track's seed. A zero Variation setting also holds the seed. The VOX setting controls the existing motif engine's variation amount. A new seed can produce a similar phrase.

Defaults are 75 for VOX, 25 for drums, 30 for bass and 25 for keys. Backing variation affects drum attack, bass pick attack and keyboard touch. Keys also make a little space while VOX is audible. The new controls leave the underlying chord chart and rhythmic patterns alone.

A take stores control values and seeds. It does not record audio or freeze the existing Humanize, generated chord walks, live cues or effects. For the closest repeat, keep the same piece, progression, transpose, song mode and section order.

## Play a vocal line yourself

Press **LFO** and turn K2 to choose a singer. Press **ARP** and select VOX with K1. Play the keys for a live lead, even during an Intro. Leaving Jam returns control to the automatic singer unless a recorded VOX part is active. Press SEL + REC in Jam to mute or restore a take. In Smart DJ, a new song can change the singer temporarily.

To keep the melody, tap **REC** before playing, stop with **PLAY**, release the keys and tap **SAVE**. The [PC Song Manager](PC-SONG-MANAGER.md) exports a recorded lead on its own JAM VOX track in the full MIDI file.

![VOX, KEYS and BASS in Jam](img/rock-jam.png)

## Hardware checks

The maintainer tested v0.9.7-frets on a physical M-VAVE FM-1, including a Smart DJ session of over eight hours. The release uses the same firmware source with the final version label. Check CPU and XR while playing dense arrangements with effects, then check USB audio, external clock, repeated count-ins and recall after power cycling. Back up existing pieces before testing. The voice preference and favorites are stored in global settings. Back up your pieces before downgrading. Older versions cannot preserve the new controls reliably when saving a piece again.
