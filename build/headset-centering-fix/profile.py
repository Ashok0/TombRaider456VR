from pathlib import Path
import math,json
poses=[];bases={};segment=0
for line in Path('build/headset-centering-fix/session.log').read_text().splitlines():
 if line.startswith('body-input-reset'):segment+=1
 if line.startswith('body-input: '):
  v=list(map(float,line[12:].split(' -> ')[0].split()));a=list(map(float,line.split(' -> ')[1].split(' drop=')[0].split()));p=dict(frame=int(v[0]),time=v[1],base=v[2],body=v[3],walk=v[5],yaw=v[6],rawYaw=float(line.split('orientation-yaw=')[1]),h=v[8:11],f=v[17:20],anchor=a[:2],segment=segment);poses.append(p)
 if line.startswith('body-basis: ') and ' head ' in line:
  v=line.split();bases[int(v[1])]=list(map(float,v[3:]))
t0=poses[0]['time']
for p in poses:p['t']=p['time']-t0;p['basis']=bases.get(p['frame']);p['pitch']=math.degrees(math.asin(min(1,max(-1,p['f'][1]))))
for p,q in zip(poses,poses[1:]):
 if p['base']!=q['base'] or p['segment']!=q['segment']:
  if abs(math.remainder(q['base']-p['base'],math.tau))>.01 or p['segment']!=q['segment']:print('change',q['frame'],round(q['t'],3),'base',round(p['base'],3),'->',round(q['base'],3),'reset',p['segment']!=q['segment'])
for start in range(0,int(poses[-1]['t'])+1,5):
 a=[p for p in poses if start<=p['t']<start+5]
 if not a:continue
 span=lambda key:round(math.degrees(max(p[key] for p in a)-min(p[key] for p in a)),1)
 ranges=[round(max(p['h'][i] for p in a)-min(p['h'][i] for p in a),3) for i in [0,2]]
 print(start,a[0]['frame'],a[-1]['frame'],'base',round(a[0]['base'],2),'pitch',round(min(p['pitch'] for p in a)),round(max(p['pitch'] for p in a)),'head span',ranges,'yawvsright',round(max(abs(math.remainder(p['rawYaw']-math.atan2(p['f'][0],p['f'][2]),math.tau)) for p in a)*180/math.pi,1))
Path('build/headset-centering-fix/poses.json').write_text(json.dumps(poses))
