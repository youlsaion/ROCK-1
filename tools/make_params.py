#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""The web editor's data (build/params.json), from the firmware itself so it cannot drift from it:

  * every parameter (name, range, default, the names of its values): tests/host/gparams.c compiled against the engine
  * the unit's own pages and what their four knobs are: firmware/src/app/ui.c (VIEW_NAME, VIEW_KNOB, KNOB_LABEL)
  * the DX7 algorithms' routing: firmware/src/dsp/fm6_core.inc (FM6_ALG)

    python3 tools/make_params.py            (needs cc; run it where the release is built)
"""
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, ".."))
AMB_H = os.path.join(ROOT, "firmware", "src", "dsp", "amb.h")
UI_C = os.path.join(ROOT, "firmware", "src", "app", "ui.c")
FM6 = os.path.join(ROOT, "firmware", "src", "dsp", "fm6_core.inc")
OUT = os.path.join(ROOT, "build", "params.json")

LANES = ["Kick", "Snare", "Rim", "Hat", "Open hat", "Tom"]
LAYERS = ["Keyboard", "Bass", "Drums"]


def strip_comments(t):
    t = re.sub(r"/\*.*?\*/", "", t, flags=re.S)
    return re.sub(r"//[^\n]*", "", t)


def param_enum():
    t = open(AMB_H, encoding="utf-8").read()
    end = t.index("P_NPARAMS")
    start = t.rindex("enum {", 0, end)
    body = strip_comments(t[start + len("enum {"):end + len("P_NPARAMS")])
    env = {"EN_NLANE": 6}
    names, cur = {}, 0
    for tok in [x.strip() for x in body.split(",") if x.strip()]:
        if "=" in tok:
            n, e = [s.strip() for s in tok.split("=", 1)]
            cur = int(eval(e, {}, dict(env, **names)))
        else:
            n = tok
        names[n] = cur
        cur += 1
    return names


def ui_tables(P):
    t = strip_comments(open(UI_C, encoding="utf-8").read())

    def block(name):
        m = re.search(r"%s\[[^\]]*\](?:\[[^\]]*\])?\s*=\s*\{" % re.escape(name), t)
        i = m.end()
        depth, j = 1, i
        while depth:
            j += 1
            depth += {"{": 1, "}": -1}.get(t[j], 0)
        return t[i:j]

    names = re.findall(r'"([^"]*)"', block("VIEW_NAME"))
    rows = re.findall(r"\{([^{}]*)\}", block("VIEW_KNOB"))
    labels = [re.findall(r'"([^"]*)"', r) for r in re.findall(r"\{([^{}]*)\}", block("KNOB_LABEL"))]
    groups = []
    for n, row, lab in zip(names, rows, labels):
        knobs = []
        for k, tok in enumerate([x.strip() for x in row.split(",")]):
            if tok in P:
                knobs.append({"p": P[tok], "label": lab[k] if k < len(lab) else tok})
        if knobs and n not in ("Jam", "Perform", "Visual", "Sequencer"):
            groups.append({"name": n, "knobs": knobs})
    return groups


def algorithms():
    t = open(FM6, encoding="utf-8").read()
    m = re.search(r"FM6_ALG\[32\]\[6\]\s*=\s*\{(.*?)\};", t, re.S)
    rows = re.findall(r"\{([^{}]*)\}", m.group(1))
    return [[int(x, 16) for x in r.split(",")] for r in rows]


def main():
    cc = os.environ.get("CC", "cc")
    exe = os.path.join(ROOT, "build", "host", "gparams")
    os.makedirs(os.path.dirname(exe), exist_ok=True)
    subprocess.check_call([cc, "-O1", "-std=c99", "-DEN_HOST", "-I" + os.path.join(ROOT, "firmware", "src", "dsp"), "-o", exe,
                           os.path.join(ROOT, "tests", "host", "gparams.c"), os.path.join(ROOT, "firmware", "src", "dsp", "amb.c"), "-lm"])
    params = json.loads(subprocess.check_output([exe]).decode("utf-8"))
    P = param_enum()
    assert len(params) == P["P_NPARAMS"], "the parameter table and the enum disagree"
    groups = ui_tables(P)
    byname = {g["name"]: g["knobs"] for g in groups}
    pl = lambda *items: [{"p": P[n], "label": lab} for n, lab in items]
    ls = lambda base, k, lab: {"p": P[base] + k, "label": lab}
    tabs = [
        {"name": "Tempo & global", "sections": [
            {"name": "Tempo", "knobs": byname["Tempo"]},
            {"name": "Global", "knobs": byname["Global"] + pl(("P_MIDI", "MIDI out (the USB & MIDI settings page)"))},
            {"name": "Scale and octave", "knobs": pl(("P_MODE", "Mode (scale)"), ("P_OCT", "Song octave"))}]},
        {"name": "Keyboard", "sections": [
            {"name": "Keyboard", "knobs": byname["Keyboard"]},
            {"name": "Envelope (the breath)", "knobs": byname["Keys env"]},
            {"name": "LFO", "knobs": byname["Keys LFO"]},
            {"name": "Chords", "knobs": [k for k in byname["Chords"] if k["label"] != "Root"]},
            {"name": "Place", "knobs": pl(("P_PAD_OCT", "Octave"), ("P_PAD_MAN", "By hand")) + [ls("P_PAN", 0, "Pan"), ls("P_SEND", 0, "Send")]}]},
        {"name": "Bass", "sections": [
            {"name": "Bass", "knobs": byname["Bass"]},
            {"name": "Envelope", "knobs": byname["Bass env"]},
            {"name": "LFO", "knobs": byname["Bass LFO"]},
            {"name": "Bass line (the bass as notes)", "knobs": byname["Bass line"]},
            {"name": "Place", "knobs": pl(("P_BASSOCT", "Octave"), ("P_DR_MAN", "By hand")) + [ls("P_PAN", 1, "Pan"), ls("P_SEND", 1, "Send")]}]},
        {"name": "Drums", "sections": [
            {"name": "Drums", "knobs": byname["Drums"]},
            {"name": "Kit", "knobs": byname["Kit"]},
            {"name": "Links (drums into voices)", "knobs": pl(("P_LINKS", "Links on")) + byname["Links"]},
            {"name": "Drum drift", "knobs": byname["Drum drift"]},
            {"name": "Feel (ghost notes, accents, keyboard rhythm)", "knobs": byname["Feel"]},
            {"name": "Phrase (chain, slice, time)", "knobs": [k for k in byname["Phrase"] if k["label"] != "Cond"]},
            {"name": "Place", "knobs": [ls("P_PAN", 4, "Pan"), ls("P_SEND", 4, "Send")]}] + [
            {"name": LANES[l] + " lane", "knobs": [ls("P_LANE", 3 * l, "Level"), ls("P_LANE", 3 * l + 1, "Tune"), ls("P_LANE", 3 * l + 2, "Decay"),
                                                 ls("P_PROB", l, "Probability"), ls("P_LLEN", l, "Length (steps)"), ls("P_DENS", l, "Density (50: as written)"), ls("P_COND", l, "Condition (0 always, 1 odd bars, 2 even, 3 first of 4, 4 last of 4, 5 first of 8, 6 fills, 7 not fills)"),
                                                 ls("P_LSRC", l, "Source pattern")]} for l in range(6)]},
        {"name": "Space & master", "sections": [
            {"name": "Space", "knobs": byname["Space"]},
            {"name": "Reverb", "knobs": byname["Reverb"]},
            {"name": "Master bus", "knobs": byname["Comp/Limit"]}]},
        {"name": "Mixer", "sections": [
            {"name": "Levels", "knobs": pl(("P_PAD", "Keyboard"), ("P_BASS", "Bass"), ("P_PULSE", "Drums"), ("P_NOISE", "Vinyl"))},
            {"name": "Pan", "knobs": [ls("P_PAN", k, label) for k, label in zip((0, 1, 4), LAYERS)]},
            {"name": "Send (echo and reverb)", "knobs": [ls("P_SEND", k, label) for k, label in zip((0, 1, 4), LAYERS)]},
            {"name": "Vinyl", "knobs": pl(("P_NZ_COLOR", "Wear"), ("P_NZ_PUMP", "Pump (the kick ducks it)"))}]},
    ]
    placed = {k["p"] for tb in tabs for s in tb["sections"] for k in s["knobs"]}
    unused = {v for name, v in P.items() if name.startswith(("P_AC_", "P_CM_")) or
              name in ("P_ACID", "P_STYLE", "P_PAN2", "P_PAN3", "P_SEND2", "P_SEND3", "P_LK_HAT", "P_LK_PERC")}
    left = [i for i in range(len(params)) if i not in placed and i not in unused]
    if left:                                                    # never lose a parameter: whatever no tab has yet
        tabs[-1]["sections"].append({"name": "More", "knobs": [{"p": i, "label": params[i]["n"]} for i in left]})
    other = left
    out = {"params": params, "tabs": tabs, "alg": algorithms(), "lanes": LANES, "layers": LAYERS,
           "enum": {k: v for k, v in P.items() if k in ("P_CM_SND", "P_CM_LVL", "P_NPARAMS", "P_TEMPO", "P_ROOT", "P_MODE", "P_PADTONE", "P_AC_WAVE", "P_PATTERN", "P_TUNE", "P_MIDI", "P_THEME")},
           "names": json.loads(subprocess.check_output([exe, "pieces"]).decode("utf-8"))}   # the pieces page: genres, pieces, where the DX voices start
    json.dump(out, open(OUT, "w", encoding="utf-8"), separators=(",", ":"))
    sys.stdout.write("params.json: %d parameters, %d tabs, %d sections, %d not on any tab, %d algorithms (%d B)\n" % (len(params), len(tabs), sum(len(x["sections"]) for x in tabs), len(left), len(out["alg"]), os.path.getsize(OUT)))


if __name__ == "__main__":
    main()
