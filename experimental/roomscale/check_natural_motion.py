"""Regression gates for the user-confirmed natural-motion capture of 2026-11-29.
Order: turn (with independently moving arms), glance, sidestep, mixed.
Times are relative to the first body-input pose, not game launch. Only clearly
separated parts of the isolated blocks are scored. Mixed subsegments are not
labeled or scored as though their exact actions had been confirmed.
"""
import json,math,subprocess,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
exe=Path(sys.argv[1]).resolve();destination=Path(sys.argv[2]).resolve()
fixture=ROOT/'tools/labelled_natural_roomscale_pose_capture.log'
mirror=len(sys.argv)>3 and sys.argv[3]=='mirror'
inputs={}
for line in fixture.read_text().splitlines():
    if line.startswith('body-input: '):
        fields=line.split();inputs[int(fields[1])]=(float(fields[2]),float(line.split('orientation-yaw=')[1]))
start=min(time for time,yaw in inputs.values())
output=subprocess.check_output([str(exe),str(fixture)]+(['mirror'] if mirror else []),text=True)
rows=[list(map(float,line.split())) for line in output.splitlines() if line[:1].isdigit()]
checks=[]
def interval(lo,hi):return [row for row in rows if lo<=inputs[int(row[0])][0]-start<=hi]
def path(rows):return sum(math.dist(a[3:5],b[3:5]) for a,b in zip(rows,rows[1:]))
def angles(values):return math.degrees(sum(abs(math.remainder(a-b,math.tau)) for a,b in zip(values,values[1:])))
def record(name,passed,**metrics):
    checks.append(dict(name=name,passed=bool(passed),**metrics))
    print(('PASS' if passed else 'FAIL')+': '+name+' '+json.dumps(metrics))
turn=interval(16,60)
head_yaw=angles([inputs[int(row[0])][1] for row in turn]);body_yaw=angles([row[7] for row in turn])
record('independent arm motion during real turns',.9*head_yaw<=body_yaw<=1.1*head_yaw and path(turn)<.01,
       poses=len(turn),head_degrees=head_yaw,body_degrees=body_yaw,body_translation_metres=path(turn))
# The middle of the glance block includes a body-input-reset / artificial
# heading change. Score either side separately, without counting that reset
# as an estimated physical step or a missed physical turn.
for name,lo,hi in [('first planted glance segment',76,100),('second planted glance segment',102,129)]:
    glance=interval(lo,hi);yaw=angles([row[7] for row in glance])
    record(name,path(glance)<.01 and yaw<2,poses=len(glance),body_translation_metres=path(glance),body_degrees=yaw)
step=interval(147,194)
head_span=max(row[1] for row in step)-min(row[1] for row in step)
body_span=max(row[3] for row in step)-min(row[3] for row in step)
record('complete repeated sidestep excursion',abs(body_span-head_span)<.10,
       poses=len(step),head_lateral_span_metres=head_span,body_lateral_span_metres=body_span,
       note='10 cm allows posture variation; headset travel is a proxy, not measured foot ground truth.')
destination.parent.mkdir(parents=True,exist_ok=True)
passed=all(check['passed'] for check in checks)
destination.write_text(json.dumps(dict(passed=passed,mirror=mirror,checks=checks),indent=2)+'\n')
sys.exit(0 if passed else 1)
