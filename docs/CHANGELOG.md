# ROCK-1 release notes

## 0.7.1

- Use FM-1_821 for the package and both USB identity replies. Check the boot screen for the version.
- Recognize UC25HQ80 and P25Q80 chips in the application. Unknown chips retain the RAM-only fallback.
- Tested on a physical FM-1 from stock V15 and custom firmware. Switching back to SLOOP 2.8.5 was successful. Both MIDI identity queries returned FM-1_821.

## 0.7.0

- HOME shows the generated progression from the first chord. With Loop off it shows three upcoming changes. The next chord in variation mode is chosen before it plays.
- The boot sequence shows the guitar, I-ON Music Group, youlsa@i-on.net and the PERF-1 base revision.
- The maintainer flashed and tested this build on the M-VAVE FM-1. Its firmware identity is `FM-1_7000700`.

## Earlier ROCK-1 development

The first six builds introduced the three-track arrangement, 22 rock genres, 220 piece titles, acoustic-style drum kits, bass guitar tones, keyboard parts and the HOME chord chart. The former Acid and Pluck slots remain silent for compatibility.

ROCK-1 started from [PERF-1 revision 3492f6a](https://github.com/dagnazty/PERF-1/tree/3492f6a), after the 0.16.3 release. The [upstream history](https://github.com/dagnazty/PERF-1/blob/3492f6a/docs/CHANGELOG.md) covers earlier development.
