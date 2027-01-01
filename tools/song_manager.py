# SPDX-License-Identifier: GPL-3.0-only
"""Build a single offline Song Manager HTML with clang/wasm-ld or Zig cc."""
import argparse
from pathlib import Path
import os
import base64
import subprocess

root = Path(__file__).resolve().parents[1]
os.chdir(root)
out = Path("build/manager")
out.mkdir(parents=True, exist_ok=True)
parser = argparse.ArgumentParser()
parser.add_argument("--zig", help="Path to zig executable (alternative to clang)")
parser.add_argument("--pack-only", action="store_true", help="Use the already built engine.wasm")
parser.add_argument("--refresh-page", action="store_true", help="Repack Pages with the matching verified release engine")
args = parser.parse_args()
if not args.pack_only and not args.refresh_page:
    if not Path("build/gen/felucca_font.h").exists():
        import sys
        Path("build/gen").mkdir(parents=True, exist_ok=True)
        subprocess.run([sys.executable,"tools/gen_font.py","build/gen/felucca_font.h"],check=True)
    cc = [args.zig, "cc", "-target", "wasm32-freestanding"] if args.zig else ["clang", "--target=wasm32"]
    subprocess.run(cc + ["-O2","-g0","-ffp-contract=off","-std=gnu99","-nostdlib","-ffreestanding",
        "-DEN_HOST","-DEN_WEB","-Iweb/emu/shim","-Ifirmware/src","-Ifirmware/src/dsp","-Ibuild/gen",
        "-Wl,--no-entry","-Wl,--export-dynamic","-Wl,-z,stack-size=1048576","-o",str(out/"engine.wasm"),
        "web/manager/engine.c","web/manager/dsp.c","web/emu/shim/libc.c"],check=True)

def read(name):
    return (Path("web/manager")/name).read_text(encoding="utf-8")

def encoded(path):
    return base64.b64encode(Path(path).read_bytes()).decode("ascii")

if args.refresh_page:
    page = Path("build/pages/manager/index.html")
    released = page.read_text(encoding="utf-8")
    version = next(line for line in read("index.html").splitlines() if "</strong></footer>" in line)
    if version not in released:
        print("Different manager version, keeping the complete release HTML.")
        raise SystemExit(0)
    engine = released.split('const wasmBytes=Uint8Array.from(atob("', 1)[1].split('"', 1)[0]
    if not base64.b64decode(engine, validate=True).startswith(b"\x00asm"):
        raise ValueError("Invalid release engine")
else:
    engine = encoded(out/"engine.wasm")

lib = read("../fm1backup.js").replace("export ","")+"\n"+read("library.js")
worker = lib + "\n" + read("preview-worker.js") + """
onmessage=({data})=>{
  try{
    if(data.wav) return renderWav(data);
    if(data.audio) return renderAudio(data);
    postMessage({song:renderSong(data.mod,data.objects,data.row,bars=>postMessage({bars}))})
  }
  catch(e){postMessage({error:e.message})}
};
"""
html = read("index.html").replace("WORKER_SOURCE",worker).replace("MAIN_SOURCE",
    lib+"\n"+read("usb.js")+"\n"+read("solo.js")+"\n"+read("preview.js")+"\n"+read("app.js")+"\n"+read("../rockbridge.js")+"\n"+read("live.js")+"\n"+read("compose.js")+"\n"+read("guitar.js")).replace("WASM_DATA",engine)
html=html.replace("SIDEB_DATA",encoded("assets/ion-side-b.png"))
html=html.replace("QR_SOURCE",read("qrcode.js"))
html=html.replace("TINY_SOURCE",read("tinysynth/webaudio-tinysynth.js")).replace("TINY_LICENSE",read("tinysynth/LICENSE"))
for key,name in [("CHAKRA","ChakraPetch-Bold"),("BARLOW","BarlowSemiCondensed-Medium")]:
    html = html.replace(key+"_DATA",encoded("assets/fonts/"+name+".ttf"))
for font in ["Barlow","ChakraPetch"]:
    html+="\n<!--\n"+Path("assets/fonts/"+font+"-OFL.txt").read_text(encoding="utf-8").replace("--","- -")+"\n-->\n"
dst=page if args.refresh_page else out/"ROCK-1-Song-Manager.html"
dst.write_text(html,encoding="utf-8")
print(dst,dst.stat().st_size)
