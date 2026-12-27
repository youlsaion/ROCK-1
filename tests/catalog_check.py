# SPDX-License-Identifier: GPL-3.0-only
"""Usage: python tests/catalog_check.py <catalog_export.cjs output folder>. Requires mido."""
import sys, json, math, itertools
from collections import Counter
from pathlib import Path
import mido

root=Path(sys.argv[1])
report=[]
patterns=[]
for id in [*range(220),'jam']:
    s=json.loads((root/f'{id}.json').read_text())
    mid=mido.MidiFile(root/f'{id}.mid')
    assert (mid.type,mid.ticks_per_beat)==(1,96)
    events=Counter()
    chord=[]; markers=[]; programs={}; names={}
    for track in mid.tracks:
        tick=0
        for e in track:
            tick+=e.time
            if e.type=='set_tempo': assert e.tempo==round(60000000/s['bpm'])
            if e.type=='time_signature': assert f'{e.numerator}/{e.denominator}'==s['meter']
            if e.type=='program_change': programs[e.channel]=e.program
            if e.type=='text': chord.append((tick,e.text))
            if e.type=='marker': markers.append((tick,e.text))
            if e.type in ('note_on','note_off'):
                names[e.channel]=track.name
                events[tick,e.channel,e.note,e.velocity]+=1
        assert track[-1].type=='end_of_track' and tick==s['length']
    assert {'set_tempo','time_signature'} <= {e.type for e in mid.tracks[0]}
    assert chord==[(c['at'],c['name']) for c in s['changes']]
    assert markers==[((c['bar']-1)*384,c['part']) for c in s['sections']]
    for ch,name in names.items():
        assert {9:'Drums',0:'Keys',1:'VOX',2:'Bass',4:'JAM VOX',5:'JAM Keys',6:'JAM Bass'}[ch]==name
        if ch!=9: assert programs[ch]=={0:0,1:53,2:33,4:53,5:0,6:33}[ch]
    for n in s['notes']:
        events[n['start'],n['ch'],n['key'],n['vel']]-=1
        events[n['end'],n['ch'],n['key'],0]-=1
    assert not any(events.values())
    if id=='jam':continue
    stat=(root/f'{id}.csv').open().readline().split(',')
    _,title,bpm,frames,peak,clip,hot,gap,tail,power,t,meter=stat
    def line(ch):return [n['key'] for n in s['notes'] if n['ch']==ch]
    def repeat(keys):return max(len(list(g)) for k,g in itertools.groupby(keys))
    bass=line(2);vox=line(1)
    boundaries=[a for a,_ in markers[1:]]
    short=sum(n['ch']!=9 and n['end']-n['start']<3 and n['end'] in boundaries for n in s['notes'])
    assert markers[-1][1]=='Outro' and s['changes'][-1]['name']
    pattern={(n['ch'],n['start']//24) for n in s['notes'] if n['ch']!=1 and 1536<=n['start']<6144}
    patterns.append(pattern)
    assert int(clip)==0 and int(gap)<2*44100 and short==0
    assert min(bass)>=24 and max(bass)<=83
    assert all(n['end']-n['start']>=3 for n in s['notes'] if n['ch']==0)
    assert {0,1,2,9} <= names.keys()
    report.append(dict(id=id,title=title,sec=int(frames)/44100,db=10*math.log10(float(power)/8388608**2),peak=int(peak)/8388608,clip=int(clip),gap=int(gap)/44100,bmin=min(bass),bmax=max(bass),bass=repeat(bass),vox=repeat(vox),cut=short))
print('MIDI passed',len(report),'+ JAM, hours',sum(x['sec'] for x in report)/3600)
for k in list(report[0])[3:]:
    r=sorted(report,key=lambda x:x[k])
    print(k,round(r[0][k],4),round(r[-1][k],4),[x['id'] for x in r[-4:]])
pairs=[(len(a&b)/len(a|b),i,j) for i,a in enumerate(patterns) for j,b in enumerate(patterns[:i])]
print('closest',sorted(pairs,reverse=True)[:4])
(root.parent/'report.json').write_text(json.dumps(report,indent=2))
