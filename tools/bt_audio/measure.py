"""Log CPU and A2DP queue counters without changing songs or radio state."""
import csv,sys,struct,time,statistics
from pathlib import Path
import mido
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from fm1log import PREFIX,decode,unpack7

FIELDS="bt_ms state active peak_us feed_us blocks depth high overflow q q_high drop sent rx_bad rx_nobuf busy".split()

def port(names):
    matches=[s for s in names if "FM-1" in s]
    if len(matches)!=1:raise RuntimeError(f"Expected one FM-1, found {matches}")
    return matches[0]

def describe(rows):
    groups={}
    for r in rows:
        if not r['playing'] or not (r['active'] or r['state'] in (0,2,3,10,11)):continue
        key=(r['genre'],r['piece'],r['active'])
        if key not in groups or groups[key][-1][-1]['seq']+1!=r['seq']:
            groups.setdefault(key,[]).append([])
        groups[key][-1].append(r)
    for key,segments in groups.items():
        for s in segments:
            if len(s)<4:continue
            delta=lambda k:(s[-1][k]-s[0][k])&0xffffffff
            peak=lambda k:max(r[k] for r in s)
            print("genre=%s piece=%s BT=%s"%key,round(delta('ms')/1000,2),"s",
                  "audio CPU mean/max",round(statistics.mean(r['cpu'] for r in s),1),peak('cpu'),
                  "feed %",round(delta('feed_us')/max(1,delta('bt_ms'))/10,2),
                  "max us",peak('max_us'),"shed2+",sum(r['shed']>=2 for r in s),"/",len(s),
                  "deltas",{k:delta(k) for k in 'xruns late crashes overflow drop sent rx_bad rx_nobuf busy'.split()},
                  "peaks",{k:peak(k) for k in 'peak_us high q_high stk_irq stk_main'.split()})

def capture(seconds,path):
    rows=[]
    with mido.open_input(port(mido.get_input_names())) as rx, mido.open_output(port(mido.get_output_names())) as tx, open(path,'x',newline='') as out:
        send=lambda k:tx.send(mido.Message("sysex",data=PREFIX+[k]))
        start=time.monotonic()
        arm=ask=last=0
        bt=None
        try:
            while time.monotonic()-start<seconds:
                now=time.monotonic()
                if now>=arm:
                    send(1)
                    arm=now+4
                    ask=now+.15
                elif now>=ask:
                    send(6)
                    ask=now+.52
                for m in rx.iter_pending():
                    if m.type!="sysex":continue
                    if list(m.data[:3])==[125,80,76]:
                        b=bytes(unpack7(m.data[3:]))
                        if len(b)==64:
                            bt=dict(zip(FIELDS,struct.unpack("<16I",b)))
                            last=now
                    r=decode(m.data)
                    if not r or not bt or now-last>1:continue
                    r.update(bt)
                    if not rows:
                        writer=csv.DictWriter(out,fieldnames=list(r))
                        writer.writeheader()
                    if not rows or rows[-1]['state']!=r['state']:print(bt,flush=True)
                    writer.writerow(r)
                    out.flush()
                    rows.append(r)
                if now-start>5 and not rows:raise RuntimeError("No combined radio/CPU telemetry")
                time.sleep(.01)
        finally:
            send(0)
    if not rows:raise RuntimeError("No telemetry")
    print(len(rows),"reports",path)
    describe(rows)

if __name__=="__main__":
    capture(int(sys.argv[1]),sys.argv[2])
