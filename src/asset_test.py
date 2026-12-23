"""Verify the asset layout expected by initGL, without trusting the generator."""
import re,struct,math
from pathlib import Path
from PIL import Image
h=Path('assets.h').read_text()
faces=re.search(r'enum \{(.*?)\}',h).group(1).split(',')
ranges=[tuple(map(int,p)) for p in re.findall(r'\{(\d+),(\d+)\}', h.split('static const int meshes[][2]=')[1].split(';')[0])]
assert len(faces)==len(ranges)
sizes=dict(zip(faces,ranges))
vertices=int(re.search('#define VERTS (\\d+)',h).group(1))
blob=Path('../Beach.dat').read_bytes()
assert len(blob)==int(re.search('#define FILESIZE (\\d+)',h).group(1))
n=0
for name,(start,count) in sizes.items():
 assert count and count%3==0 and start==n, name
 n+=count
assert n==vertices
crowns=[float(x[:-1]) for x in re.search(r'float crowns\[\]=\{([^}]+)',h).group(1).split(',')]
assert len(crowns)==16
for i in range(16):
 a,b=sizes['FACE'+str(i)]
 assert abs(max(struct.unpack_from('<f',blob,k*24+8)[0] for k in range(a,a+b))-crowns[i])<.000001
 for tag in ['FACE','LOFACE']:
  start,count=sizes[tag+str(i)]
  assert faces.index(tag+str(i))==faces.index(tag+'0')+i
  coords=[]
  for off in range(start*24,(start+count)*24,24):
   x,y,z=struct.unpack_from('<fff',blob,off)
   assert math.isfinite(x+y+z) and abs(x)<.2 and abs(y)<.25 and 1.4<z<1.95,(i,tag,x,y,z)
   if blob[off+19]==18:
    u,v=struct.unpack_from('<HH',blob,off+20)
    assert u//16384==i%4 and v//16384==i//4,(u,v,i)
    coords.append((u,v))
  assert len(coords)>512
 assert sizes['LOFACE'+str(i)][1]<sizes['FACE'+str(i)][1]
print('PASS 16 close and 16 distant head meshes, finite coordinates, correct UV cell per identity')
offset=vertices*24+2048*4096*3+1024*512
for layer in [Path('detail.bin').read_bytes(),Path('sunlight.bin').read_bytes(),Image.open('people.png').convert('RGBA').tobytes()]:
 assert blob[offset:offset+len(layer)]==layer
 offset+=len(layer)
assert offset==len(blob)
print('PASS',len(sizes),'mesh ranges,',n//3,'triangles in asset file, material data, cloud lookup and face atlas verified')

from hashlib import sha256
base=int(re.search(r'#define FIRST_REGISTRATION (\d+)',h).group(1))
atlas=Image.frombytes('RGB',(2048,4096),blob[vertices*24:vertices*24+2048*4096*3])
plates=set()
for i in range(base,base+14):
 x,y=(i%4)*512,(i//4)*128
 assert y+128<=atlas.height
 crop=atlas.crop((x,y,x+512,y+128));plates.add(sha256(crop.tobytes()).digest())
assert len(plates)==14
for part in ['RICK','SEDAN','HATCH','SUV','VAN','COUPE']:
 start,count=sizes[part]
 assert blob[start*24+19:(start+count)*24:24].count(27)==12
print('PASS 14 distinct plates, front and rear UV assignment on all six vehicle bodies')

for vehicle,part in enumerate(['RICKGLASS','SEDANPANE','HATCHPANE','SUVPANE','VANPANE','COUPEPANE']):
 start,count=sizes[part]
 front=[]
 for n in range(start,start+count,3):
  tri=[struct.unpack_from('<fff8xHH',blob,k*24) for k in range(n,n+3)]
  assert len({v[3] for v in tri})==1
  if tri[0][3]:
   assert abs(tri[0][3]/65535-(.25 if vehicle==0 else .50))<.0001
   assert all(v[1]<0 for v in tri)
   front.extend(tri)
 assert len(front)>=6 and max(v[4]/65535 for v in front)>.55
 assert max(v[0] for v in front)>.51 and min(v[0] for v in front)<-.51
print('PASS six calibrated windscreens, front pane tags and sloped heights')

# Verify that the street's sky visibility field contains the actual buildings.
field=Path('sunlight.bin').read_bytes()
assert len(field)==4096*1152*4
def strip_visibility(x):
 return sum(field[4*(int((x+11)/.171875)*4096+int((y+122)/.15625))+3] for y in range(-111,-38))/73
road,wall=strip_visibility(0),strip_visibility(-8)
assert road>wall+45 and wall>30
print('PASS open road and shaded facade sky visibility, means on 0 to 255 scale',road,wall)
