from pathlib import Path
import subprocess,json,math
root=Path('build/roomscale-sequence-review');p=json.load(open(root/'poses.json'));t0=p[0]['time'];by={x['frame']:x for x in p}
for tag,exe in [('installed','build/roomscale-restart/checks/replay-456.exe'),('candidate',str(root/'candidate.exe'))]:
 output=subprocess.check_output([exe,str(root/'capture.log')],text=True);(root/(tag+'-replay.txt')).write_text(output)
 rows=[list(map(float,l.split())) for l in output.splitlines() if l[:1].isdigit()]
 for lo,hi,name in [(16,60,'turn'),(76,100,'glance1'),(102,129,'glance2'),(147,194,'step'),(211,227,'mixed turn'),(229,240,'mixed glance'),(244,253,'mixed step'),(254,259,'mixed glance2')]:
  a=[x for x in rows if lo<=by[int(x[0])]['time']-t0<=hi];raw=[by[int(x[0])] for x in a]
  path=lambda a,i,j:sum(math.hypot(x[i]-y[i],x[j]-y[j]) for x,y in zip(a,a[1:]));yaw=lambda a:sum(abs(math.remainder(x[7]-y[7],math.tau)) for x,y in zip(a,a[1:]));hyaw=sum(abs(math.remainder(x['rawYaw']-y['rawYaw'],math.tau)) for x,y in zip(raw,raw[1:]));print(tag,name,'path',round(path(a,3,4),3),'head path',round(path(a,1,2),3),'yaw',round(math.degrees(yaw(a)),1),'headyaw',round(math.degrees(hyaw),1))
