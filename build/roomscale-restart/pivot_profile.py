from orientation_profile import *
def dot(a,b):return sum(x*y for x,y in zip(a,b))
def mv(a,v):return [dot(a[3*i:3*i+3],v) for i in range(3)]
def solve(a,b):
 a=[r[:]+[v] for r,v in zip(a,b)]
 for i in range(3):
  k=max(range(i,3),key=lambda k:abs(a[k][i]));a[i],a[k]=a[k],a[i];d=a[i][i]
  a[i]=[v/d for v in a[i]]
  for j in range(3):
   if i!=j:
    d=a[j][i];a[j]=[x-d*y for x,y in zip(a[j],a[i])]
 return [r[3] for r in a]
def pivot(p,q):
 rotations=[];aa=[[0.]*3 for _ in range(3)];bb=[0.]*3
 for key,dev in [('h','head'),('l','left'),('r','right')]:
  R=rot(p['b'][dev],q['b'][dev]);R=[v*(-1 if (i//3==2)!=(i%3==2) else 1) for i,v in enumerate(R)]
  a=[float(i//3==i%3)-v for i,v in enumerate(R)];b=diff(diff(q[key],p['h']),mv(R,diff(p[key],p['h'])))
  for i in range(3):
   bb[i]+=sum(a[3*k+i]*b[k] for k in range(3))
   for j in range(3):aa[i][j]+=sum(a[3*k+i]*a[3*k+j] for k in range(3))
  rotations.append((a,b))
 for i in range(3):aa[i][i]+=.000001
 c=solve(aa,bb);raw=c[:];rad=math.hypot(c[0],c[2]);c[1]=max(-2.2,min(.15,c[1]));k=min(1,.8/max(rad,.00001));c[0]*=k;c[2]*=k
 error=math.sqrt(sum(norm(diff(mv(a,c),b))**2 for a,b in rotations)/3)
 d=math.hypot(q['h'][0]-p['h'][0],q['h'][2]-p['h'][2]);return error,d,raw
if __name__=='__main__':
 for path,lo,hi,seconds in [('labelled_roomscale_pose_capture.log',20,55,True),('labelled_roomscale_pose_capture.log',72,94,True),('labelled_roomscale_pose_capture.log',130,162,True),('inspection_pose_capture.log',4900,5400,False),('planted_orientation_pose_capture.log',1050,2415,False),('reported_sidestep_pose_capture.log',6330,6420,False)]:
  rows=read('tools/'+path);ts=[r['t'] for r in rows];t0=ts[0];values=[]
  for q in rows:
   if not lo<=(q['t']-t0 if seconds else q['id'])<=hi:continue
   p=rows[bisect.bisect_left(ts,q['t']-.3)];error,d,c=pivot(p,q)
   if d>.015:values.append([error,error/d,c[1],math.hypot(c[0],c[2])])
  print(path,lo,len(values))
  for i,name in enumerate(['error','relative','height','radius']):
   v=sorted(r[i] for r in values);print(name,[round(v[int((len(v)-1)*a)],4) for a in [.1,.5,.9]])
