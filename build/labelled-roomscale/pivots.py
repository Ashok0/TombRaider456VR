from model import *
for lo,hi,label in [(20,55,'turn'),(72,115,'glance'),(130,162,'step')]:
 stats=[]
 for q in rows:
  if not lo<q['t']-t0<hi:continue
  p=rows[bisect.bisect_left(ts,q['t']-.3)];a,b=sub(p['r'],p['l']),sub(q['r'],q['l']);dy=angle(math.atan2(b[0],b[2])-math.atan2(a[0],a[2]))
  if abs(dy)<.07:continue
  c,s=1-math.cos(dy),math.sin(dy);delta=sub(flat(mid(q)),yaw(flat(mid(p)),dy));den=c*c+s*s;pivot=[(c*delta[0]+s*delta[2])/den,0,(-s*delta[0]+c*delta[2])/den]
  stats.append((length(pivot),pivot[0],pivot[2],length(flat(q['h'])),math.degrees(dy)))
 print(label)
 for j in range(5):
  a=sorted(x[j] for x in stats);print(' / '.join('%.2f'%a[int((len(a)-1)*k)] for k in [.1,.25,.5,.75,.9]))
