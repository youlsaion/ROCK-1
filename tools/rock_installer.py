#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Bundle a local ROCK-1 installer from a release build, without touching a device."""
import argparse
import base64
import hashlib
import json
import re
import sys
from pathlib import Path

import fm1_install
import fm1pkg_make
from gen_pats import SCORES

ROOT = Path(__file__).resolve().parents[1]
WEB = ROOT / "web"
sys.path.insert(0, str(WEB))
from make_site import strip_module


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("version")
    parser.add_argument("--build", type=Path, default=ROOT / "build")
    parser.add_argument("--sdk", type=Path)
    parser.add_argument("--validator", type=Path, help="Embed a matching emulator WASM for offline backup validation")
    args = parser.parse_args()
    version = args.version
    if not re.fullmatch(r"\d{1,2}\.\d{1,2}\.\d{1,2}", version):
        parser.error("expected X.Y.Z")
    product = "FM-1_821"
    pkg = (args.build / f"amb-{version}.fwsc").read_bytes()
    app = (args.build / "amb.bin").read_bytes()
    loader = (args.build / "loader/ota.bin").read_bytes()
    if fm1_install.product_of(pkg) != product or fm1_install.LOADER_MARK not in pkg:
        raise SystemExit("Invalid FM-1 release identity or missing loader")
    labels = [row.split()[0] for row in SCORES.strip().splitlines()]
    for label in [product, version, "ROCK-1", "I-ON SIDE-B", "youlsa@i-on.net", *labels]:
        if label.encode() not in app:
            raise SystemExit(f"Missing firmware label {label}")
    fm1pkg_make.SDK = args.sdk
    flash = fm1pkg_make.flash_image(app, fm1pkg_make.KEY)
    if fm1pkg_make.ufw(flash, loader, product) != pkg:
        raise SystemExit("Package does not match the application, loader and SDK")
    digest = hashlib.sha256(pkg).hexdigest()
    meta = dict(version=version, product=product, sha256=digest,
                pkg="data:application/octet-stream;base64," + base64.b64encode(pkg).decode())
    validator = args.validator or args.build / "emu" / "amb.wasm"
    if validator.exists() or args.validator:
        data = validator.read_bytes()
        if not data.startswith(b"\x00asm") or b"web_valid" not in data:
            parser.error("Expected a ROCK-1 emulator with backup validation")
        meta["validator"] = base64.b64encode(data).decode()
    elif int(version.split(".")[0]) >= 1:
        parser.error("Build the emulator first or specify --validator for release installers")
    lib = "\n".join(strip_module((WEB / f"fm1{name}.js").read_text(encoding="utf8"))
                    for name in ("pkg", "ota", "backup", "idle"))
    page = (WEB / "amb_installer.html").read_text(encoding="utf8")
    page = re.sub(r'<link [^>]*https://fonts\.[^>]*>', '', page)
    page = re.sub(r'<nav>.*?</nav>', '', page)
    page = page.replace('href="../manual/', 'href="https://github.com/youlsaion/ROCK-1/blob/main/docs/MANUAL.md')
    page = page.replace('href="../"', 'href="#top"').replace('<body>', '<body id="top">')
    page = page.replace("<h1>Install ROCK-1</h1>", f"""<h1>Install ROCK-1 {version}</h1>
  <div class="card warn" lang="en">
    <b>M-VAVE FM-1 only</b>
    <p>Back up your pieces first. Connect directly by USB, open this file in Chrome or Edge,
    select Install and allow MIDI access with SysEx. Keep power and USB connected until
    the FM-1 has restarted and the installer confirms success. An interrupted write can
    leave the device unable to start.</p>
    <p class="small">{product} · {len(pkg):,} bytes</p>
  </div>""")
    page = page.replace('if (productOf(pkg) !== meta.product)', '''const hash = await crypto.subtle.digest("SHA-256", pkg);
    const hex = Array.from(new Uint8Array(hash), b => b.toString(16).padStart(2, "0")).join("");
    if (hex !== meta.sha256 || productOf(pkg) !== meta.product)''')
    if "hex !== meta.sha256" not in page:
        raise SystemExit("Installer template changed")
    page = page.replace("/*LIB*/", lib).replace("/*META*/", json.dumps(meta))
    stem = f"ROCK-1-{version}"
    out = ROOT / "build" / stem
    out.mkdir(exist_ok=True)
    (out / f"{stem}.fwsc").write_bytes(pkg)
    (out / f"{stem}-Install.html").write_text(page, encoding="utf8", newline="\n")
    (out / "SHA256SUMS.txt").write_text(f"{digest}  {stem}.fwsc\n", encoding="ascii")
    print(out, product, digest)


if __name__ == "__main__":
    main()
