import json,math
from pathlib import Path
p=Path('build/roomscale-restart')
rows=json.loads(Path('build/labelled-roomscale/poses.json').read_text()); t0=rows[0]['t']; times={r['frame']:r['t']-t0 for r in rows}
out=[list(map(float,l.split())) for l in (p/'tests/labelled.txt').read_text().splitlines() if l[0].isdigit()]
for name,lo,hi in [('turn',20,55),('glance',72,94),('step',130,162)]:
 a=[r for r in out if lo<times[int(r[0])]<hi]
 print(name,'n',len(a),'path',round(sum(math.hypot(b[3]-a[3],b[4]-a[4]) for a,b in zip(a,a[1:])),4),'yaw',round(sum(abs(math.remainder(b[7]-a[7],2*math.pi)) for a,b in zip(a,a[1:]))*180/math.pi,2))
for sec in [20,22,24,26,72,73,74,75,76,130,131,132,133,134]:
 r=min(rows,key=lambda r:abs(r['t']-t0-sec))
 print(sec,*[f'{k}='+str([round(x,3) for x in r[k]]) for k in ['h','l','r','f']])
