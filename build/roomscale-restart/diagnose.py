import json,math
from pathlib import Path
rows=json.loads(Path('build/labelled-roomscale/poses.json').read_text());t0=rows[0]['t'];times={r['frame']:r['t']-t0 for r in rows}
a=[list(map(float,l.split())) for l in Path('build/roomscale-restart/tests/diagnose.txt').read_text().splitlines() if l[0].isdigit()]
for name,lo,hi in [('turn',20,55),('glance',72,94),('step',130,162)]:
 b=[r for r in a if lo<times[int(r[0])]<hi and r[13]>.025]
 print(name,len(b))
 for col,label in [(1,'error'),(2,'angle'),(3,'yaw'),(4,'neck'),(5,'depth'),(6,'residual'),(13,'head')]:
  v=sorted(r[col] for r in b);print(label,[round(v[int((len(v)-1)*q)],3) for q in [.1,.5,.9]])
 print('explained',sum(r[6]<.015+r[4]*.2 for r in b))
for sec in [73.6,73.7,73.8,74,74.4,75,131,132,133]:
 r=min(a,key=lambda r:abs(times[int(r[0])]-sec));print(sec,[round(x,4) for x in r])
