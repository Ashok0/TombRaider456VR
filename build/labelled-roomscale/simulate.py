from model import *

def simulate():
 outputs=[];position=list(rows[0]['h']);body=rows[0]['body'];last=rows[0]['t'];stepStart=turnStart=None;stepRef=turnRef=None;quietSince=None;establishedStep=False;stepEvidenceStart=-math.inf
 for j,q in enumerate(rows):
  candidates=[]
  for age in [.12,.2,.3,.4,.5,.75,1.,1.5,2.]:
   i=bisect.bisect_left(ts,q['t']-age)
   if i>=j:continue
   o=observations(rows[i],q)
   if rows[i]['t']<stepEvidenceStart:o=(o[0],False,*o[2:])
   candidates.append((i,o))
  turn=sum(o[0] for i,o in candidates)>=3
  step=sum(o[1] for i,o in candidates)>=3 and not turn
  dt=q['t']-last
  tilted=False
  for i in range(bisect.bisect_left(ts,q['t']-.6),bisect.bisect_left(ts,q['t']-.15)):
   if length(flat(sub(q['h'],rows[i]['h'])))>.025 and matching_tilt(rows[i],q):tilted=True;break
  if tilted:step=False;stepStart=None;stepRef=None;establishedStep=False;stepEvidenceStart=q['t']
  if dt>.5:stepStart=turnStart=None;stepRef=None
  recent=rows[bisect.bisect_left(ts,q['t']-.2)]
  quiet=all(length(sub(q[k],recent[k]))<.005 for k in ['h','l','r'])
  if not quiet:quietSince=None
  elif quietSince is None:quietSince=q['t']
  if quietSince is not None and q['t']-quietSince>.3:stepRef=None;establishedStep=False
  if turnStart is not None and q['t']-turnStart>=.15:stepRef=None;establishedStep=False
  if not turn:turnStart=None
  elif turnStart is None:
   turnStart=q['t'];turnRef=next(i for i,o in reversed(candidates) if o[0])
  if not step:stepStart=None
  elif stepStart is None:
   stepStart=q['t']
   if stepRef is None:stepRef=next(i for i,o in reversed(candidates) if o[1])
  old=position[:];oldBody=body
  if stepStart is not None and q['t']-stepStart>=.08:establishedStep=True
  if establishedStep and stepRef is not None and any(o[1] for i,o in candidates[:3]) and not turn:
   p=rows[stepRef];ref=outputs[stepRef]
   if j:
    h=flat(sub(q['h'],rows[j-1]['h']));m=flat(sub(mid(q),mid(rows[j-1])))
    if dot(h,m)>0 and length(m)>.2*length(h):position=add(ref[1],flat(sub(q['h'],p['h'])))
  if turnStart is not None and q['t']-turnStart>=.15:
   p=rows[turnRef];ref=outputs[turnRef];a,b=sub(p['r'],p['l']),sub(q['r'],q['l']);body=ref[2]+angle(math.atan2(b[0],b[2])-math.atan2(a[0],a[2]))
  outputs.append((q['t']-t0,position[:],body,length(sub(position,old)),abs(angle(body-oldBody))))
  last=q['t']
 return outputs
if __name__=='__main__':
 out=simulate()
 for lo,hi,label in [(20,55,'turn'),(72,115,'glance'),(130,162,'step')]:
  indices=[i for i,q in enumerate(rows) if lo<q['t']-t0<hi];qs=[out[i] for i in indices]
  print(label,'body travel',sum(q[3] for q in qs),'yaw travel',sum(q[4] for q in qs)*180/math.pi,'actual H travel',sum(length(flat(sub(rows[i]['h'],rows[i-1]['h']))) for i in indices))
  if label=='step':
   offsets=[sub(out[i][1],rows[i]['h']) for i in indices];print('step offset X range',max(o[0] for o in offsets)-min(o[0] for o in offsets),'Z',max(o[2] for o in offsets)-min(o[2] for o in offsets))
 (root/'simulation.json').write_text(json.dumps(out))
