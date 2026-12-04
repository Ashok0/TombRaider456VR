from pathlib import Path
import math,bisect

def read(path):
 rows=[];b={}
 for line in Path(path).read_text().splitlines():
  a=line.split()
  if line.startswith('body-input: '):
   f=list(map(float,a[1:21]));rows.append(dict(id=int(f[0]),t=f[1],h=f[8:11],l=f[11:14],r=f[14:17]))
  if line.startswith('body-basis: '):b.setdefault(int(a[1]),{})[a[2]]=list(map(float,a[3:]))
 for r in rows:r['b']=b[r['id']]
 return rows

def rot(a,b):return [sum(b[3*i+k]*a[3*j+k] for k in range(3)) for i in range(3) for j in range(3)]
def norm(v):return math.sqrt(sum(x*x for x in v))
def diff(a,b):return [x-y for x,y in zip(a,b)]
def tilt(m):return [(m[7]-m[5])/2,(m[2]-m[6])/2,(m[3]-m[1])/2]
def stats(path,lo,hi,seconds=False):
 rows=read(path);ts=[r['t'] for r in rows];t0=ts[0];vals=[]
 for q in rows:
  if not lo<=(q['t']-t0 if seconds else q['id'])<=hi:continue
  p=rows[bisect.bisect_left(ts,q['t']-.3)];h=diff(q['h'],p['h']);d=math.hypot(h[0],h[2])
  if d<.015:continue
  rr=[rot(p['b'][k],q['b'][k]) for k in ['head','left','right']];vs=[tilt(r) for r in rr];tilts=[math.hypot(v[0],v[2]) for v in vs];error=max(norm(diff(rr[0],r)) for r in rr[1:]);tilterr=max(math.hypot(v[0]-vs[0][0],v[2]-vs[0][2]) for v in vs[1:]);vals.append([d,error,tilterr,max(tilts),abs(vs[0][1]),error/max(.001,norm(vs[0])),tilterr/max(.001,tilts[0])])
 print(Path(path).name,lo,hi,'n',len(vals))
 for i,label in enumerate(['d','rot-error','tilt-error','tilt','headyaw','rel-rot-error','rel-tilt-error']):
  a=sorted(r[i] for r in vals);print(label,[round(a[int((len(a)-1)*p)],5) for p in [.1,.5,.9]])
if __name__=='__main__':
 for lo,hi in [(20,55),(72,94),(130,162)]:stats('tools/labelled_roomscale_pose_capture.log',lo,hi,True)
 stats('tools/inspection_pose_capture.log',4900,5400)
 stats('tools/planted_orientation_pose_capture.log',1050,2415)
 stats('tools/reported_sidestep_pose_capture.log',6330,6420)
