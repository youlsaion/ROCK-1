# ROCK-1 for the Web Player

This is an FM-1 firmware conversion built with the VIBE FM SDK. Drop rock-1.wasm onto https://play.thefirmwarehub.com/ or choose YOUR OWN. For a field that requests only WebAssembly, choose rock-1.wasm. The optional rock-1.json describes this build. Keep the FM-1 installer and its .fwsc package separate.

## Controls

Turn A for main pages. Hold SHIFT and turn A for details. Tap F6 for Set List or hold it for Band Mix. Tap K1 to return to HOME.

Wait for HOME. Tap PLAY or hold SEL and press PLAY for Smart DJ. Press STOP to stop. Press ARP for JAM, then play keys or pads. Press HOME to return. Hold SEL (F2) and tap ARP (K3) for the full-screen guitar guide. Turn the four knobs to choose a pattern, show scale or chord tones, set the green cue and change tempo.

| Web Player | FM-1 |
| --- | --- |
| F1–F6 | FX, SEL, ENV, LFO, EDIT, GLO |
| K1–K6 buttons | HOME, SAVE, ARP, SEQ, PLAY, REC |
| A, B, DATA | SELECT, ALGORITHM, PRESETS |
| GLO + DATA | Genre |
| Encoders 1–4 | Knobs 1–4 |
| SHIFT | SEL |

Saved songs use the host's storage if available. They do not sync with the physical FM-1. Keep the same player and firmware identifier to reopen saved state.

## Rebuild

Use Python 3 and Zig 0.13.0. The matching source archive includes the SDK sources used for the build, the font header, and notices. From its root run:

    python tools/build_hub.py --sdk sdk --zig zig

For a checkout, use the sdk folder from https://github.com/Vibe-FM-SDK/vibe-fm-sdk/tree/bf4b58f8d85a8ead9baae9d456412a438deaa630 and install Pillow for font generation if needed. To check the build with the SDK's tools, run:

    node path/to/tools/vibe-check.mjs output/ROCK-1-Hub/rock-1.wasm --seconds 60

ROCK-1 runs its FM-1 simulation on a single flow. The player supplies the audio buffer. The 44.1 kHz engine resamples to the host rate. For redistribution include the corresponding source and the project and SDK license notices.
