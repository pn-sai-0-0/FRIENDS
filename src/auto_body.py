# Three-wheel taxi. Nose is -Y, in metres. The driver and handlebars
# use the matching seat datum in cabin.py. Keep the footwell clear.
group('RICK')
roofCloth='21232b'
paintY='efa91d'
seal='171b22'
def auto_ring(z,w,a,b,r):
 return [(x*w,y,z) for x,y in [(-.66,a),(.66,a),(.864,a+.12*r),(.965,a+.44*r),(1,a+r),(1,b-r),(.96,b-r*.41),(.87,b-r*.098),(.64,b),(-.64,b),(-.87,b-r*.098),(-.96,b-r*.41),(-1,b-r),(-1,a+r),(-.965,a+r*.44),(-.864,a+r*.12)]]
def auto_shell(rows,col,material=0):
 last=[]
 for row in rows:
  line=auto_ring(*row)
  if last:
   for j in range(16):face([last[j-1],last[j],line[j],line[j-1]],col,material)
  else:
   for j in range(2,16):face([line[0],line[j],line[j-1]],col,material)
  last=line
 for j in range(2,16):face([line[0],line[j-1],line[j]],col,material)
 return last
auto_shell([(.307,.6,-1.214,1.18,.23),(.409,.728,-1.25,1.268,.26),(.51,.732,-1.218,1.25,.26)],seal)
auto_shell([(.509,.742,.203,1.259,.242),(.622,.759,.158,1.293,.196),(.936,.746,.166,1.296,.15),(1.132,.718,.173,1.235,.146)],paintY)
auto_shell([(.456,.696,-1.312,-.977,.128),(.62,.726,-1.397,-.963,.183),(.966,.696,-1.371,-.966,.192),(1.127,.656,-1.261,-.975,.137)],paintY)
auto_shell([(1.112,.672,-1.279,-.974,.113),(1.154,.654,-1.243,-.961,.115)],'292b30',14)
# Rounded canvas hood, contrasting piping and vertical seams.
auto_shell([(1.733,.743,-1.145,1.233,.22),(1.802,.763,-1.18,1.253,.248),(1.88,.708,-1.106,1.192,.261),(1.937,.564,-.988,1.09,.227),(1.949,.312,-.904,.976,.152)],roofCloth,14)
for z,w,a,b in [(1.751,.749,-1.161,1.249),(1.781,.765,-1.184,1.255),(.575,.76,.15,1.296)]:
 r=auto_ring(z,w,a,b,.222 if z>1 else .133)
 for j in range(16):tube(r[j-1],r[j],.009,('9b835c' if z>1.77 else seal),5)
# Rear curtain with clear stitched-in quarter window. The yellow tail
# panel is below the window, with separate lenses and stamped vents.
for z,h in [(1.182,.201),(1.683,.172)]:box(0,1.224,z,1.216,.042,h,roofCloth,f=14)
for s in (-1,1):
 box(s*.551,1.224,1.437,.118,.043,.344,roofCloth,f=14)
 box(s*.702,.705,1.437,.066,1.082,.694,roofCloth,f=14)
 tube((s*.697,1.132,1.103),(s*.697,1.132,1.769),.109,roofCloth,12,f=14)
 tube((s*.68,.174,.538),(s*.68,.174,1.755),.034,iron,10)
 tube((s*.721,.192,1.093),(s*.721,.192,1.761),.018,'b9996c')
 tube((s*.711,.196,1.089),(s*.712,1.156,1.089),.015,seal)
 for n in range(4):oval(s*.74,.276+n*.26,1.111,.009,.013,.013,'ab9f85')
 box(s*.524,1.298,.849,.161,.043,.278,seal)
 for n,color in enumerate(['e3e0cd','ac2526','dd4f1d']):
  box(s*.524,1.326,.767+n*.086,.139,.026,.073,color,f=5 if n==1 else 0)
  for i in range(4):box(s*.524,1.343,.74+n*.086+i*.016,.124,.006,.005,'a06345')
 tube((s*.57,1.207,.341),(s*.57,1.334,.394),.038,seal)
for y in [1.251]:
 for z in [1.278,1.601]:tube((-.51,y,z),(.51,y,z),.014,'887f68')
 for x in [-.494,.494]:tube((x,y,1.28),(x,y,1.6),.014,'887f68')
face([(-.498,1.223,1.28),(-.498,1.223,1.605),(.498,1.223,1.605),(.498,1.223,1.28)],glass,2)
tube((-.681,1.344,.42),(.681,1.344,.42),.039,'7e7972',10)
for i in range(4):
 box(0,1.309,.644+i*.04,.631,.025,.023,seal)
 box(0,1.327,.653+i*.04,.615,.017,.006,'b87c1a')
origin(0,0,0,pi)
plate(-1.313,.943,.496,.123,-1)
sign(0,-1.258,1.181,.683,.096,'CHENNAI    •    AUTO','242423','efd994')
origin()
# Curved windscreen, rubber seals, single wiper arm and front suspension.
for i in range(12):
 def shield(q,up):return ((q-6)*.1,(-1.265+.1*((q-6)/6)**2)+up*.136,1.146+up*.603)
 face([shield(i,0),shield(i+1,0),shield(i+1,1),shield(i,1)],glass,2)
 for j in (0,1):tube(shield(i,j),shield(i+1,j),.026,seal)
for i in (0,12):
 tube(shield(i,0),shield(i,1),.05,paintY,9)
for s in (-1,1):
 tube((s*.713,-.987,.58),(s*.713,.234,.58),.025,'a8a395')

 tube((s*.44,-1.338,.886),(s*.44,-1.417,.886),.125,seal,18)
 tube((s*.44,-1.419,.886),(s*.44,-1.431,.886),.105,'ced1c5',18)
 tube((s*.44,-1.431,.886),(s*.44,-1.435,.886),.083,'efdeab',18,f=5)
 box(s*.474,-1.367,1.059,.159,.032,.053,'ed6815',f=5)
 tube((s*.613,-1.15,1.313),(s*.846,-1.011,1.458),.016,iron)
 oval(s*.853,-1.003,1.48,.086,.047,.109,seal,14)
 oval(s*.853,-.968,1.48,.071,.019,.093,'888e97',14)
# Fare plate, permit and a narrow dash with two switches, a speed dial and meter.
box(0,-1.411,.741,.48,.023,.135,'2c2c2f')
plate(-1.431,.741,.469,.122,-1)
box(0,-1.412,1.01,.385,.04,.137,'deb126')
sign(0,-1.436,1.01,.361,.123,'AUTO','fbb638','192336')
box(0,-.97,1.036,1.196,.064,.17,'26292d')
for s in (-1,1):
 for q in range(4):box(.141*s,-.927,.995+q*.023,.084,.014,.009,'6e6b69')
box(.342,-1.082,1.227,.238,.139,.174,'343331')
box(.342,-1.006,1.232,.209,.017,.091,'101d23')
sign(.342,-1.16,1.227,.202,.118,'METER','222324','d7bd61')
origin(0,0,0,pi)
sign(-.293, .991,1.238,.091,.049,'km/h','21281f','a9e595')
origin()
for x in [.302,.347,.392]:box(x,-.991,1.176,.027,.009,.013,'b83429' if x<.34 else 'babeba')
