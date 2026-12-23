# SPDX-License-Identifier: GPL-3.0-only
"""Publish only the verified emulator and the current quick reference."""
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess


def assemble(release, fetch):
    tag = release["tag_name"]
    if release["draft"] or release["prerelease"] or not re.fullmatch(r"v\d+\.\d+\.\d+", tag):
        raise ValueError("Expected a stable vX.Y.Z release")
    filename = f"ROCK-1-{tag[1:]}-Emulator.html"
    assets = {a["name"]: a for a in release["assets"] if a["state"] == "uploaded"}
    asset = assets[filename]
    data = fetch(asset)
    digest = hashlib.sha256(data).hexdigest()
    checks = fetch(assets["SHA256SUMS.txt"]).decode("ascii").splitlines()
    if digest + "  " + filename not in checks or asset.get("digest") != "sha256:" + digest:
        raise ValueError("Emulator checksum mismatch")
    if b"data:application/wasm;base64," not in data or b"data:text/javascript;base64," not in data:
        raise ValueError("Expected the standalone emulator with embedded WASM and worklet")
    out = Path("build/pages")
    (out / "emu").mkdir(parents=True)
    (out / "emu/index.html").write_bytes(data)
    shutil.copyfile("docs/ROCK-1-Cheatsheet.pdf", out / "cheatsheet.pdf")
    (out / "index.html").write_text(
        '<!doctype html><html lang="en"><meta charset="utf-8"><title>ROCK-1</title>'
        '<meta http-equiv="refresh" content="0;url=emu/">'
        '<a href="emu/">Play ROCK-1</a> <a href="cheatsheet.pdf">Cheat sheet</a> '
        f'<a href="https://github.com/youlsaion/ROCK-1/tree/{tag}">Source and licenses</a></html>',
        encoding="utf-8")
    print(f"Verified {filename} ({digest})")


if __name__ == "__main__":
    repo = os.environ["GITHUB_REPOSITORY"]
    base = f"repos/{repo}/releases"
    latest = json.loads(subprocess.check_output(["gh", "api", base + "/latest"]))

    def download(asset):
        return subprocess.check_output(["gh", "api", f"{base}/assets/{asset['id']}",
                                        "-H", "Accept: application/octet-stream"])

    assemble(latest, download)
