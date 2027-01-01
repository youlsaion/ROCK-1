"""Read Phase 3 counters while playback continues. All durations are nominal."""
from measure import PREFIX,unpack7,port,mido,struct,time,decode
from fm1log import STACKS
import json

def report(data):
    fields="uptime_ms starts blocks playing dj current longest peak_us lo hi shed2_blocks pcm_peak pcm_losses sent queue_losses queue_peak".split()
    r=dict(zip(fields,struct.unpack("<16I",data)))
    total=r.pop("lo")+(r.pop("hi")<<32)
    for k in ("blocks","playing","dj","current","longest"):
        r[k+"_seconds"]=round(r[k]*512/44100,3)
    r["mean_render_pct"]=round(total*44100/(r["blocks"]*512*10000),2) if r["blocks"] else None
    return r

def read():
    with mido.open_input(port(mido.get_input_names())) as rx,mido.open_output(port(mido.get_output_names())) as tx:
        send=lambda k:tx.send(mido.Message("sysex",data=PREFIX+[k]))
        send(1)
        deadline=time.monotonic()+5
        row=stats=None
        ask=time.monotonic()+.35
        try:
            while time.monotonic()<deadline:
                if not stats and time.monotonic()>=ask:
                    send(8)
                    ask=time.monotonic()+.7
                for msg in rx.iter_pending():
                    if msg.type!="sysex":continue
                    if list(msg.data[:3])==[125,80,78]:
                        stats=report(bytes(unpack7(msg.data[3:])))
                    else:
                        row=decode(msg.data) or row
                if row and stats:
                    stats.update({k:row[k] for k in ("xruns","late","crashes","budget_us","cpu","shed")})
                    for k in ("stk_main","stk_irq"):
                        stats[k+"_free"]=STACKS[k]-row[k]
                    return stats
                time.sleep(.01)
        finally:
            send(0)
        raise RuntimeError("No complete Phase 3 reply")

if __name__=="__main__":
    print(json.dumps(read(),indent=2))
