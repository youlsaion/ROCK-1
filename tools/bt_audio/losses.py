"""Read the volatile Bluetooth PCM loss snapshots without changing playback."""
from measure import PREFIX,unpack7,port,mido,struct,time
import json

TASKS=("main","input/control","draw","LCD","object store","speaker settings","SBC","radio poll")

def report(data):
    words=struct.unpack("<16I",data)
    n=words[0]
    result=[]
    for i in ([0] if n else [])+list(range(max(1,n-4),n)):
        slot=0 if i==0 else 1+(i-1)%4
        t,ctx,gap=words[1+3*slot:4+3*slot]
        task=ctx&255
        result.append(dict(block=i+1,uptime_ms=t,task=TASKS[task] if task<len(TASKS) else task,
                           object_id=(ctx>>8)&255 if task==4 else None,
                           view=(ctx>>16)&255,playing=bool(ctx&(1<<24)),depth=ctx>>25,
                           since_last_drain_ms=gap))
    return dict(dropped_since_boot=n,events=result)

def read():
    with mido.open_input(port(mido.get_input_names())) as rx,mido.open_output(port(mido.get_output_names())) as tx:
        tx.send(mido.Message("sysex",data=PREFIX+[7]))
        deadline=time.monotonic()+3
        while time.monotonic()<deadline:
            for msg in rx.iter_pending():
                if msg.type=="sysex" and list(msg.data[:3])==[125,80,77]:
                    return report(bytes(unpack7(msg.data[3:])))
            time.sleep(.01)
        raise RuntimeError("No Phase 2b loss record reply")
if __name__=="__main__":
    print(json.dumps(read(),indent=2))
