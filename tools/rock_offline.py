#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Bundle a built emulator into one local HTML file with no network dependencies."""
import base64
from pathlib import Path
import re

root = Path(__file__).resolve().parents[1]
src = root / "web/emu"
out = root / "build/emu"
page = (src / "index.html").read_text(encoding="utf8")
worklet = (src / "worklet.js").read_bytes()
wasm = (out / "amb.wasm").read_bytes()


def data(mime, data):
    return "data:" + mime + ";base64," + base64.b64encode(data).decode("ascii")


page = re.sub(r'<link [^>]*https://fonts\.[^>]*>', '', page)
page = re.sub(r'<nav>.*?</nav>', '<nav>Hold O and turn PRESETS to change genre</nav>', page)
page = page.replace('href="../"', 'href="#"')
page = page.replace('fetch("amb.wasm")', 'fetch("' + data("application/wasm", wasm) + '")')
page = page.replace('addModule("worklet.js")', 'addModule("' + data("text/javascript", worklet) + '")')
target = out / "ROCK-1.html"
target.write_text(page, encoding="utf8", newline="\n")
print(target)
