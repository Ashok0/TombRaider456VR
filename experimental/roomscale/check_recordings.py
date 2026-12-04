"""Acceptance checks for the isolated rewrite; any real regression is nonzero exit.
Run after building replay.cpp. These checks do not install or launch either game.
"""
import json
import math
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
EXE = Path(sys.argv[1]).resolve()
RESULT = Path(sys.argv[2]).resolve()
results = []
MIRROR = len(sys.argv)>3 and sys.argv[3]=="mirror"

def replay(name):
    path = ROOT / 'tools' / name
    source = [line for line in path.read_text().splitlines() if line.startswith('body-input: ')]
    times = {int(line.split()[1]): float(line.split()[2]) for line in source}
    start = float(source[0].split()[2])
    proc = subprocess.run([str(EXE), str(path)] + (["mirror"] if MIRROR else []), capture_output=True, text=True, check=True)
    poses = [list(map(float, line.split())) for line in proc.stdout.splitlines() if line[:1].isdigit()]
    if len(poses) != len(source):
        raise RuntimeError(f'{name}: incomplete replay: {len(poses)} of {len(source)}')
    return poses, {frame: time-start for frame, time in times.items()}

def window(poses, lo, hi, times=None):
    return [p for p in poses if lo <= (times[int(p[0])] if times else p[0]) <= hi]

def metrics(poses):
    if len(poses) < 2:
        raise RuntimeError('Acceptance window has fewer than two poses')
    path = sum(math.hypot(b[3]-a[3], b[4]-a[4]) for a,b in zip(poses, poses[1:]))
    yaw = sum(abs(math.remainder(b[7]-a[7], 2*math.pi)) for a,b in zip(poses, poses[1:]))
    delta = [poses[-1][i]-poses[0][i] for i in [3,4]]
    head_delta = [poses[-1][i]-poses[0][i] for i in [1,2]]
    return dict(poses=len(poses), translation_path_metres=path, yaw_path_degrees=math.degrees(yaw),
                body_delta_metres=delta, head_delta_metres=head_delta)

def record(name, m, ok, contract):
    results.append(dict(name=name, passed=bool(ok), contract=contract, **m))
    print(f'{"PASS" if ok else "FAIL"}: {name}; translation path {m["translation_path_metres"]:.4f} m, yaw path {m["yaw_path_degrees"]:.2f} deg')

poses, times = replay('labelled_roomscale_pose_capture.log')
m = metrics(window(poses,20,55,times))
record('labelled planted rotation',m,m['poses']>1600 and m['translation_path_metres']<.02,
       'Complete window; less than 2 cm accumulated false translation while turning in place.')
m = metrics(window(poses,72,94,times))
record('labelled planted glance',m,m['poses']>1100 and m['translation_path_metres']<.01 and m['yaw_path_degrees']<2,
       'Complete clean glance window; less than 1 cm accumulated travel and 2 degrees body rotation.')
m = metrics(window(poses,130,162,times))
record('labelled repeated sidesteps',m,
       m['poses']>1600 and abs(m['body_delta_metres'][0]-m['head_delta_metres'][0])<.05 and
       abs(m['body_delta_metres'][1]-m['head_delta_metres'][1])<.1 and 4.5<m['translation_path_metres']<6.5,
       'Complete repeated-walking window; lateral endpoint within 5 cm, fore/aft within 10 cm; substantial travel in both directions. Bounds allow tracked head/posture motion and are not exact foot ground truth.')
poses, _ = replay('inspection_pose_capture.log')
m = metrics(window(poses,4900,5400))
record('earlier planted final glances',m,m['poses']==501 and m['translation_path_metres']<.001,
       'All 501 user-labelled planted poses remain stationary to 1 mm accumulated travel.')
poses, _ = replay('planted_orientation_pose_capture.log')
m = metrics(poses)
record('earlier entirely planted session',m,m['poses']==1711 and m['translation_path_metres']<.001,
       'Entire 1711-pose session rejects physical translation.')
poses, _ = replay('reported_sidestep_pose_capture.log')
m = metrics(window(poses,6330,6420))
error=math.dist(m['body_delta_metres'],m['head_delta_metres'])
record('reported missed left sidestep',m,m['poses']==91 and m['body_delta_metres'][0]*(-1 if MIRROR else 1)<-.25 and error<.05,
       'Known left step moves body at least 25 cm; endpoint stays within 5 cm of tracked displacement.')
poses, _ = replay('inspection_pose_steps_capture.log')
m = metrics(window(poses,5750,5850))
record('earlier recovered lateral interval',m,m['poses']==101 and m['body_delta_metres'][0]*(-1 if MIRROR else 1)>.15,
       'Preserve at least 15 cm of previously recovered lateral travel.')
RESULT.parent.mkdir(parents=True,exist_ok=True)
RESULT.write_text(json.dumps(dict(recorded_position_checks_pass=all(r['passed'] is not False for r in results),checks=results),indent=2)+'\n')
print('Report:',RESULT)
sys.exit(1 if any(r['passed'] is False for r in results) else 0)
