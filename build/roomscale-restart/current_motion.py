from pathlib import Path
import subprocess,math,sys
sys.path.insert(0,'build/roomscale-restart');from orientation_profile import read,diff,norm
exe='build/roomscale-restart/checks/replay-456.exe'
def flat(a):return [a[0],a[2]]
def cos(a,b):return sum(x*y for x,y in zip(a,b))/max(1e-9,norm(a)*norm(b))
for name,lo,hi,seconds in [('labelled_roomscale_pose_capture',20,55,True),('labelled_roomscale_pose_capture',130,162,True),('inspection_pose_capture',4900,5400,False),('planted_orientation_pose_capture',1050,2415,False),('reported_sidestep_pose_capture',6330,6420,False)]:
 path=Path('tools/'+name+'.log');src=read(path);rmap={r['id']:(a,r) for a,r in zip(src,src[1:])};t0=src[0]['t'];
 rows=[list(map(float,l.split())) for l in subprocess.run([exe,str(path)],capture_output=True,text=True,check=True).stdout.splitlines() if l[:1].isdigit()];vals=[]
 for old,r in zip(rows,rows[1:]):
  if r[8]!=3 or int(r[0]) not in rmap:continue
  p,q=rmap[int(r[0])]
  if not lo<=(q['t']-t0 if seconds else q['id'])<=hi:continue
  dh,dl,dr=[flat(diff(q[k],p[k])) for k in ['h','l','r']];dm=[(x+y)/2 for x,y in zip(dl,dr)];v=flat(diff(q['h'],p['h']));dt=q['t']-p['t'];body=[r[3]-old[3],r[4]-old[4]]
  vals.append([min(cos(dh,dl),cos(dh,dr)),cos(v,body),norm(v)/max(.001,dt),r[10],r[11]])
 print(name,lo,len(vals))
 for i,label in enumerate(['common cosine','output cosine','headspeed','windowtravel','age']):
  a=sorted(r[i] for r in vals)
  if a:print(label,[round(a[int((len(a)-1)*q)],3) for q in [.1,.5,.9]])
