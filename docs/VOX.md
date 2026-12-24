# ROCK-1 v0.9.3 · VOX and takes

The V meter on HOME shows the new instrumental voice. Start a song and listen for it in Verse. Intro, Solo, Outro and live band cues leave space for the player. The AAH, OOH and HUM settings shape three vocal formants on a single synth voice. Connected notes glide briefly without a fresh attack. Longer vowels acquire a little vibrato, and a gap allows the voice to start again cleanly. There are no recordings, sung words or network calls.

**Unreleased navigation update.** The screenshots show the development build. VOX now has a permanent fourth tab between BASS and DRM. Turn **SELECT** one step past Bass line to open Vocal. Press **ARP** to open Jam. In the [v0.9.3 release](https://github.com/youlsaion/ROCK-1/releases/tag/v0.9.3), VOX shares the BASS tab and Jam has its own tab. The four marks under VOX correspond to Vocal, Variation, Locks and Take IDs.

![Vocal, Variation, Locks and Take IDs](img/rock-vox.png)

## Quick mute

Hold **SEL** alone for 0.8 seconds, then release when the VOX prompt appears. Repeat to turn the voice back on. In the browser, hold and release **N**. Using any key, button or encoder while holding SEL cancels the toggle, even after the prompt appears. This changes Vocal K4 directly, so muting does not start a new take. From SOLO the first hold and release mutes the voice and restores the backing. In ORIG select GEN or SESS first.

## Quick comparison

1. Turn SELECT past Bass line to Vocal. Set K1 to GEN and K4 to ON.
2. Play the same piece twice from the start. Compare the VOX take numbers and listen for different phrasing over the same chart.
3. Switch to SESS to retain the vocal take while the backing touch changes. Use MUTE for guitar practice. SOLO isolates VOX, so the instrumental intro will be quiet.
4. To save a take, stop playback, open Global, then press SAVE. This writes the piece, including its settings and four IDs. SAVE outside Global is a performance cue.
5. Restore a saved piece to hear the stored IDs on its first pass. Lock the parts you want to keep across further repeats.

## SELECT pages between Bass line and Drums

| Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| Vocal | ORIG / SESS / GEN | AAH / OOH / HUM | Level | ON / MUTE / SOLO |
| Variation | VOX | Drums | Bass | Keys |
| Locks | VOX | Drums | Bass | Keys |
| Take IDs | VOX | Drums | Bass | Keys |

**GEN** requests a fresh unlocked take when playback starts from the top and when FULL or REPEAT restarts a song. It keeps the same take through section changes. **SESS** retains the vocal ID. **ORIG** disables VOX and the new touch variation. Use ORIG to compare with the previous firmware.

Each free track has its own ID from 1 to 9999. Select zero for a new ID. For a clean replay, set the ID while stopped, then start from the beginning. LOCK retains that track's ID. A zero Variation setting also holds the ID. The VOX setting controls the existing motif engine's variation amount. A new ID can produce a similar phrase.

Defaults are 75 for VOX, 25 for drums, 30 for bass and 25 for keys. Backing variation affects drum attack, bass pick attack and keyboard touch. Keys also make a little space while VOX is audible. The new controls leave the underlying chord chart and rhythmic patterns alone.

A take stores control values and seeds. It does not record audio or freeze the existing Humanize, generated chord walks, live cues or effects. For the closest repeat, keep the same piece, progression, transpose, song mode and section order.

## Hardware checks

The unreleased 0.9.3-tabs build was tested on a physical M-VAVE FM-1. After installation and reboot, the unit reported `FM-1_821` over USB. Check CPU and XR while playing dense arrangements with effects, then check USB audio, external clock, repeated count-ins and recall after power cycling. Back up existing pieces before testing. The new record occupies the retired acid line area within the existing bank layout. Older versions cannot preserve the new controls reliably when saving a piece again.
