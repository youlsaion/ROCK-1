import re,sys,itertools
from pathlib import Path
path=Path(sys.argv[1])
if not path.resolve().is_relative_to(Path("build").resolve()): raise SystemExit("Temporary tree required")
s=path.read_text()
fonts=re.findall(r'(FONT_\w+)_DATA\[',s)
assert len(fonts)==5
for font in fonts:
 def arr(k):
  return re.search(font+'_'+k+r'\[\d+\] = \{([^}]+)\}',s)
 def vals(k):
  return [int(x,0) for x in arr(k)[1].split(',') if x.strip()]
 h=int(re.search(font+r' = \{ (\d+)',s)[1])
 data=vals('DATA')
 out=[]
 offsets=[]
 for off,w in zip(vals('OFF'),vals('BW')):
  offsets.append(len(out))
  pixels=[(data[off+y*((w+1)//2)+x//2]>>(4*(1-x%2)))&15 for y in range(h) for x in range(w)]
  codes=[]
  for a,g in itertools.groupby(pixels):
   n=len(list(g))
   if a in (0,15):
    while n:
     length=min(16,n)
     codes.extend((a,length-1))
     n-=length
   else: codes.extend([a]*n)
  rebuilt=[]
  it=iter(codes)
  for a in it:
   rebuilt.extend([a]*(next(it)+1 if a in (0,15) else 1))
  assert rebuilt==pixels
  codes.append(0)
  out.extend(x*16+y for x,y in zip(codes[::2],codes[1::2]))
 assert len(out)<65536 and len(offsets)==95
 for k,v in [('DATA',out),('OFF',offsets)]:
  s=s.replace(arr(k)[0],font+'_'+k+'['+str(len(v))+'] = {'+','.join(map(str,v))+'}')
 print(font,len(data),len(out))
path.write_text(s)
