from pathlib import Path
import json,subprocess,math
base=Path('build/roomscale-followup');lines=(base/'capture.log').read_text().splitlines();inputs=[];bases={}
for l in lines:
 if l.startswith('body-input: '):
  v=l.split(' -> ')[0][12:].split();inputs.append((v,float(l.split('orientation-yaw=')[1])))
 elif l.startswith('body-basis: '):
  a=l.split();bases.setdefault(int(a[1]),[]).append(a[2:])
t0=float(inputs[0][0][1]);clip=[(v,y) for v,y in inputs if 123.0<=float(v[1])-t0<=133.8]
start=float(clip[0][0][1]);out=[];frame=0
# A translated copy of the first real pose provides a known 40cm lead-in step.
def emit(v,y,time,dx=0):
 global frame
 frame+=1;f=int(v[0]);v=v.copy();v[0]=str(frame);v[1]=str(time);v[2]='0';v[3]='0';v[4]='1';v[5]='0'
 for k in (8,11,14):v[k]=str(float(v[k])+dx)
 out.append('body-input: '+' '.join(v)+' -> 0 0 0 0 0 orientation-yaw='+str(y))
 for b in bases[f]:out.append('body-basis: '+str(frame)+' '+' '.join(b))
for i in range(181):emit(*clip[0],i/60, -.4+max(0,i-60)/120*.4)
for v,y in clip:emit(v,y,3.0166667+float(v[1])-start)
(base/'step-then-final-glance.log').write_text('\n'.join(out)+'\n')
print(len(out),len(clip))
