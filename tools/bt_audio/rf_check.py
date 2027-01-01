"""Log each completed RF window with local packet counters during playback."""
from measure import PREFIX,unpack7,port,mido,struct,time,decode
from fm1log import STACKS
import soak,adaptive,json,sys

def get(tx,rx,cmd):
    tx.send(mido.Message("sysex",data=PREFIX+[cmd]))
    end=time.monotonic()+2
    while time.monotonic()<end:
        for msg in rx.iter_pending():
            if msg.type=="sysex" and list(msg.data[:3])==[125,80,70+cmd]:
                return bytes(unpack7(msg.data[3:]))
        time.sleep(.012)
    raise RuntimeError("Timeout reading radio status")

def sample(tx,rx):
    read=lambda cmd:struct.unpack("<16I",get(tx,rx,cmd))
    rec=soak.report(get(tx,rx,8))
    a=read(11)
    rec.update(windows=a[4],sparse=a[5],updates=a[6],pending=a[11],stalls=a[15],
               peer=adaptive.history(read(12)),gap_ms=read(10)[6],late_count=read(9)[1])
    if a[4]:
        pages=[read(i) for i in range(13,20)]
        if all(p[:3]==pages[0][:3] for p in pages):
            rec.update(window=pages[0][0],window_end=pages[0][1],window_stalls=pages[0][2],
                       deferred=pages[-1][3],rf=[v for p in pages for v in p[4:]][:79])
    return rec

if __name__=="__main__":
    with open(sys.argv[1],"x") as file,mido.open_input(port(mido.get_input_names())) as rx,mido.open_output(port(mido.get_output_names())) as tx:
        start=time.monotonic()
        while True:
            try:
                s=sample(tx,rx)
                print(json.dumps(s),file=file,flush=True)
                print(s["playing_seconds"],s["mean_render_pct"],s["windows"],s["stalls"],s["queue_losses"],s["peer"]["active_channels"],flush=True)
            except RuntimeError as e:print(e,flush=True)
            if time.monotonic()-start>=int(sys.argv[2]):break
            time.sleep(8)
