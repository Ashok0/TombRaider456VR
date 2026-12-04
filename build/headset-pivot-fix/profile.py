from pathlib import Path
import math,json
poses=[];byframe={}
for l in Path('build/headset-pivot-fix/session.log').read_text().splitlines():
 if l.startswith('body-input: '):
  v=list(map(float,l[12:].split(' -> ')[0].split()));p=dict(frame=int(v[0]),time=v[1],base=v[2],body=v[3],walking=v[5],yaw=float(l.split('orientation-yaw=')[1]),h=v[8:11],f=v[17:20]);poses.append(p);byframe[p['frame']]=p
 elif l.startswith('body-basis: ') and ' head ' in l:
  a=l.split();p=byframe.get(int(a[1]));
  if p is not None:p['up']=[float(a[4]),float(a[7]),-float(a[10])]
t0=poses[0]['time']
for p in poses:
 p['t']=p['time']-t0;p['pivot']=[p['h'][i]-.15*p['f'][i]-.08*p.get('up',[0,1,0])[i] for i in range(3)]
for start in range(0,int(poses[-1]['t'])+1,5):
 a=[p for p in poses if start<=p['t']<start+5]
 if not a:continue
 spans=lambda key:[round(max(p[key][i] for p in a)-min(p[key][i] for p in a),3) for i in [0,2]]
 turn=sum(abs(math.remainder(q['yaw']-p['yaw'],math.tau)) for p,q in zip(a,a[1:]));pitch=[math.degrees(math.asin(min(1,max(-1,p['f'][1])))) for p in a]
 print(start,a[0]['frame'],a[-1]['frame'],'yaw',round(math.degrees(turn)),'pitch',round(min(pitch)),round(max(pitch)),'h',spans('h'),'pivot',spans('pivot'),'stick',sum(p['walking'] for p in a))
Path('build/headset-pivot-fix/poses.json').write_text(json.dumps(poses))
