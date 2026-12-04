import sys,math,json,bisect,random
sys.path.insert(0,str(__import__('pathlib').Path(__file__).resolve().parent.parent/'labelled-roomscale'))
import learn as prior
from profile import *
ROOT=Path(__file__).resolve().parent

def load(path):
 rs=[];bs={}
 for l in Path(path).read_text().splitlines():
  a=l.split()
  if l.startswith('body-input: '):
   v=list(map(float,a[1:21]));rs.append(dict(frame=int(v[0]),t=v[1],base=v[2],body=v[3],tracked=v[4],walking=v[5],yaw=v[6],neck=v[7],h=v[8:11],l=v[11:14],r=v[14:17],f=v[17:20]))
  if l.startswith('body-basis: '):bs.setdefault(int(a[1]),{})[a[2]]=[list(map(float,a[3+i*3:6+i*3])) for i in range(3)]
 return [r for r in rs if r['frame'] in bs],bs

def vectors(rs,bs):
 prior.bases=bs;times=[r['t'] for r in rs];out=[]
 for q in rs:
  x=[]
  for age in [.12,.3,.6]:
   p=rs[bisect.bisect_left(times,q['t']-age)];x+=prior.features(p,q)
   pp=dict(p);qq=dict(q);pp['h']=sub(p['h'],scale(p['f'],p['neck']));qq['h']=sub(q['h'],scale(q['f'],q['neck']))
   h=sub(qq['h'],pp['h']);l=sub(q['l'],p['l']);r=sub(q['r'],p['r']);d=max(.01,length(flat(h)),length(flat(scale(add(l,r),.5))))
   x += [length(sub(h,l))/d,length(sub(h,r))/d,length(flat(h))/d]
  hm=sub(q['h'],mid(q));pair=sub(q['r'],q['l']);span=max(.12,length(pair))
  x += [hm[1]/span,length(flat(hm))/span,abs(pair[1])/span]
  out.append(x)
 return out

def build():
 specs=[('tools/labelled_roomscale_pose_capture.log','new'),('tools/planted_orientation_pose_capture.log','old-planted'),('tools/inspection_pose_capture.log','old-tail'),('tools/reported_sidestep_pose_capture.log','old-step')];data=[];sets={}
 for path,name in specs:
  rs,bs=load(path);xs=vectors(rs,bs);t0=rs[0]['t'];sets[name]=(rs,xs)
  for q,x in zip(rs,xs):
   t=q['t']-t0;frame=q['frame'];label=-1;train=True
   if name=='new':
    label=0 if 20<t<55 else 1 if 72<t<115 else 2 if 130<t<162 else -1
    train=t<35 if label==0 else t<90 if label==1 else t<145
   elif name=='old-planted':label=0 if 800<frame<1050 else 1 if frame>=1050 else -1
   elif name=='old-tail' and 4900<=frame<=5400:label=1
   elif name=='old-step' and 6345<=frame<=6395:label=2
   if label>=0 and max(x[0],x[1],x[29],x[30])>.015:data.append((x,label,train,frame))
 (ROOT/'trial-features.json').write_text(json.dumps([data,sets]));return data,sets
if __name__=='__main__':
 data,sets=json.loads((ROOT/'trial-features.json').read_text()) if (ROOT/'trial-features.json').exists() else build()
 by=[[v for v in data if v[2] and v[1]==k] for k in range(3)];rng=random.Random(29);forest=[]
 for i in range(21):
  sample=sum([rng.choices(a,k=700) for a in by],[]);forest.append(prior.tree(sample,rng));print('tree',i,flush=True)
 for split in [True,False]:
  matrix=[[0]*3 for i in range(3)]
  for x,y,tr,frame in data:
   if tr==split:matrix[y][prior.classify(forest,x)[0]]+=1
  print('train' if split else 'HELD OUT',matrix,flush=True)
 (ROOT/'trial-forest.json').write_text(json.dumps(forest))
 for name,(rs,xs) in sets.items():(ROOT/(name+'-predictions.json')).write_text(json.dumps([prior.classify(forest,x) for x in xs]))
