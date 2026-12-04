from model import *
import random

def features(p,q):
 h=flat(sub(q['h'],p['h']));l=flat(sub(q['l'],p['l']));r=flat(sub(q['r'],p['r']));m=scale(add(l,r),.5);d=length(h);md=length(m);den=max(.01,d,md)
 a,b=sub(p['r'],p['l']),sub(q['r'],q['l']);dy=angle(math.atan2(b[0],b[2])-math.atan2(a[0],a[2]));aa,bb=axes(p),axes(q)
 angles=[];tilts=[]
 for dev in ['head','left','right']:
  br=rot(bases[p['frame']][dev],bases[q['frame']][dev]);angles.append(math.atan2(br[2][0]-br[0][2],br[0][0]+br[2][2]));tilts.append([(br[2][1]-br[1][2])*.5,0,(br[1][0]-br[0][1])*.5])
 pred=add(flat(mid(q)),yaw(flat(sub(p['h'],mid(p))),dy));error=length(sub(pred,flat(q['h'])))
 f=[d,md,md/den,d/den,length(sub(m,h))/den,length(sub(l,r))/den,dot(norm(h),norm(m)),abs(dy),error/den,
  max(length(sub(sub(q[k],p[k]),sub(q['h'],p['h']))) for k in ['l','r'])/den,
  abs(length(a)-length(b)),length(sub(norm(a),norm(b))),abs(q['h'][1]-p['h'][1])/den,
  length(sub(flat(carry([0,-.6,0],aa,bb)),[0,0,0]))/den]
 f += [abs(v) for v in angles]+[length(v) for v in tilts]+[abs(angles[0]-angles[1]),abs(angles[0]-angles[2]),abs(angles[1]-angles[2])]
 f += [length(add(h,flat(carry([0,-depth,0],aa,bb))))/den for depth in [.3,.6,.9]]
 return f

def build():
 data=[];allx=[]
 for j,q in enumerate(rows):
  x=[]
  for age in [.12,.3,.6]:x+=features(rows[bisect.bisect_left(ts,q['t']-age)],q)
  allx.append(x)
  t=q['t']-t0;label=0 if 20<t<55 else 1 if 72<t<115 else 2 if 130<t<162 else -1
  if label<0 or max(x[0],x[1],x[26],x[27])<.015:continue
  train=t<35 if label==0 else t<90 if label==1 else t<145
  data.append((x,label,train,q['frame']))
 (root/'features.json').write_text(json.dumps([data,allx]));return data,allx

def tree(data,rng,depth=0):
 counts=[sum(v[1]==i for v in data) for i in range(3)];total=len(data)
 if depth>=6 or max(counts)==total or total<30:return [counts]
 best=None
 for feat in rng.sample(range(len(data[0][0])),12):
  vals=sorted(set(v[0][feat] for v in data));cuts=[vals[int((len(vals)-1)*a/12)] for a in range(1,12)]
  for cut in cuts:
   left=[0,0,0];right=counts[:]
   for x,y,_,_ in data:
    if x[feat]<=cut:left[y]+=1;right[y]-=1
   n=sum(left);m=total-n
   if min(n,m)<10:continue
   cost=sum(nc*(1-nc/n) for nc in left)+sum(nc*(1-nc/m) for nc in right)
   if best is None or cost<best[0]:best=(cost,feat,cut)
 if best is None:return [counts]
 _,feat,cut=best
 return [feat,cut,tree([v for v in data if v[0][feat]<=cut],rng,depth+1),tree([v for v in data if v[0][feat]>cut],rng,depth+1)]
def leaf(t,x):
 while len(t)>1:t=t[2] if x[t[0]]<=t[1] else t[3]
 return t[0]
def classify(forest,x):
 sums=[0.,0.,0.]
 for t in forest:
  a=leaf(t,x);n=sum(a)
  for i in range(3):sums[i]+=a[i]/n
 return max(range(3),key=lambda i:sums[i]),[v/len(forest) for v in sums]
if __name__=='__main__':
 data,allx=json.loads((root/'features.json').read_text()) if (root/'features.json').exists() else build()
 rng=random.Random(20261129);train=[v for v in data if v[2]];forest=[]
 for i in range(15):
  forest.append(tree(rng.choices(train,k=len(train)),rng));print('tree',i,flush=True)
 for split in [True,False]:
  matrix=[[0]*3 for i in range(3)]
  for x,y,tr,frame in data:
   if tr==split:matrix[y][classify(forest,x)[0]]+=1
  print('train' if split else 'HELD OUT',matrix,flush=True)
 (root/'forest.json').write_text(json.dumps(forest));(root/'classifications.json').write_text(json.dumps([classify(forest,x) for x in allx]))
