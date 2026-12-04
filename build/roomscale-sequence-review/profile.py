from pathlib import Path
import math,json
lines=Path('build/roomscale-sequence-review/session.log').read_text().splitlines();poses=[];est={}
for l in lines:
 if l.startswith('body-input: '):
  a=l[12:].split(' -> ');v=list(map(float,a[0].split()));p=dict(frame=int(v[0]),time=v[1],base=v[2],body=v[3],tracked=v[4],walking=v[5],yaw=v[6],h=v[8:11],left=v[11:14],right=v[14:17],f=v[17:20]);r=a[1].split();p.update(anchor=[float(r[0]),float(r[1])],held=int(r[2]),turn=int(r[3]),move=int(r[4]));p['rawYaw']=float(l.split('orientation-yaw=')[1]);poses.append(p)
 if l.startswith('body-estimate: '):
  a=l.split();frame=int(a[1]);est[frame]={s.split('=')[0]:s.split('=')[1] for s in a[2:]}
t0=poses[0]['time'];print('duration',poses[-1]['time']-t0)
for start in range(0,int(poses[-1]["time"]-t0)+1,5):
 a=[p for p in poses if start<=p['time']-t0<start+5]
 if not a:continue
 rawturn=sum(abs(math.remainder(q['rawYaw']-p['rawYaw'],math.tau)) for p,q in zip(a,a[1:]));bodyturn=sum(abs(math.remainder(q['body']-p['body'],math.tau)) for p,q in zip(a,a[1:]));path=sum(math.dist(q['anchor'],p['anchor']) for p,q in zip(a,a[1:]));xr=max(p['h'][0] for p in a)-min(p['h'][0] for p in a);zr=max(p['h'][2] for p in a)-min(p['h'][2] for p in a);offset=max(math.hypot(p['h'][0]-p['anchor'][0],p['h'][2]-p['anchor'][1]) for p in a);modes={str(i):sum(est.get(p['frame'],{}).get('mode')==str(i) for p in a) for i in range(4)}
 print(f'{start:3} {a[0]["frame"]:4}-{a[-1]["frame"]:4} headyaw {math.degrees(rawturn):5.0f} bodyyaw {math.degrees(bodyturn):5.0f} Hrange {xr:.2f},{zr:.2f} Bpath {path:.2f} offset {offset:.2f} analog {sum(p["walking"] for p in a):.0f} modes {modes}')
Path('build/roomscale-sequence-review/poses.json').write_text(json.dumps(poses));Path('build/roomscale-sequence-review/estimates.json').write_text(json.dumps(est))
