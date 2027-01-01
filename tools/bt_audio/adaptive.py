"""Read channel selection and queue state. No playback commands."""
from measure import PREFIX,unpack7,port,mido,struct,time
import json

def history(w):
    raw=struct.pack("<II",w[1],w[2])
    count=w[3]&0xffffff
    seen=bool(w[3]>>24)
    log=[]
    for i in range(max(0,count-3),count):
        j=4+4*(i%3)
        mask=w[j+1]|w[j+2]<<32|(w[j+3]&0x7fff)<<64
        missing=[k for k in range(79) if not mask>>k&1]
        if len(missing)+(w[j+3]>>24)!=79:
            raise ValueError("Invalid AFH channel count")
        log.append(dict(switch=i+1,ms=w[j],excluded=missing))
    return dict(ms=w[0],received=seen,features=raw.hex(),peripheral=bool(raw[4]&8) if seen else None,
                classification=bool(raw[4]&16) if seen else None,switches=count,history=log,
                active_channels=79-len(log[-1]["excluded"]) if log else 79)

def read(detail=False):
    fields="ms capacity enabled peer_capable windows sparse updates switches mean candidates channels pending queue_peak drops queued stalls".split()
    with mido.open_input(port(mido.get_input_names())) as rx,mido.open_output(port(mido.get_output_names())) as tx:
        tx.send(mido.Message("sysex",data=PREFIX+[12 if detail else 11]))
        deadline=time.monotonic()+3
        while time.monotonic()<deadline:
            for msg in rx.iter_pending():
                if msg.type=="sysex" and list(msg.data[:3])==[125,80,82 if detail else 81]:
                    if detail:return history(struct.unpack("<16I",bytes(unpack7(msg.data[3:]))))
                    return dict(zip(fields,struct.unpack("<16I",bytes(unpack7(msg.data[3:])))))
            time.sleep(.01)
        raise RuntimeError("No adaptive radio report")
if __name__=="__main__":
    import sys
    print(json.dumps(read("--history" in sys.argv),indent=2))
