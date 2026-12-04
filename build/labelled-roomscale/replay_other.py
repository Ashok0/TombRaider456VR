import sys,math
import model,simulate
from pathlib import Path
path=Path(sys.argv[1]);rows=[];bases={}
for l in path.read_text().splitlines():
 if l.startswith('body-input: '):
  a=l.split();v=list(map(float,a[1:21]));tail=list(map(float,a[22:27]));rows.append(dict(frame=int(v[0]),t=v[1],base=v[2],body=v[3],tracked=v[4],walking=v[5],yaw=v[6],neck=v[7],h=v[8:11],l=v[11:14],r=v[14:17],f=v[17:20],anchor=tail[:2],held=tail[2],turn=tail[3],move=tail[4]))
 if l.startswith('body-basis: '):
  a=l.split();bases.setdefault(int(a[1]),{})[a[2]]=[list(map(float,a[3+i*3:6+i*3])) for i in range(3)]
rows=[q for q in rows if q['frame'] in bases]
for m in [model,simulate]:m.rows=rows;m.bases=bases;m.ts=[q['t'] for q in rows];m.t0=rows[0]['t']
out=simulate.simulate();lo=int(sys.argv[2]);hi=int(sys.argv[3]);a=[o for q,o in zip(rows,out) if lo<=q['frame']<=hi]
print(path,'frames',lo,hi,'travel',sum(o[3] for o in a),'turn',sum(o[4] for o in a)*180/math.pi,'delta',model.sub(a[-1][1],a[0][1]),flush=True)
