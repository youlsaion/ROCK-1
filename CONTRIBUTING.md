# Contributing to ROCK-1

[Open an issue](https://github.com/youlsaion/ROCK-1/issues) with the version, FM-1 or browser, genre, piece number and steps to reproduce. Include a short audio example or screenshot if it helps.

Use the [build guide](BUILDING.md) to reproduce the change. Run the emulator checks and the chord preview test. For arrangement changes, check both programmed and generated pieces. Edit the scores in `tools/gen_pats.py` and regenerate `firmware/src/dsp/pats.h`. Update the English manual and run `python3 tools/manual_html.py`.

Keep allocation and blocking calls out of the audio path. Use single-precision math. Preserve stored slot numbers and routing compatibility. Keep generated builds, SDK files, local settings and recordings out of commits.

Contributions are distributed under GPL-3.0-only. Keep copyright notices and consult [LICENSING.md](LICENSING.md) for third-party material.
