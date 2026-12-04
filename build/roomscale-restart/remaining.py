from pathlib import Path
import subprocess,sys,math
sys.path.insert(0,'build/roomscale-restart');from orientation_profile import read
for name,lo,hi,seconds in [('labelled_roomscale_pose_capture',20,55,True),('planted_orientation_pose_capture',0,3000,False)]:
 path=Path('tools/'+name+'.log');src=read(path);poses={r['id']:r for r in src};t0=src[0]['t'];rows=[list(map(float,l.split())) for l in subprocess.run(['build/roomscale-restart/checks/replay-456.exe',str(path)],capture_output=True,text=True).stdout.splitlines() if l[:1].isdigit()]
 print(name)
 for a,b in zip(rows,rows[1:]):
  q=poses[int(b[0])];elapsed=q['t']-t0
  if not lo<=(elapsed if seconds else b[0])<=hi:continue
  d=math.hypot(b[3]-a[3],b[4]-a[4])
  if d>.00005: print('frame',int(b[0]),'time',round(elapsed,3),'move',round(d,4),'eye',*[round(x,3) for x in q['h']],'age',b[11],'err/travel',*[round(x,4) for x in b[9:11]],'Rangle',b[15])
