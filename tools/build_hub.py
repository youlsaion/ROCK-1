# SPDX-License-Identifier: GPL-3.0-only
"""Build the FM-1 conversion. --release-tag also checks and packages the release."""
import argparse
import hashlib
import io
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import zipfile

ROOT = Path(__file__).resolve().parents[1]
WASM = "rock-1.wasm"
MANIFEST = "rock-1.json"
SDK_FILES = ("vibe_sdk.c", "vibe_font.c", "vibe_font.h")
SDK_HEADERS = ("vibe.h", "vibe_gfx.h", "vibe_dsp.h")
NOTICES = ("NOTICE", "LICENSE", "LICENSE-FONTS")


def release_version(tag):
    if not re.fullmatch(r"v?[0-9]+\.[0-9]+\.[0-9]+(?:-[0-9A-Za-z]+(?:[.-][0-9A-Za-z]+)*)?", tag):
        raise ValueError(f"Expected a version tag such as v1.0.0 or v1.0.0-rc.1, got {tag!r}")
    return tag.removeprefix("v")


def compile_wasm(zig, inc, src, version, target):
    tmp = Path("build/hub-obj")
    tmp.mkdir(exist_ok=True, parents=True)
    if not Path("build/gen/felucca_font.h").exists():
        Path("build/gen").mkdir(exist_ok=True)
        subprocess.run([sys.executable, "tools/gen_font.py", "build/gen/felucca_font.h"], check=True)
    flags = [
        "-target", "wasm32-freestanding", "-O2", "-g0", "-ffp-contract=off",
        "-std=gnu99", "-nostdlib", "-ffreestanding", "-matomics", "-mbulk-memory",
        "-fvisibility=hidden", "-DEN_HOST", "-DEN_WEB", f'-DEN_VERSION="{version}"',
        "-Iweb/emu/shim", "-Ifirmware/src", "-Ifirmware/src/dsp", "-Ibuild/gen",
        "-I" + str(inc), "-I" + str(src),
    ]
    objects = []
    for source in ("web/hub/player.c", "web/emu/amb_web.c", "firmware/src/dsp/amb.c",
                   "web/emu/shim/libc.c", src / "vibe_sdk.c", src / "vibe_font.c"):
        obj = tmp / (Path(source).stem + ".o")
        subprocess.run([zig, "cc", *flags, "-c", source, "-o", obj], check=True)
        objects.append(obj)
    subprocess.run([zig, "wasm-ld", "--no-entry", "--export=__heap_base", "--export=__data_end",
                    "--shared-memory", "--max-memory=67108864", "-z", "stack-size=1048576",
                    "-o", target, *objects], check=True)


def archive(entries):
    # Fixed timestamps and sorted names make packaging independent of checkout time.
    buf = io.BytesIO()
    with zipfile.ZipFile(buf, "w") as z:
        for name, data in sorted(entries.items()):
            z.writestr(zipfile.ZipInfo(name), data, compress_type=zipfile.ZIP_DEFLATED)
    return buf.getvalue()


def pack(out, version, sdk, inc, src):
    # Explicit inputs only. Never include the working tree, backups or private drafts.
    files = {name: Path(name).read_bytes() for name in
             ("LICENSE", "LICENSING.md", "NOTICE.md", "web/hub/README.md")}
    for p in Path("LICENSES").glob("*.txt"):
        files[p.as_posix()] = p.read_bytes()
    for name in NOTICES:
        files["sdk/" + name] = (sdk / name).read_bytes()
    sources = dict(files)
    for name in ("tools/build_hub.py", "tools/gen_font.py", "host/amb_host.c",
                 "web/hub/player.c", "web/emu/amb_web.c", "web/emu/browser.inc",
                 "firmware/src/gfx.c", "build/gen/felucca_font.h"):
        sources[name] = Path(name).read_bytes()
    for folder in ("web/emu/shim", "firmware/src/app", "firmware/src/dsp", "firmware/src"):
        for p in Path(folder).iterdir():
            if p.suffix in ((".h",) if folder == "firmware/src" else (".h", ".c", ".inc")):
                sources[p.as_posix()] = p.read_bytes()
    for p in Path("assets/fonts").iterdir():
        if p.suffix in (".bdf", ".ttf", ".txt"):
            sources[p.as_posix()] = p.read_bytes()
    for name in SDK_FILES:
        sources["sdk/src/" + name] = (src / name).read_bytes()
    for name in SDK_HEADERS:
        sources["sdk/include/" + name] = (inc / name).read_bytes()
    for name in (WASM, MANIFEST):
        files[name] = (out / name).read_bytes()
    sources["web/hub/firmware.json"] = files[MANIFEST]
    files["source.zip"] = archive(sources)
    files["README.md"] = files.pop("web/hub/README.md")
    target = out / f"ROCK-1-{version}-VIBE.zip"
    target.write_bytes(archive(files))
    with zipfile.ZipFile(target) as z:
        if z.testzip() or any(z.read(n) != (out / n).read_bytes() for n in (WASM, MANIFEST)):
            raise ValueError("Archive verification failed")
    return target


def main():
    os.chdir(ROOT)
    ap = argparse.ArgumentParser()
    ap.add_argument("--sdk", type=Path, required=True, help="VIBE FM SDK sdk/ directory")
    ap.add_argument("--zig", default="zig")
    ap.add_argument("--release-tag", help="Build and verify three assets under build/vibe/<version>/")
    args = ap.parse_args()
    sdk = args.sdk.resolve()
    inc = sdk / "include" if (sdk / "include").exists() else sdk
    src = sdk / "src" if (sdk / "src").exists() else sdk
    card = json.loads(Path("web/hub/firmware.json").read_bytes())
    release = args.release_tag is not None
    version = release_version(args.release_tag if release else card["version"])
    card["version"] = version
    out = Path("build/vibe") / version if release else Path("output/ROCK-1-Hub")
    out.mkdir(exist_ok=True, parents=True)
    compile_wasm(args.zig, inc, src, version, out / WASM)
    data = (out / WASM).read_bytes()
    if not data.startswith(b"\0asm") or version.encode() not in data:
        raise ValueError("Invalid WASM or missing version")
    (out / MANIFEST).write_text(json.dumps(card, ensure_ascii=False, indent=2) + "\n",
                                encoding="utf-8", newline="\n")
    if not release:
        for name in NOTICES:
            shutil.copyfile(sdk / name, out / ("SDK-" + name + ".txt"))
        for name in ("LICENSE", "NOTICE.md", "LICENSING.md"):
            shutil.copyfile(name, out / name)
        print(out / WASM, len(data))
        return
    checker = sdk.parent / "tools/vibe-check.mjs"
    if not checker.exists():
        checker = sdk / "vibe-check.mjs"
    env = dict(os.environ)
    env.setdefault("HOME", str(Path.home()))
    validator = env.get("WASM_VALIDATE") or shutil.which("wasm-validate")
    if not validator:
        raise RuntimeError("Release builds require WABT wasm-validate")
    subprocess.run([validator, "--disable-reference-types", "--enable-threads", out / WASM], check=True)
    subprocess.run(["node", checker, out / WASM, "--seconds", "60"], check=True, env=env)
    bundle = pack(out, version, sdk, inc, src)
    for path in (out / WASM, out / MANIFEST, bundle):
        print(hashlib.sha256(path.read_bytes()).hexdigest(), path)


if __name__ == "__main__":
    main()
