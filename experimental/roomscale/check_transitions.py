"""Replay the confirmed final glance, including constructed step-to-glance transitions.
The lead-in is synthetic rigid 40cm walking; the following headset/controller poses
and orientations are recorded. These are transition regressions, not foot tracking.
"""
from pathlib import Path
import json,math,subprocess,sys,tempfile
ROOT=Path(__file__).resolve().parents[2]
EXE=Path(sys.argv[1]).resolve();OUT=Path(sys.argv[2]).resolve()
MIRROR=len(sys.argv)>3 and sys.argv[3]=='mirror'
fixture=ROOT/'tools/post_step_glance_pose_capture.log'
inputs=[];bases={}
for line in fixture.read_text().splitlines():
    if line.startswith('body-input: '):
        inputs.append((line[12:].split(' -> ')[0].split(),float(line.split('orientation-yaw=')[1])))
    elif line.startswith('body-basis: '):
        fields=line.split();bases.setdefault(int(fields[1]),[]).append(fields[2:])
t0=float(inputs[0][0][1]);times={int(v[0]):float(v[1])-t0 for v,_ in inputs}
def replay(path):
    output=subprocess.check_output([str(EXE),str(path)]+(['mirror'] if MIRROR else []),text=True)
    return [list(map(float,line.split())) for line in output.splitlines() if line[:1].isdigit()]
def travel(rows):return sum(math.dist(a[3:5],b[3:5]) for a,b in zip(rows,rows[1:]))
def angular_travel(rows):return math.degrees(sum(abs(math.remainder(a[7]-b[7],math.tau)) for a,b in zip(rows,rows[1:])))
rows=[r for r in replay(fixture) if 122.5<=times[int(r[0])]<=133.8]
recorded=dict(poses=len(rows),travel=travel(rows),yaw=angular_travel(rows))
recorded['passed']=len(rows)>650 and recorded['travel']<.001 and recorded['yaw']<2
cases=[];OUT.parent.mkdir(parents=True,exist_ok=True)
with tempfile.TemporaryDirectory(prefix='transition-',dir=OUT.parent) as directory:
    path=Path(directory)/'capture.log'
    for begin in [122.5,123.,123.5]:
        clip=[(v,y) for v,y in inputs if begin<=float(v[1])-t0<=133.8]
        start=float(clip[0][0][1])
        for hz in [60,90,120]:
            for axis,sign in [(0,1),(0,-1),(2,1),(2,-1)]:
                for speed in [.1,.4]:
                    out=[];frame=0;duration=.4/speed
                    def emit(v,y,time,shift=0):
                        global frame
                        frame+=1;source=int(v[0]);v=v.copy()
                        v[0]=str(frame);v[1]=str(time);v[2]='0';v[3]='0';v[4]='1';v[5]='0'
                        for k in (8+axis,11+axis,14+axis):v[k]=str(float(v[k])+sign*shift)
                        out.append('body-input: '+' '.join(v)+' -> 0 0 0 0 0 orientation-yaw='+str(y))
                        for b in bases[source]:out.append('body-basis: '+str(frame)+' '+' '.join(b))
                    for i in range(round((duration+1)*hz)+1):
                        emit(*clip[0],i/hz,-.4+max(0,i-hz)/hz*speed)
                    step_end=frame
                    for v,y in clip:emit(v,y,duration+1+1/hz+float(v[1])-start)
                    path.write_text('\n'.join(out)+'\n')
                    rows=replay(path);following=rows[step_end:]
                    step=math.dist(rows[0][3:5],rows[step_end-1][3:5]);glance=travel(following);yaw=angular_travel(following)
                    cases.append(dict(begin=begin,hz=hz,axis=axis,sign=sign,speed=speed,step=step,glance=glance,yaw=yaw,
                        passed=abs(step-.4)<.002 and glance<.01 and yaw<2))
ok=recorded['passed'] and all(case['passed'] for case in cases)
OUT.write_text(json.dumps(dict(passed=ok,mirror=MIRROR,recorded_final_glance=recorded,transitions=cases),indent=2)+'\n')
print(('PASS' if ok else 'FAIL')+f': confirmed final glance + {len(cases)} step/glance transitions; worst false travel {max(c["glance"] for c in cases)*100:.3f} cm')
for case in cases:
    if not case['passed']:print(case)
sys.exit(0 if ok else 1)
