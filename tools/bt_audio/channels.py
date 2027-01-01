"""Return the last 10-second interval containing a stall, or the latest clean window before one."""
from measure import PREFIX,unpack7,port,mido,struct,time
import json

def read():
    with mido.open_input(port(mido.get_input_names())) as rx,mido.open_output(port(mido.get_output_names())) as tx:
        for attempt in range(3):
            data=[]
            for page in range(7):
                tx.send(mido.Message("sysex",data=PREFIX+[13+page]))
                deadline=time.monotonic()+2
                w=None
                while time.monotonic()<deadline and not w:
                    for msg in rx.iter_pending():
                        if msg.type=="sysex" and list(msg.data[:3])==[125,80,83+page]:
                            w=struct.unpack("<16I",bytes(unpack7(msg.data[3:])))
                            break
                    if not w:time.sleep(.01)
                if not w:raise RuntimeError("No RF window reply")
                if not page:stamp=w[:3]
                if stamp!=w[:3]:break
                data.extend(w[4:])
            if len(data)==84:
                return dict(window=stamp[0],end_ms=stamp[1],stalls=stamp[2],deferred=w[3],
                    channels=[[i,x&65535,x>>16&255,x>>24&15,x>>28] for i,x in enumerate(data[:79])])
        raise RuntimeError("RF window changed during read")

if __name__=="__main__":
    r=read()
    print("RF index, good, errors, good during stall, errors during stall")
    print(json.dumps(r))
