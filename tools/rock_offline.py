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
page = page.replace('href="../manager/"', 'href="https://youlsaion.github.io/ROCK-1/manager/"')
page = page.replace('id="mapsend"', 'id="mapsend" style="display:none"')
backup = (src.parent / "fm1backup.js").read_text(encoding="utf8").replace("export ", "")
library = (src / "library.js").read_text(encoding="utf8")
library = library.replace('import "./rockbridge.js";',(src.parent / "rockbridge.js").read_text(encoding="utf8"))
library = re.sub(r'^import .*?from "./fm1backup.js";', lambda _: backup, library, flags=re.M)
page = page.replace('<script type="module" src="library.js"></script>', '<script type="module">\n' + library + '\n</script>')
page = page.replace('href="../"', 'href="#"')
page = page.replace('fetch("amb.wasm")', 'fetch("' + data("application/wasm", wasm) + '")')
page = page.replace('addModule("worklet.js")', 'addModule("' + data("text/javascript", worklet) + '")')
target = out / "ROCK-1.html"
target.write_text(page, encoding="utf8", newline="\n")
print(target)
