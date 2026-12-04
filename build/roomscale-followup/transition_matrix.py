from pathlib import Path
import math,subprocess,json
lines=Path('build/roomscale-followup/capture.log').read_text().splitlines();inputs=[];bases={}
for l in lines:
 if l.startswith('body-input: '):inputs.append((l[12:].split(' -> ')[0].split(),float(l.split('orientation-yaw=')[1])))
 elif l.startswith('body-basis: '):
  a=l.split();bases.setdefault(int(a[1]),[]).append(a[2:])
t0=float(inputs[0][0][1]);records=[]
for begin in [122.5,123.,123.5]:
 clip=[(v,y) for v,y in inputs if begin<=float(v[1])-t0<=133.8];start=float(clip[0][0][1])
 for axis,sign in [(0,1),(0,-1),(2,1),(2,-1)]:
  for speed in [.1,.4]:
   frame=0;out=[];hz=60;duration=.4/speed
   def emit(v,y,time,shift=0):
    global frame
    frame+=1;f=int(v[0]);v=v.copy();v[0]=str(frame);v[1]=str(time);v[2]='0';v[3]='0';v[4]='1';v[5]='0'
    for k in (8+axis,11+axis,14+axis):v[k]=str(float(v[k])+sign*shift)
    out.append('body-input: '+' '.join(v)+' -> 0 0 0 0 0 orientation-yaw='+str(y))
    for b in bases[f]:out.append('body-basis: '+str(frame)+' '+' '.join(b))
   for i in range(round((duration+1)*hz)+1):emit(*clip[0],i/hz, -.4+max(0,i-hz)/hz*speed)
   stepEnd=frame
   for v,y in clip:emit(v,y,duration+1+1/hz+float(v[1])-start)
   path=Path('build/roomscale-followup/transition-case.log');path.write_text('\n'.join(out)+'\n')
   result=subprocess.check_output(['build/roomscale-restart/checks/replay-456.exe',str(path)],text=True)
   rows=[list(map(float,l.split())) for l in result.splitlines() if l[:1].isdigit()];a=rows[stepEnd:]
   travel=sum(math.dist(x[3:5],y[3:5]) for x,y in zip(a,a[1:]));actualStep=math.dist(rows[0][3:5],rows[stepEnd-1][3:5]);records.append(dict(begin=begin,axis=axis,sign=sign,speed=speed,step=actualStep,glance=travel));print(records[-1])
Path('build/roomscale-followup/transition-matrix.json').write_text(json.dumps(records,indent=2))
