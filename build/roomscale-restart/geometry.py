import math,json,bisect
from pathlib import Path
ROOT=Path(__file__).resolve().parent
rows=json.loads((ROOT.parent/'labelled-roomscale/poses.json').read_text());ts=[r['t'] for r in rows];t0=ts[0]
def add(a,b):return [x+y for x,y in zip(a,b)]
def sub(a,b):return [x-y for x,y in zip(a,b)]
def mul(a,s):return [x*s for x in a]
def dot(a,b):return sum(x*y for x,y in zip(a,b))
def length(a):return math.sqrt(dot(a,a))
def unit(a):return mul(a,1/max(length(a),1e-9))
def cross(a,b):return [a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]
def flat(a):return [a[0],0,a[2]]
def mean(a):return [sum(v[i] for v in a)/len(a) for i in range(3)]
def pts(q):return [sub(q['h'],mul(q['f'],q['neck'])),q['l'],q['r']]
def frame(p):
 x=unit(sub(p[2],p[1]));d=sub(p[0],mul(add(p[1],p[2]),.5));y=unit(sub(d,mul(x,dot(d,x))));return [x,y,cross(x,y)]
def carry(v,a,b):return [sum(b[k][j]*dot(v,a[k]) for k in range(3)) for j in range(3)]
def fit(p,q,point):
 a,b=frame(p),frame(q);c,d=mean(p),mean(q)
 pred=add(d,carry(sub(point,c),a,b));error=math.sqrt(sum(length(sub(add(d,carry(sub(p[i],c),a,b)),q[i]))**2 for i in range(3))/3)
 return pred,error
if __name__=='__main__':
 for lo,hi,label in [(20,55,'turn'),(72,94,'glance'),(130,162,'step')]:
  a=[r for r in rows if lo<r['t']-t0<hi];ref=pts(a[0]);out=[]
  for r in a:
   p=pts(r);root=add(ref[0],[0,-.8,0]);pred,error=fit(ref,p,root);out.append((sub(pred,root),error,sub(p[0],ref[0])))
  for i in [0,2]:
   vals=[o[0][i] for o in out];print(label,'axis',i,'root-range',min(vals),max(vals),'neck range',min(o[2][i] for o in out),max(o[2][i] for o in out))
  errs=sorted(o[1] for o in out);print('rigidity median/p90',errs[len(errs)//2],errs[int(len(errs)*.9)])
