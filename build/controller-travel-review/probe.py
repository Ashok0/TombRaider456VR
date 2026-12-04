import math
from pathlib import Path
def add(a,b): return tuple(x+y for x,y in zip(a,b))
def sub(a,b): return tuple(x-y for x,y in zip(a,b))
def mul(a,s): return tuple(x*s for x in a)
def length(a): return math.hypot(*a)
def rot(a,t): return (a[0]*math.cos(t)+a[1]*math.sin(t),-a[0]*math.sin(t)+a[1]*math.cos(t))
def angle(a,b): return math.remainder(math.atan2(b[0],b[1])-math.atan2(a[0],a[1]),2*math.pi)
def poses(path):
    for line in Path(path).read_text().splitlines():
        if not line.startswith('body-input: '): continue
        a=line[12:].split(' -> ')[0].split(); a=list(map(float,a))
        eye=(a[8],a[10]); l=(a[11],a[13]); r=(a[14],a[16]); f=(a[17],a[19])
        yield int(a[0]),a[1],sub(eye,mul(f,a[7])),l,r,a[6],a[9]
def evidence(s,q):
    _,_,h,l,r,y,ht=s; _,_,H,L,R,Y,HT=q
    d=sub(H,h); n=length(d)
    p=sub(r,l); P=sub(R,L)
    t=angle(p,P); mid=mul(add(l,r),.5); MID=mul(add(L,R),.5)
    # Rigid rotation centre from the controller pair.
    arc=False
    if abs(t)>.025:
        v=sub(MID,rot(mid,t)); c=1-math.cos(t); z=math.sin(t); den=c*c+z*z
        pivot=((c*v[0]+z*v[1])/den,(-z*v[0]+c*v[1])/den)
        err=length(sub(H,add(pivot,rot(sub(h,pivot),t))))
        arc=length(sub(pivot,h))<.85 and err<.025+n*.15
    dl=sub(L,l);dr=sub(R,r); common=mul(add(dl,dr),.5)
    err=max(length(sub(dl,d)),length(sub(dr,d)))
    ok=n>.012 and err<.006+n*.3 and not arc
    return ok,n,err,t,arc
for path in ['build/controller-travel-review/session.log','tools/planted_glance_travel_capture.log','tools/turn_glance_transition_capture.log']:
    ps=list(poses(path)); active=[]
    for i,q in enumerate(ps):
        candidates=[evidence(s,q) for s in ps[max(0,i-25):i] if .12<=q[1]-s[1]<=.28]
        if any(c[0] for c in candidates): active.append(q[0])
    print(path,'accepted',len(active),'range',active[:8])
    for start in range(ps[0][0],ps[-1][0]+1,200):
        count=sum(start<=f<start+200 for f in active)
        if count: print(start,count)
