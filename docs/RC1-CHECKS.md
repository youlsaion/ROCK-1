# ROCK-1 v1.0.0-RC1 verification

The maintainer finished the **0.9.9-LIVE** play test on a physical FM-1. The checks below concern the **local RC1** build. The maintainer subsequently play-tested RC1 on an FM-1. The measurements below are from the original host and browser tests.

## Factory arrangements

The native Song Manager engine rendered all 220 FULL arrangements once with seed 37, at 44.1 kHz and gain 2800. The combined duration was **10.03 hours** of offline audio. This is separate from the [v0.9.8 hardware endurance test](MEMORY.md#smart-dj-endurance-test).

| Check | Result |
|---|---|
| Stereo sample peak | 63.0% of full scale at most. No samples reached the 24-bit limit. |
| Whole-song RMS | −26.32 to −22.34 dBFS. This measures signal level, not perceived loudness. |
| Quiet passages | Longest run of blocks below −80 dBFS was 1.05 s in Damp Concrete. The bass-led opening leaves space before the band enters. |
| Bass | MIDI 24–47. Neck Snap repeats one pitch 17 times in a fast riff. |
| Automatic VOX | At most five consecutive attacks on one pitch. Verse averaged MIDI 64.7 and 201 ticks. Chorus averaged 70.9 and 239 ticks at 96 PPQ. |
| Form | All songs reached Outro with a named final chord. All 220 opening attack grids were distinct. |
| Similarity | The closest pair was Pocket Knife and Brass Knuckle at 92.8% overlap. The comparison uses instrument and sixteenth-note position across bars 5–16, ignoring pitch and velocity. The two funk grooves share a rhythm but differ in harmony. |

For listening checks, the slowest and fastest piece in each style supplied short Verse and Chorus excerpts (44 pieces). Additional spot checks covered sparse openings, repeated notes and similar grooves. These were downsampled excerpts. The automatic measurements covered the full duration of each song. Listening was limited to excerpts. The pass excludes effect tails after transport stop, custom songs, other seeds and live CPU load.

## Export and rehearsal

- The production MIDI writer exported 220 arrangements from native event logs using the matching WASM chart settings. An independent Mido read checked track names, programs, tempo, time signature, section markers, chord text, note events and track endings. A separate three-part JAM fixture included a note continuing beyond the arrangement.
- The first pass found 57 generated keyboard notes lasting only one or two ticks. After the export fix, none remained. JAM offsets and lengths matched the fixture. The composition tests covered independent Verse chords and adjacent Chorus transposition.
- Edge printed the 80-bar Day Trip chart on two A4 pages. Printing at the top and after scrolling preserved the title, E Dorian guide, frets 11–15 and final Outro. Section headings stayed with their bars.
- Browser tests covered A–B, section repeat, a trainer step from 140 to 145 BPM, bass-only MIDI export and a draft round trip through the emulator. Host tests covered a mixed setlist, WAIT, previous and next, saved songs, reboot, six meters, maximum reverb and a full recorder.
- Before final release, verify saved songs and JAM takes, test the setlist with a pedal, monitor System Health and import MIDI into two DAWs. The parser check does not cover how a DAW displays markers or assigns instruments.

## Reproduce the catalog pass

Build PC Song Manager first. Use the same generated headers as the host tests and install Mido in your test environment. Run from the repository root on a POSIX host with GCC, Node and Python 3.

```sh
set -eu
mkdir -p build/audit/data
gcc -std=gnu99 -O3 -DEN_HOST -DEN_WEB -DEN_COMPACT_ROOM=1 -ffp-contract=off -Ibuild/gen -Ifirmware/hal -Ifirmware/src -Ifirmware/src/dsp tests/host/catalog_audit.c web/manager/dsp.c -lm -o build/audit/render
for i in $(seq 0 219); do
  build/audit/render "$i" > "build/audit/data/$i.csv"
done
node tests/catalog_export.cjs build/audit/data
python3 tests/catalog_check.py build/audit/data
```

Each song runs in a fresh process. Supply a second filename to the renderer to retain up to three seconds per section type as 11,025 Hz signed 16-bit mono PCM on a little-endian host.
