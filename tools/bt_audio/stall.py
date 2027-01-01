"""Read cumulative sender-side radio observations. No playback commands."""
from measure import PREFIX,unpack7,port,mido,struct,time
import json

def read():
    fields="ms stalls kicks reconnects flow0 repeated peak_ms at_ms queued good bad busy peak_flow0 peak_repeated drops song".split()
    with mido.open_input(port(mido.get_input_names())) as rx,mido.open_output(port(mido.get_output_names())) as tx:
        tx.send(mido.Message("sysex",data=PREFIX+[10]))
        deadline=time.monotonic()+3
        while time.monotonic()<deadline:
            for msg in rx.iter_pending():
                if msg.type=="sysex" and list(msg.data[:3])==[125,80,80]:
                    return dict(zip(fields,struct.unpack("<16I",bytes(unpack7(msg.data[3:])))))
            time.sleep(.01)
        raise RuntimeError("No stall report")
if __name__=="__main__":
    print(json.dumps(read(),indent=2))
