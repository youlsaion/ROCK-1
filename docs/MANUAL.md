# ROCK-1

**Version 0.7.1** · M-VAVE FM-1 · Nate Park · I-ON Music Group

ROCK-1 generates a backing band with three tracks. Keyboard plays the harmony, Bass outlines the chord changes and Drums provides six independent lanes. The same engine runs in the browser emulator.

![Startup and HOME on the FM-1](img/rock-screen.png)

## Contents

1. Installation and recovery
2. Choosing a piece
3. Reading and editing chords
4. Keyboard and Bass
5. Drum kits and sequencing
6. Live performance
7. Storage and compatibility
8. Factory progressions
9. Troubleshooting

---

## 1. Installation and recovery

Back up anything you want to keep. Use only an FM-1 package from a trusted build. The maintainer flashed and tested version 0.7.1 on an FM-1. Flashing can still erase data or leave a unit unable to start.

1. Connect the FM-1 directly with a USB data cable. Close other programs using its MIDI ports.
2. Open **ROCK-1-0.7.1-Install.html** in Chrome or Edge. Check the version and allow MIDI access with SysEx when prompted.
3. Select **Install**. Keep the page open, the USB cable connected and the power stable throughout the write and restart.
4. Wait for the installer to verify the running version. The firmware identity is `FM-1_821`. Check the version on startup as well.

### Recovering an FM-1 that won't start

If ROCK-1 still runs, hold **OCT− and OCT+** together for five seconds to enter update mode. Release early to cancel. If the screen shows **UBOOT**, reconnect the installer and retry with a known good package.

After repeated startup crashes the unit can enter safe mode. Note the displayed address for a bug report. USB remains available for reinstallation. **PLAY** retries startup.

If the unit only appears as USB device `4C4A:8057`, consult the recovery notes in BUILDING.md before attempting a rescue. A damaged boot sector or power failure during a write can prevent recovery. Never interrupt an active write.

## 2. Choosing a piece

Hold **GLO** and turn **PRESETS** for the genre. Release GLO and turn PRESETS for the piece. **SEL + PRESETS** queues a change for the next bar. Each genre has ten slots and six drum patterns per piece.

In the browser, click **Switch on** and wait for the boot sequence. Choose a genre from the menu or hold **O** while turning PRESETS. **PLAY** stops or resumes playback. Start at a low listening volume.

Try CLASSIC 01 for a one-bar pulse or BLUES 01 for two bars per chord. The table at the end gives each bank’s scale and starting progression.

## 3. Reading and editing chords

**HOME** shows the piece title, genre, current chord and progression. The highlighted cell follows playback. On a programmed chart of up to four slots, each small mark below a chord represents one bar. Longer charts use two rows. **SEL + HOME** switches between chord symbols and degrees.

![Backroad King in E Mixolydian](img/rock-home.png)

### Programmed and generated changes

- **01–08** start with editable progressions. The chart wraps to the first slot at the end.
- **09–10** use Walk. The engine prepares the whole two-, four- or eight-chord loop before the first change.
- **Loop off** keeps the current chord on the left with the next three changes beside it.
- **Variation (~)** permits a new choice on later passes. The next chord is committed in advance. Later cells can change.

Tap **EDIT** to advance at the next bar or immediately while stopped. **REC** holds the current chord and lets the reverb ring. Press REC again to release it. A manual change or a drop can redirect a generated progression.

### Write your own progression

Hold **EDIT** or press **ENV** five times from HOME. Pick a slot with the first eight white keys. On a new Walk piece the editor can show the chords already heard, while HOME previews the upcoming ones.

| Knob | Setting |
|---|---|
| Chord | Select a scale degree. Hold extends the previous chord. |
| Type | Follow the piece or choose Triad, 7th, 9th, Sus, Dub, Fourths or 11th. |
| Bars | Set the duration to 1, 2, 4 or 8 bars. |
| Play | Walk generates changes. Loop plays your programmed slots in order. |

Changing Chord, Type or Bars selects Loop. Try degrees I, VII, IV and I in E Mixolydian with one bar each. Return to HOME to follow E, D, A and E. Store the piece to keep your changes.

## 4. Keyboard and Bass

Press **ENV** for Keyboard. Turn **SEL + ALGORITHM** to audition sounds. Repeated presses open Keys env, Keys LFO, Chords and Progression. On the Feel page, set **Comp** to **Auto** for the genre’s accompaniment.

- **Piano** — Grand, Rock Piano, Upright, Honky Tonk, Felt Piano, Bright CP
- **Electric Piano & Clavinet** — Rhodes, Suitcase, Wurli, Bark EP, Soft EP, Clavinet
- **Organ** — Hammond, B3 Drive, B3 Gospel, B3 Perc, B3 Rotary, Combo Organ
- **Mellotron** — Mello Str, Mello Flute, Mello Choir, Mello Brass, Mello Cello, Mello Orch

Press **LFO** for Bass. Choose Finger, Flats, Pick, Hard Pick, Muted, Amp Grit, Bridge or Deep. Repeated presses open Bass env, Bass LFO and Bass line. Try Flats with Upright in BLUES or Hard Pick with B3 Drive in HARD.

The instruments use synthesis throughout. The organ and tape-keyboard names describe timbres. Factory bass parts start an octave down with zero LFO depth.

## 5. Drum kits and sequencing

From HOME, tap **SEQ** three times for Kit. **SEL + ALGORITHM** changes the entire kit. The knobs let you combine kick, snare and rim, hats and tom from different kits. Under General MIDI mapping the rim uses note 37 and the tom uses 45.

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

On HOME, hold **SEL** and use white keys 1–6 for intro, verse, build, chorus, variation and fill. The selected pattern enters on a bar boundary. Hold **HOME** and turn **SELECT** to adjust tempo.

**ARP** opens Jam. Play Keyboard or Bass with the keys in the current scale. Hold SEL while playing for accents. Return to HOME before using SEL and the white keys for arrangement changes.

**FX** opens the effects menu. Tap a key to latch an effect or hold it for a temporary effect. **SEL + a key** opens that effect’s settings. Use **OCT−** in the FX menu to clear effects.

Outside Global, **SAVE** cues a breakdown. Press again for a build and drop, or hold for the drop. On Global the same button writes the piece. Check the page first.

Press **HOME** again from Tempo for Perform. Hold GLO for the mix controls. Double-tap HOME to open the separate visualizers or hold HOME for settings.

## 7. Storage and compatibility

Open **GLO**, confirm the current genre and slot, then tap **SAVE**. Wait for the stored confirmation. A brief fade during a flash write is expected. Save edits before switching banks or powering off.

> Holding SEL and SAVE together on Global for 1.5 seconds restores the factory version of the current slot. This discards your stored arrangement.

A stored slot overrides the factory piece. Older sound numbers can select different instruments in ROCK-1. The former Acid and Pluck positions are silent to preserve storage and routing compatibility. The old Pad part is now Keyboard.

Browser storage is separate from the FM-1 and from PERF-1. A different browser profile or site address can have a different set of saves. Back up pieces before clearing browser data.

## 8. Factory progressions

Tempo ranges cover the factory bank. Degrees and durations describe piece 01. Count degrees within the listed scale. For example, VII in E Mixolydian is D.

| Genre | Style | BPM | Scale | Chord degrees | Bars per chord |
|---|---|---:|---|---|---:|
| CLASSIC | Classic rock | 110–124 | Mixolydian | 1–7–4–1 | 1 |
| BLUES | Blues rock | 88–102 | Mixolydian | 1–4–5–4 | 2 |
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

- **No sound in the browser.** Click Switch on, check PLAY and the output volume, then check the track mutes.
- **One chord keeps playing.** Release REC, check the programmed slot durations and inspect Hold slots. A one-slot programmed loop repeats a single chord.
- **The title matches but the arrangement sounds different.** Check for an existing save in that slot before resetting anything.
- **The installer cannot see the FM-1.** Check the data cable, close competing MIDI applications and grant SysEx access.
- **Reporting a problem.** Include the version, device or browser, genre, piece number, tempo and steps to reproduce. Contact [Nate Park](mailto:youlsa@i-on.net).

ROCK-1 derives from PERF-1 0.16.3+ at revision 3492f6a. See LICENSING.md for credits and distribution terms.
