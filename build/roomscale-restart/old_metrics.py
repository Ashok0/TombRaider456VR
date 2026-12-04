import math
from pathlib import Path
for file,lo,hi in [('old-tail',4900,5400),('old-step',6330,6420),('old-planted',1050,2415)]:
 a=[list(map(float,l.split())) for l in Path('build/roomscale-restart/tests/'+file+'.txt').read_text(encoding='utf-16').splitlines() if l[0].isdigit()];a=[r for r in a if lo<=r[0]<=hi]
 print(file,'n',len(a),'path',sum(math.hypot(b[3]-a[3],b[4]-a[4]) for a,b in zip(a,a[1:])),'yaw',sum(abs(math.remainder(b[7]-a[7],2*math.pi)) for a,b in zip(a,a[1:]))*180/math.pi,'delta',a[-1][3]-a[0][3],a[-1][4]-a[0][4])

