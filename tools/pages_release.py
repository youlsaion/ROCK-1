# SPDX-License-Identifier: GPL-3.0-only
"""Publish the verified emulator, PC Song Manager and quick reference."""
import hashlib
from io import BytesIO
import json
from zipfile import ZipFile
import os
from pathlib import Path
import re
import shutil
import subprocess


def assemble(release, fetch):
    tag = release["tag_name"]
    if release["draft"] or release["prerelease"] or not re.fullmatch(r"v\d+\.\d+\.\d+", tag):
        raise ValueError("Expected a stable vX.Y.Z release")
    assets = {a["name"]: a for a in release["assets"] if a["state"] == "uploaded"}
    checks = fetch(assets["SHA256SUMS.txt"]).decode("ascii").splitlines()

    def verified(suffix):
        filename = f"ROCK-1-{tag[1:]}-{suffix}"
        asset = assets[filename]
        content = fetch(asset)
        digest = hashlib.sha256(content).hexdigest()
        if digest + "  " + filename not in checks or asset.get("digest") != "sha256:" + digest:
            raise ValueError(f"Checksum mismatch for {filename}")
        print(f"Verified {filename} ({digest})")
        return content

    data = verified("Emulator.html")
    with ZipFile(BytesIO(verified("PC-Song-Manager.zip"))) as archive:
        entry = "ROCK-1-Song-Manager.html"
        if archive.namelist().count(entry) != 1:
            raise ValueError("Expected one standalone Song Manager at the ZIP root")
        manager = archive.read(entry)
    if b"<html" not in manager or b"WebAssembly" not in manager or b"WASM_DATA" in manager:
        raise ValueError("Expected a standalone Song Manager with its engine")
    if b"data:application/wasm;base64," not in data or b"data:text/javascript;base64," not in data:
        raise ValueError("Expected the standalone emulator with embedded WASM and worklet")
    out = Path("build/pages")
    (out / "emu").mkdir(parents=True)
    (out / "manager").mkdir()
    (out / "manager/index.html").write_bytes(manager)
    (out / "emu/index.html").write_bytes(data)
    shutil.copyfile("docs/ROCK-1-Cheatsheet.pdf", out / "cheatsheet.pdf")
    (out / "index.html").write_text(
        '<!doctype html><html lang="en"><meta charset="utf-8"><title>ROCK-1</title>'
        '<meta http-equiv="refresh" content="0;url=emu/">'
        '<a href="emu/">Play ROCK-1</a> <a href="manager/">PC Song Manager</a> <a href="cheatsheet.pdf">Cheat sheet</a> '
        f'<a href="https://github.com/youlsaion/ROCK-1/tree/{tag}">Source and licenses</a></html>',
        encoding="utf-8")


if __name__ == "__main__":
    repo = os.environ["GITHUB_REPOSITORY"]
    base = f"repos/{repo}/releases"
    latest = json.loads(subprocess.check_output(["gh", "api", base + "/latest"]))

    # The latest endpoint can lag behind a release event. Never downgrade on a rerun.
    if os.environ.get("GITHUB_EVENT_NAME") == "release":
        event = json.loads(Path(os.environ["GITHUB_EVENT_PATH"]).read_text())["release"]
        def version(item):
            return tuple(map(int, item["tag_name"].removeprefix("v").split(".")))

        if version(event) >= version(latest):
            latest = json.loads(subprocess.check_output(["gh", "api", f"{base}/{event['id']}"]))

    def download(asset):
        return subprocess.check_output(["gh", "api", f"{base}/assets/{asset['id']}",
                                        "-H", "Accept: application/octet-stream"])

    tag = latest["tag_name"]
    # Do not deploy a stale release from the push preceding publication.
    publish = True
    if os.environ.get("GITHUB_EVENT_NAME") == "push":
        pending = json.loads(Path("web/hub/firmware.json").read_text())["version"]
        publish = tag == "v" + pending
    if publish:
        assemble(latest, download)
    else:
        print(f"Waiting for v{pending} release (latest stable is {tag})")
    if "GITHUB_OUTPUT" in os.environ:
        with open(os.environ["GITHUB_OUTPUT"], "a") as out:
            print(f"publish={str(publish).lower()}", file=out)
            print(f"tag={tag}", file=out)
