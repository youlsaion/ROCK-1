"""Log periodic snapshots until 30 minutes of uninterrupted streaming and playback."""
import json, time, sys, subprocess
from pathlib import Path

def snapshot():
    cmd=[sys.executable, str(Path(__file__).resolve()), "--snapshot"]
    return json.loads(subprocess.check_output(cmd, timeout=18))

import soak, stall, timing, adaptive

def monitor(path, seconds=1800):
    first=None
    deadline=time.monotonic()+seconds+360
    with open(path,"x",encoding="utf8") as log:
        while time.monotonic()<deadline:
            try:
                snap,event,delay,radio,peer=snapshot()
            except (OSError,RuntimeError,subprocess.SubprocessError,ValueError) as exc:
                print(str(exc),flush=True)
                time.sleep(10)
                continue
            if (not first or snap["starts"]!=first["starts"] or
                    snap["uptime_ms"]<first["uptime_ms"] or not snap["current"]):
                first=snap
            elapsed=min(snap["playing"]-first["playing"],snap["current"]-first["current"])*512/44100
            print(json.dumps(dict(soak=snap,stall=event,timing=delay,radio=radio,peer=peer,seconds=elapsed)),file=log,flush=True)
            print(round(elapsed),snap["mean_render_pct"],snap["queue_losses"],event["stalls"],event["peak_ms"],snap["xruns"],radio["windows"],peer["active_channels"],flush=True)
            if elapsed>=seconds and snap["uptime_ms"]-first["uptime_ms"]>=seconds*1000:
                return
            time.sleep(min(20,max(5,seconds-elapsed)))
    raise SystemExit("Incomplete stream, see snapshots")

if __name__=="__main__":
    if sys.argv[1]=="--snapshot":
        print(json.dumps([soak.read(),stall.read(),timing.read(),adaptive.read(),adaptive.read(True)]))
    else:
        monitor(sys.argv[1])
