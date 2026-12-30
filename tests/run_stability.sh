#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
set -eu
cd "$(dirname "$0")/.."
out=build/host/stability
mkdir -p "$out" build/gen
[ -f build/gen/felucca_font.h ] || python3 tools/gen_font.py build/gen/felucca_font.h >/dev/null
flags="-std=gnu99 -O2 -DEN_HOST -DEN_WEB -DEN_COMPACT_ROOM=1 -ffp-contract=off -Ibuild/gen -Ifirmware/hal -Ifirmware/src -Ifirmware/src/dsp"
cc=${CC:-cc}
"$cc" $flags -c firmware/src/dsp/amb.c -o "$out/amb.o"
for name in sections hook jam_rec stability guitar navigation brand jam_vox takes; do
    "$cc" $flags "tests/host/${name}_test.c" "$out/amb.o" -lm -o "$out/$name"
    "$out/$name"
done
