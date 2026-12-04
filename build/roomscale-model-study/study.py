"""Offline separability study only. No model is copied into either game."""
from pathlib import Path
import struct,random,math,json,time
root=Path(__file__).resolve().parent
rng=random.Random(539)
data=[];training=[];validation=[];external=[]
def read(tag):
 raw=(root/(tag+'.bin')).read_bytes();n=struct.unpack_from('<I',raw)[0];fmt=struct.Struct('<Qd'+'f'*n)
 return [v for v in fmt.iter_unpack(raw[4:])]
def label(tag,frame,t):
 if tag=='natural':
  for lo,hi,c in [(18,59,1),(78,99,0),(104,128,0),(150,193,2),(5,14,0),(62,74,0),(132,138,0),(198,203,0)]:
   if lo<t<hi:return c
 if tag=='labelled':
  for lo,hi,c in [(22,54,1),(74,93,0),(132,161,2)]:
   if lo<t<hi:return c
 if tag=='planted' and 4900<=frame<=5400:return 0
 if tag=='oriented' and frame>=1050:return 0
 if tag=='step' and 6330<=frame<=6420:return 2
 return None
for tag in ['natural','labelled','planted','oriented','step']:
 rows=read(tag);start=rows[0][1]
 for j,row in enumerate(rows):
  frame,absolute,*x=row;t=absolute-start;y=label(tag,frame,t)
  if y is None:continue
  # A pause inside an action block does not request motion.
  if max(x[0],x[2],x[3])<.006 and x[9]<.01:y=0
  index=len(data);data.append((x,y,tag,frame,t))
  if tag in ['natural','labelled']:
   if int(t//5)%3==1:validation.append(index)
   elif j%3==0:training.append(index)
  else:external.append(index)
print('rows/train/validation/external',len(data),len(training),len(validation),len(external),flush=True)
classes=[[i for i in training if data[i][1]==c] for c in range(3)]
print('training counts',list(map(len,classes)),flush=True)
feature_count=len(data[0][0]);importance=[0]*feature_count

def tree(indices,depth):
 counts=[0]*3
 for i in indices:counts[data[i][1]]+=1
 n=len(indices);prob=[c/n for c in counts]
 if depth==0 or min(n,max(counts))==n or n<35:return prob
 best=None;best_score=sum(c*c for c in counts)/n
 for f in rng.sample(range(feature_count),18):
  threshold=(data[rng.choice(indices)][0][f]+data[rng.choice(indices)][0][f])*.5
  left=[0]*3;nl=0
  for i in indices:
   if data[i][0][f]<threshold:left[data[i][1]]+=1;nl+=1
  if nl<12 or n-nl<12:continue
  right=[counts[c]-left[c] for c in range(3)]
  score=sum(c*c for c in left)/nl+sum(c*c for c in right)/(n-nl)
  if score>best_score:best_score=score;best=(f,threshold)
 if best is None:return prob
 f,threshold=best;importance[f]+=best_score-sum(c*c for c in counts)/n
 left=[];right=[]
 for i in indices:(left if data[i][0][f]<threshold else right).append(i)
 return [f,threshold,tree(left,depth-1),tree(right,depth-1)]
forest=[]
for t in range(32):
 sample=[rng.choice(classes[c]) for c in range(3) for j in range(650)]
 forest.append(tree(sample,8))
 if t%8==7:print('trees',t+1,flush=True)
def predict(x):
 total=[0.,0.,0.]
 for node in forest:
  while len(node)==4:node=node[2] if x[node[0]]<node[1] else node[3]
  for c in range(3):total[c]+=node[c]/len(forest)
 return total
reports={}
for name,indices in [('withheld blocks',validation),('other captures',external)]:
 table=[[0]*3 for c in range(3)];confident=[[0]*3 for c in range(3)]
 for i in indices:
  x,y,tag,frame,t=data[i];prob=predict(x);guess=max(range(3),key=lambda c:prob[c]);table[y][guess]+=1
  if max(prob)>.75:confident[y][guess]+=1
 reports[name]=dict(all=table,confidence_above_75=confident)
 print(name,reports[name],flush=True)
print('top features',sorted(enumerate(importance),key=lambda x:x[1],reverse=True)[:20],flush=True)
(root/'forest-study.json').write_text(json.dumps(dict(reports=reports,importance=importance,forest=forest)))
for tag in ['natural','labelled','planted','oriented','step']:
 rows=read(tag);result=[]
 for frame,t,*x in rows:result.append([frame,t,*predict(x)])
 (root/(tag+'-probabilities.json')).write_text(json.dumps(result))
