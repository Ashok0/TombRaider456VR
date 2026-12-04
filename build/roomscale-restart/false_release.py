from pathlib import Path
import subprocess,math
exe='build/roomscale-restart/checks/replay-456.exe'
for name,lo,hi,seconds in [('labelled_roomscale_pose_capture',20,55,True),('labelled_roomscale_pose_capture',72,94,True),('labelled_roomscale_pose_capture',130,162,True),('inspection_pose_capture',4900,5400,False),('planted_orientation_pose_capture',1050,2415,False),('reported_sidestep_pose_capture',6330,6420,False)]:
 path=Path('tools/'+name+'.log');source=[l.split() for l in path.read_text().splitlines() if l.startswith('body-input: ')];t0=float(source[0][2]);times={int(a[1]):float(a[2])-t0 for a in source}
 rows=[list(map(float,l.split())) for l in subprocess.run([exe,str(path)],capture_output=True,text=True,check=True).stdout.splitlines() if l[:1].isdigit()];rows=[r for r in rows if lo<=(times[int(r[0])] if seconds else r[0])<=hi and r[8]==3]
 print(name,lo,len(rows))
 for col,title in [(9,'error'),(10,'travel'),(11,'age'),(15,'angle'),(16,'fiterror')]:
  a=sorted(r[col] for r in rows)
  if a: print(title,[round(a[int((len(a)-1)*q)],4) for q in [0,.5,1]])
 print('ratios',[(int(r[0]),round(r[9]/max(.001,r[10]),2),round(r[11],2)) for r in rows[::max(1,len(rows)//8)]])
