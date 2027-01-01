# Building ROCK-1

ROCK-1 builds on Linux x86-64 (or macOS/Windows through Docker or WSL: JieLi's toolchain is Linux x86-64 only). A release build makes:

| File | What |
| --- | --- |
| `build/amb.bin` | the firmware app |
| `build/loader/ota.bin` | the update loader |
| `build/amb-VERSION.fwsc` | the installable package (app + loader) |
| `build/emu/` | the browser emulator (WebAssembly) |

## Bluetooth Audio

Run the normal tools/build.py command below. It stages the hardware sources in a temporary directory, applies tools/bt_audio/inject.py using the bundled upstream sources and checks the resulting image and memory limits. The packed font stays in the device image. Host and web builds use the original font and system audio. The Bluetooth settings page is hardware only.

## Prerequisites

- Python 3.10 or later with Pillow (`pip3 install Pillow`).
- **The JieLi Linux toolchain** (clang 4.0.1 for pi32v2, from JieLi's package server): `tools/get_toolchain.sh` installs it to `~/.jieli/toolchain` (`JIELI_TOOLCHAIN` overrides). On macOS or with `JIELI_DOCKER=1` each tool runs in a `linux/amd64` `debian:bookworm-slim` container.
- **The JieLi AC79 SDK** (Apache-2.0). The package uses three of its files (`cpu/wl82/tools/uboot.boot`, `cfg_tool.bin`, `cfg/eq_cfg_hw.bin`); they are not part of this tree:

  ```
  git clone --depth 1 --branch AC79NN_SDK_V1.2.1_2023-12-13 https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK.git ~/fw-AC79_AIoT_SDK
  ```

  (`AC79_SDK` overrides the location.)
- A clang with the `wasm32` target (for the emulator), and Node.js (the web tests).

## Build the emulator

Use a clean checkout with Python, Pillow, Node.js, clang and wasm-ld. The browser build does not require the JieLi SDK.

```sh
mkdir -p build
python3 tools/make_params.py
EN_VERSION=1.0.4 sh web/emu/build_clang.sh
node tests/rock_emu_test.mjs
node tests/host/emu_test.mjs build/emu/amb.wasm
python3 tools/rock_offline.py
```

Open `build/emu/ROCK-1.html` and click **Switch on**. For the development page, run `python3 -m http.server 8000 --directory build/emu` and visit http://localhost:8000.

## Build the FM-1 package

With the toolchain and SDK installed, run these commands from the repository root. Pass the SDK root to the installer builder if yours is elsewhere.

```sh
mkdir -p build
python3 tools/gen_pats.py
sh build.sh --release 1.0.4
EN_VERSION=1.0.4 sh web/emu/build_clang.sh
python3 tools/rock_installer.py 1.0.4 --validator build/emu/amb.wasm --sdk "$HOME/fw-AC79_AIoT_SDK"
```

The installer embeds the matching emulator for offline validation of backup records. Build both from the same source and version. Run `node tests/web_backup_test.js` to exercise corrupt files, empty slots and JAM write order. The last command validates the app, loader and package against the SDK and creates `build/ROCK-1-1.0.4/` with the standalone installer, firmware and checksum. The internal `amb` filenames are inherited build conventions. Install only the packaged .fwsc or use the standalone installer.

## Publish the emulator, PC Song Manager and cheat sheet

Upload all assets to a draft release before publishing a stable `vX.Y.Z` tag. Build PC Song Manager with `python3 tools/song_manager.py --zig zig` using Zig 0.13.0. Include `ROCK-1-X.Y.Z-PC-Song-Manager.zip` with `ROCK-1-Song-Manager.html` at the archive root, the standalone `ROCK-1-X.Y.Z-Emulator.html` and `SHA256SUMS.txt` with standard SHA-256 lines (hex digest, two spaces, filename). Mark the release as Latest.

The [Pages workflow](.github/workflows/pages.yml) fetches the latest stable release and compares both web apps with both the checksum file and GitHub's asset digest. It publishes the apps at [the emulator URL](https://youlsaion.github.io/ROCK-1/emu/), [PC Song Manager](https://youlsaion.github.io/ROCK-1/manager/) and the current [cheat sheet](https://youlsaion.github.io/ROCK-1/cheatsheet.pdf). A failed check leaves the last deployment online. Keep GitHub Pages set to GitHub Actions.

For the optional Offline Studio ZIP, place `manager/ROCK-1-Song-Manager.html` beside `emu/ROCK-1.html` under a common root. The [VIBE workflow](.github/workflows/vibe-release.yml) separately builds and attaches the Hub WASM, JSON and VIBE ZIP after publication. Check both workflow runs.

After correcting an asset, promoting a prerelease or publishing with another workflow's default GitHub token, run **Actions → Publish ROCK-1 emulator and PC Song Manager → Run workflow** on main if no run started. Check the deployment before announcing the update.

To revise the A4 sheet, install ReportLab and run `python3 tools/rock_cheatsheet.py` from the repository root. Inspect the PDF in `output/pdf/`, copy it to `docs/ROCK-1-Cheatsheet.pdf` and commit both files. A change to that PDF on main also deploys the site.

## Test and publish locally

```sh
cc -O2 -std=c99 -ffp-contract=off -DEN_HOST -Ifirmware/src/dsp tests/host/walk_test.c firmware/src/dsp/amb.c -lm -o build/walk
build/walk
cc -O2 -std=c99 -ffp-contract=off -DEN_HOST -Ifirmware/src/dsp tests/host/sections_test.c firmware/src/dsp/amb.c -lm -o build/sections
build/sections
cc -O2 -std=c99 -ffp-contract=off -DEN_HOST -Ifirmware/src/dsp tests/host/practice_test.c firmware/src/dsp/amb.c -lm -o build/practice
build/practice
python3 tools/manual_html.py
python3 tools/make_pages_site.py 1.0.4 build/site
```

The practice test checks count-in timing, cancellation, external start, voicing, drum fills, bass pickups and transposition. The section test verifies all 16 positions for live piece changes and checks the four-bar opening, Verse loop, queued Chorus and full 80-bar song in all 220 pieces. It also tests six meters, manual Solo, live cues and both alternate feels. The preview test covers both generated pieces in every genre and all seven loop settings. The optional site build requires both builds above and **replaces the contents of the output folder**. Serve it with `python3 -m http.server 8000 --directory build/site`. The wider inherited regression suite is in `tests/run_tests.sh`.

## Install

From the site, or from the command line (needs `pip3 install mido python-rtmidi`):

```
python3 tools/fm1_install.py build/amb-1.0.4.fwsc
python3 tools/fm1_install.py --info          # identity of the connected FM-1
```

Installing firmware is at your own risk. Hold OCT- and OCT+ for 5 seconds for the update mode. If the FM-1 no longer starts but reaches the chip's update mode (4C4A:8057 on USB), `tools/fm1_rescue.sh` puts stock firmware back from a Mac; otherwise recovery needs [FM-1-transporter](https://github.com/kurogedelic/FM-1-transporter).

## What protects an install, and what does not

The installer's checks (identity read from the package's own markers, the loader mark, the CRCs, the head-equal check, the identity read back after the reboot) and the firmware's safe mode (two failed boots, then USB-only, then UBOOT by SysEx or OCT- + OCT+ held for five seconds) cover a bad *app*. They do not cover a corrupt start-up sector, a bad SPL, or power lost partway through the write with no resume record: no hardware recovery (ISP pads, boot strapping, a key chord) has been demonstrated for this chip, and the interrupted-write safety is by design, not yet tested with a power cut. Keep a way to restore the stock firmware to hand, and do not use `--force` on a package that was not built by this tree.

## Where things are

- `firmware/src/dsp/` the sound engine and chord planner, `firmware/src/app/` the UI and the project (`ui.c`, `project.c`, `viz.c`), `firmware/hal/` the hardware layer, `firmware/loader/` the update loader.
- `web/` the installer, emulator, editor; `tools/` build, package, install, telemetry (`fm1log.py`, `fm1sum.py`); `docs/MANUAL.md` the manual.
- Stored data: `firmware/src/app/project.c` (the packed 376-byte piece records, one flash object per genre), `firmware/src/storage.c` (the A/B sector objects and the flash map).

## PC Song Manager

Run `python3 tools/song_manager.py` with clang and wasm-ld after generating the font header. Test with `node tests/song_manager_test.cjs`. See the [PC guide](docs/PC-SONG-MANAGER.md) for Zig and offline use.

## GitHub Pages

Publish a stable `vX.Y.Z` release with `ROCK-1-X.Y.Z-Emulator.html`, `ROCK-1-X.Y.Z-PC-Song-Manager.zip` and `SHA256SUMS.txt`. Place `ROCK-1-Song-Manager.html` at the ZIP root. Include both asset hashes in standard SHA-256 format with two spaces before the filename.

The Pages workflow verifies both downloads against the checksums and GitHub asset digests. It publishes the emulator at `/ROCK-1/emu/`, the standalone manager at `/ROCK-1/manager/` and the current Cheat Sheet at `/ROCK-1/cheatsheet.pdf`. When the manager versions match, Pages repacks the verified release engine with the interface from main. This allows web fixes without replacing the offline ZIP. Missing or invalid assets stop deployment. After correcting release assets, rerun the workflow manually from Actions.

## Web Player and VIBE release assets

Publishing a GitHub release or prerelease triggers [the VIBE workflow](.github/workflows/vibe-release.yml). It checks out the release tag, builds with the pinned SDK and Zig 0.13.0, then runs WABT and the SDK's 60-second check. The upload job attaches three files and downloads them again to compare bytes.

| Release asset | Use |
| --- | --- |
| `rock-1.wasm` | Drop onto the [Web Player](https://play.thefirmwarehub.com/). |
| `rock-1.json` | Manifest for this conversion. The repository's `fmhub.json` still describes the FM-1 card. |
| `ROCK-1-<version>-VIBE.zip` | WASM and manifest at the root, with notices, licenses and corresponding source in `source.zip`. |

For a local check, install Node.js, WABT and the [build prerequisites](web/hub/README.md). Use the SDK checkout with its sibling tools directory. Run `python3 tools/build_hub.py --sdk /path/to/vibe-fm-sdk/sdk --release-tag v1.0.4`. The outputs go to `build/vibe/1.0.4/`. Use the actual release tag for other versions.

The release must allow asset uploads. To retry, run **Attach ROCK-1 Web Player and VIBE files** manually with an existing published tag that includes the build tools. A rerun skips identical files and stops on a conflict. If a release is published by another workflow using GITHUB_TOKEN, dispatch this workflow explicitly. The Web Player's public catalog is managed separately by the Hub.
