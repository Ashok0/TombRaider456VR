from pathlib import Path
import math
def add(a,b):return tuple(x+y for x,y in zip(a,b))
def sub(a,b):return tuple(x-y for x,y in zip(a,b))
def mul(a,s):return tuple(x*s for x in a)
def dot(a,b):return sum(x*y for x,y in zip(a,b))
def norm(a):return math.sqrt(dot(a,a))
def unit(a):return mul(a,1/max(1e-9,norm(a)))
def cross(a,b):return (a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0])
def basis(s):
 h,l,r=s['neck'],s['l'],s['r'];x=unit(sub(r,l));v=sub(h,mul(add(l,r),.5));y=unit(sub(v,mul(x,dot(x,v))));return x,y,cross(x,y)
def rotate(v,a,b):return tuple(sum(b[j][i]*dot(v,a[j]) for j in range(3)) for i in range(3))
def solve(a,b):
 a=[list(r)+[v] for r,v in zip(a,b)]
 for i in range(3):
  j=max(range(i,3),key=lambda j:abs(a[j][i]));a[i],a[j]=a[j],a[i]
  if abs(a[i][i])<1e-10:return None
  a[i]=[x/a[i][i] for x in a[i]]
  for j in range(3):
   if j!=i:
    f=a[j][i];a[j]=[x-f*y for x,y in zip(a[j],a[i])]
 return tuple(a[i][3] for i in range(3))
def poses(path):
 out=[]
 for line in Path(path).read_text().splitlines():
  if not line.startswith('body-input: '):continue
  a=list(map(float,line[12:].split(' -> ')[0].split()));h=tuple(a[8:11]);f=tuple(a[17:20]);n=sub(h,(f[0]*a[7],0,f[2]*a[7]));out.append(dict(frame=int(a[0]),t=a[1],h=h,neck=n,l=tuple(a[11:14]),r=tuple(a[14:17]),yaw=float(line.split('orientation-yaw=')[1]),f=f))
 return out
def fit(samples):
 s=samples[0];base=basis(s);A=[[0.]*3 for i in range(3)];B=[0.]*3;rows=[]
 for q in samples[1:]:
  b=basis(q);cols=[sub(tuple(int(i==j) for i in range(3)),rotate(tuple(int(i==j) for i in range(3)),base,b)) for j in range(3)]
  m=[[cols[j][i] for j in range(3)] for i in range(3)];d=sub(q['neck'],s['neck'])
  for row,target in zip(m,d):
   rows.append((row,target))
   for i in range(3):
    B[i]+=row[i]*target
    for j in range(3):A[i][j]+=row[i]*row[j]
 for i in range(3):A[i][i]+=1e-7
 p=solve(A,B)
 if p is None:return
 rms=math.sqrt(sum((dot(row,p)-v)**2 for row,v in rows)/len(rows));return p,rms
if __name__=='__main__':
 for path,frames in [('build/glance-tail-fix/session.log',[4990,5020,5060,5090,5180,5200,5260,5340]),('build/controller-travel-review/session.log',[5030,5180,5760,5800,5850])]:
  ps=poses(path);print(path)
  for f in frames:
   q=next(x for x in ps if x['frame']==f)
   samples=[x for x in ps if 0<=q['t']-x['t']<=.6]
   print(f,'delta',tuple(round(x,3) for x in sub(q['neck'],samples[0]['neck'])),'fit',fit(samples))
