# Capture actual mGBA output. Trim the playthrough between encounters.
from pathlib import Path
keys=[]
for l in Path('out/all.keys').read_text().splitlines():
 if l[0].isdigit():
  n,k=map(int,l.split())
  keys.extend([k]*n)
take=[(0,507),(592,871),(1182,1236),(1800,1978),(2303,2482),(4688,4890),(5405,5581),(7280,7404),(10158,10365),(10956,11146),(12850,12966)]
o=[]
prev=-1
for i,b in enumerate(keys):
 if i>=take[-1][1]:break
 on=int(any(l<=i<h for l,h in take))
 if on!=prev:
  o.append('v'+str(on));prev=on
 n=1
 if i==2:n=566
 for j in range(9):
  if i==105+42*j:n=[148,149,164,152,153,84,163,150,150][j]
 if i==479:n=73
 if i==1228:n=18
 if i>500 and i<612:n=1
 if o[-1][0].isdigit() and o[-1].split()[1]==str(b):
  o[-1]=str(n+int(o[-1].split()[0]))+' '+str(b)
 else:o.append(str(n)+' '+str(b))
Path('out/capture.keys').write_text('\n'.join(o)+'\n')
