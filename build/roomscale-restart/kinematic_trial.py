import math
from pathlib import Path

def load(path):
 rows=[]; bases={}
 for l in Path(path).read_text().splitlines():
  if l.startswith('body-input: '):
   v=l[12:].split(' -> ')[0].split();r=dict(frame=int(v[0]),time=float(v[1]),h=list(map(float,v[8:11])),l=list(map(float,v[11:14])),r=list(map(float,v[14:17])))
   rows.append(r)
  if l.startswith('body-basis: '):
   v=l.split();bases.setdefault(int(v[1]),{})[v[2]]=list(map(float,v[3:]))
 for r in rows:
  b=bases[r['frame']];r['feat']=[[b[dev][3*i+j]*(1 if i!=2 else -1) for i in range(3)] for dev in ['head','left','right'] for j in range(3)]+[[r[k][i]-r['h'][i] for i in range(3)] for k in ['l','r']]
 return rows
new=load('tools/labelled_roomscale_pose_capture.log');tail=load('tools/inspection_pose_capture.log');old=load('tools/planted_orientation_pose_capture.log');step=load('tools/reported_sidestep_pose_capture.log');t0=new[0]['time']
sets=[[r for r in new if lo<r['time']-t0<hi] for lo,hi in [(20,55),(72,94)]]+[[r for r in tail if 4900<=r['frame']<=5400],[r for r in old if r['frame']>=1050]]

def solve(a,b):
 a=[x[:]+[y] for x,y in zip(a,b)];n=len(a)
 for i in range(n):
  k=max(range(i,n),key=lambda k:abs(a[k][i]));a[i],a[k]=a[k],a[i];v=a[i][i];a[i]=[x/v for x in a[i]]
  for j in range(n):
   if i==j:continue
   v=a[j][i];a[j]=[x-v*y for x,y in zip(a[j],a[i])]
 return [r[-1] for r in a]
for ridge in [.001,.01,.1,1,10]:
 m=[[ridge*(i==j) for i in range(11)] for j in range(11)];v=[0.]*11
 for seq in sets:
  a=seq[:len(seq)//2]
  for axis in [0,2]:
   xs=[[r['feat'][i][axis] for i in range(11)] for r in a];ys=[-r['h'][axis] for r in a];mx=[sum(x[i] for x in xs)/len(xs) for i in range(11)];my=sum(ys)/len(ys)
   for x,y in zip(xs,ys):
    x=[a-b for a,b in zip(x,mx)];y-=my
    for i in range(11):
     v[i]+=x[i]*y
     for j in range(11):m[i][j]+=x[i]*x[j]
 c=solve(m,v);print('ridge',ridge,'coeff',[round(x,3) for x in c])
 def pos(r):return [r['h'][j]+sum(c[i]*r['feat'][i][j] for i in range(11)) for j in [0,2]]
 for k,seq in enumerate(sets):
  pts=[pos(r) for r in seq[len(seq)//2:]];print(k,'validation range',[round(max(p[i] for p in pts)-min(p[i] for p in pts),3) for i in range(2)])
 a=pos(next(r for r in step if r['frame']==6330));b=pos(next(r for r in step if r['frame']==6420));print('step delta',[round(y-x,3) for x,y in zip(a,b)])
