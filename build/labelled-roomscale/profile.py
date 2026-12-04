import math,json,bisect
from pathlib import Path
root=Path(__file__).resolve().parent
rows=json.loads((root/'poses.json').read_text());ts=[q['t'] for q in rows];t0=ts[0];bases={}
for l in (root/'session.log').read_text().splitlines():
 if l.startswith('body-basis: '):
  a=l.split();bases.setdefault(int(a[1]),{})[a[2]]=[list(map(float,a[3+i*3:6+i*3])) for i in range(3)]
def sub(a,b):return [x-y for x,y in zip(a,b)]
def add(a,b):return [x+y for x,y in zip(a,b)]
def scale(a,k):return [x*k for x in a]
def dot(a,b):return sum(x*y for x,y in zip(a,b))
def length(a):return math.sqrt(dot(a,a))
def norm(a):return scale(a,1/max(length(a),1e-9))
def flat(a):return [a[0],0,a[2]]
def cross(a,b):return [a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]
def angle(a):return (a+math.pi)%(2*math.pi)-math.pi
def mid(q):return scale(add(q['l'],q['r']),.5)
def axes(q):
 a=norm(sub(q['r'],q['l']));u=sub(q['h'],mid(q));b=norm(sub(u,scale(a,dot(a,u))));return [a,b,cross(a,b)]
def rot(a,b):return [[sum(b[i][k]*a[j][k] for k in range(3)) for j in range(3)] for i in range(3)]
def tilt(a,b):
 r=rot(a,b);return [(r[2][1]-r[1][2])*.5,0,(r[1][0]-r[0][1])*.5]
def carry(v,a,b):return [sum(b[k][j]*dot(v,a[k]) for k in range(3)) for j in range(3)]
def summary():
 for lo,hi,label in [(20,55,'turn'),(72,115,'glance'),(130,162,'step')]:
  stats={k:[] for k in ['head tilt','L tilt','R tilt','triangle tilt','relative tilt dot','triangle/head-translation','rigid error','headforwardY','meanhand height diff']}
  for j,q in enumerate(rows):
   if not lo<q['t']-t0<hi:continue
   i=bisect.bisect_left(ts,q['t']-.3);p=rows[i];dh=sub(q['h'],p['h']);d=length(flat(dh))
   if d<.015:continue
   bs=bases[p['frame']];be=bases[q['frame']];tilts=[tilt(bs[k],be[k]) for k in ['head','left','right']]
   a,b=axes(p),axes(q);down=carry([0,-.6,0],a,b);triangle=length(flat(down))/.6
   rigidity=max(abs(length(sub(p[x],p[y]))-length(sub(q[x],q[y]))) for x,y in [('h','l'),('h','r'),('l','r')])
   vals=[*[length(v)*180/math.pi for v in tilts],triangle*180/math.pi,min(dot(norm(tilts[0]),norm(v)) for v in tilts[1:]),length(add(flat(dh),flat(down)))/d,100*rigidity,q['f'][1],q['h'][1]-mid(q)[1]]
   for k,v in zip(stats,vals):stats[k].append(v)
  print(label)
  for k,v in stats.items():
   v.sort();print(k,' / '.join('%.2f'%v[int((len(v)-1)*a)] for a in [.1,.25,.5,.75,.9]))
if __name__=='__main__':summary()
