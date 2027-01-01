"""Read Phase 3b timing events. Times are ms after boot. TX means a local buffer submission."""
from measure import PREFIX,unpack7,port,mido,struct,time
import json

TASKS=("main","input/control","draw","LCD","object store","speaker settings","SBC","radio poll")

def report(data):
    w=struct.unpack("<16I",data)
    res=dict(uptime_ms=w[0])
    for i,label in enumerate(("render_late_us","pcm_gap_ms","tx_gap_ms")):
        count,last,peak,when,context=w[1+5*i:6+5*i]
        song=context>>16
        task=context&255
        res[label]=dict(count=count,last_ms=last,peak=peak,peak_ms=when,
            peak_task=TASKS[task] if task<len(TASKS) else task,
            peak_queue=(context>>8)&255,peak_genre_index=song//10,peak_piece=song%10+1) if count else dict(count=0)
    return res

def read():
    with mido.open_input(port(mido.get_input_names())) as rx,mido.open_output(port(mido.get_output_names())) as tx:
        tx.send(mido.Message("sysex",data=PREFIX+[9]))
        deadline=time.monotonic()+3
        while time.monotonic()<deadline:
            for msg in rx.iter_pending():
                if msg.type=="sysex" and list(msg.data[:3])==[125,80,79]:
                    return report(bytes(unpack7(msg.data[3:])))
            time.sleep(.01)
        raise RuntimeError("No Phase 3b timing record reply")
if __name__=="__main__":
    print(json.dumps(read(),indent=2))
