from profile import *
def yaw(v,a):
 c,s=math.cos(a),math.sin(a);return [v[0]*c+v[2]*s,v[1],v[2]*c-v[0]*s]
def matching_tilt(p,q):
 bh,bq=bases[p['frame']],bases[q['frame']]
 h=tilt(bh['head'],bq['head']);a=length(h)
 if a<.025 or a>.35:return False
 for hand in ['left','right']:
  v=tilt(bh[hand],bq[hand])
  if dot(v,h)<.85*length(v)*a or length(sub(v,h))>.012+a*.25:return False
 delta=flat(sub(q['h'],p['h']));distance=length(delta)
 # Shared tilt must explain the observed travel, not merely coexist with a step.
 return any(length(add(delta,[h[2]*depth,0,h[0]*depth]))<distance*.5 for depth in [.3,.6,.9,1.2])

def observations(p,q):
 h=flat(sub(q['h'],p['h']));l=flat(sub(q['l'],p['l']));r=flat(sub(q['r'],p['r']));m=scale(add(l,r),.5);d=length(h)
 a,b=sub(p['r'],p['l']),sub(q['r'],q['l']);dy=angle(math.atan2(b[0],b[2])-math.atan2(a[0],a[2]))
 # A whole body yaw preserves the tracked triangle and moves the hands around the head.
 hm=flat(sub(p['h'],mid(p)));pred=add(flat(mid(q)),yaw(hm,dy));error=length(sub(pred,flat(q['h'])))
 turn=abs(dy)>.035 and length(m)>d*1.12 and error<.006+length(m)*.15
 if turn:
  c,s=1-math.cos(dy),math.sin(dy);delta=sub(flat(mid(q)),yaw(flat(mid(p)),dy));den=c*c+s*s
  pivot=[(c*delta[0]+s*delta[2])/den,0,(-s*delta[0]+c*delta[2])/den]
  turn=length(sub(pivot,flat(p['h'])))<.4
 full=sub(q['h'],p['h']);tol=.01+d*.4
 angles=[]
 for dev in ['head','left','right']:
  br=rot(bases[p['frame']][dev],bases[q['frame']][dev]);angles.append(math.atan2(br[2][0]-br[0][2],br[0][0]+br[2][2]))
 hy=abs(sorted(angles)[1])
 common=d>max(.018,.4*abs(dy),.85*hy) and max(length(sub(sub(q[k],p[k]),full)) for k in ['l','r'])<tol
 arc=False
 if d>.012:
  aa,bb=axes(p),axes(q)
  for depth in [.3,.6,.9,1.2]:
   rootDelta=add(h,flat(carry([0,-depth,0],aa,bb)))
   if length(rootDelta)<d*.5:arc=True
 return turn,common and not arc,arc,d,dy
if __name__=='__main__':
 out=[]
 for j,q in enumerate(rows):
  candidates=[]
  for age in [.12,.2,.3,.4,.5,.75,1.,1.5,2.]:
   i=bisect.bisect_left(ts,q['t']-age)
   if i>=j:continue
   o=observations(rows[i],q);candidates.append(o)
  turn=sum(o[0] for o in candidates)>=3;step=sum(o[1] for o in candidates)>=3 and not turn;arc=any(o[2] for o in candidates)
  out.append((q['t']-t0,turn,step,arc))
 for lo,hi,label in [(20,55,'turn'),(72,115,'glance'),(130,162,'step')]:
  a=[o for o in out if lo<o[0]<hi];print(label,len(a),'turn',sum(o[1] for o in a),'step',sum(o[2] for o in a),'arc',sum(o[3] for o in a))
 (root/'model.json').write_text(json.dumps(out))
