import subprocess,math
from pathlib import Path
for name,lo,hi,seconds in [('labelled_roomscale_pose_capture',20,55,True),('inspection_pose_capture',4900,5400,False),('planted_orientation_pose_capture',1050,2415,False)]:
 rows=[l for l in Path('tools/'+name+'.log').read_text().splitlines() if l.startswith('body-input: ')];src={int(l.split()[1]):l for l in rows};t0=float(rows[0].split()[2]);out=[list(map(float,l.split())) for l in subprocess.run(['build/roomscale-restart/checks/replay-456.exe','tools/'+name+'.log'],capture_output=True,text=True).stdout.splitlines() if l[:1].isdigit()];a=[]
 for r in out:
  l=src[int(r[0])];t=float(l.split()[2])-t0
  if lo<=(t if seconds else r[0])<=hi:
   head=float(l.split('orientation-yaw=')[1]);a.append((r,math.degrees(math.remainder(r[7]-head,2*math.pi))))
 if seconds:
  print(name,'body-head first,last',a[0][1],a[-1][1],'max alignederror',max(abs(e-a[0][1]) for r,e in a))
 else:
  for (prev,_),(r,_) in zip(a,a[1:]):
   if abs(r[7]-prev[7])>.0001:print(name,'yawframe',int(r[0]),'move',round(math.degrees(math.remainder(r[7]-prev[7],2*math.pi)),3),'mode',r[8],'age',r[11],'R',r[15])
