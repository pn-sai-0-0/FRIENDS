# Dimensions in metres, expressed in body coordinates (+x right, +y forward).
# A single seat datum drives meshes, rig, restraints, controls & eye position.
seatData=[(0,.364,.795,.00),(.377,.046,.452,.907),(.359,.113,.502,.919),(.404,.141,.633,1.06),(.416,.395,.763,1.04),(.375,-.022,.392,.832)]
Path('seat_dims.h').write_text('static const float seats[6][4]={'+','.join('{'+','.join(str(float(a))+'f' for a in row)+'}' for row in seatData)+'};\n')
rubber='17191c';trim='363a3f';stitch='b9ada0';nickel='b6bfbd'
def slab(x,y,z,w,d,h,co,flag=14,rounding=.12):
 pts=[]
 for dz,k in [(-.5,.81),(-.35,.99),(.24,1),(.49,.89)]:
  pts0=[]
  for a in range(16):
   t=tau*a/16
   f=lambda x:(1 if x>=0 else -1)*abs(x)**.39
   pts0.append((x+f(cos(t))*w*.5*k,y+f(sin(t))*d*.5*k,z+dz*h))
  if pts:
   for j in range(16):face([pts[j-1],pts[j],pts0[j],pts0[j-1]],co,flag)
  else:
   for j in range(2,16):face([pts0[0],pts0[j],pts0[j-1]],co,flag)
  pts=pts0
 for j in range(2,16):face([pts[0],pts[j-1],pts[j]],co,flag)
def chair(x,y,z,c):
 slab(x,y+.108,z-.138,.485,.495,.141,c)
 # Contoured side bolsters, head restraint, twin steel posts and stitched seams.
 slab(x,y-.162,z+.202,.492,.149,.608,c)
 slab(x,y-.082,z+.193,.334,.045,.508,'404348')
 for s in [-1,1]:
  slab(x+s*.198,y-.076,z+.181,.079,.145,.511,c)
  tube((x+s*.154,y-.021,z+.018),(x+s*.154,y-.021,z+.413),.002,stitch,5)
  tube((x+s*.061,y-.166,z+.425),(x+s*.061,y-.166,z+.603),.009,nickel,7)
  box(x+s*.198,y-.012,z-.015,.035,.064,.079,trim)
  box(x+s*.198,y-.012,z+.026,.028,.057,.011,'a44b35')
 slab(x,y-.165,z+.627,.269,.143,.209,c)
for t,((x0,y,h,belt),nm) in enumerate(zip(seatData,['RICK']+[model[0] for model in models])):
 group('INSIDE'+nm)
 origin(0,0,0,pi)
 if t==0:
  chair(0,y,h,'372a27')
  tube((0,y+.522,.724),(0,y+.488,h+.308),.028,rubber,9)
  group('HANDLEBAR')
  origin(0,-y-.468,-h)
  tube((-.259,y+.468,h+.308),(.259,y+.468,h+.308),.016,nickel,10)
  for side in [-1,1]:
   tube((side*.154,y+.468,h+.308),(side*.266,y+.468,h+.308),.024,rubber,10)
  tube((0,y+.472,h+.351),(0,y+.436,h+.351),.079,rubber,24)
  tube((0,y+.436,h+.351),(0,y+.434,h+.351),.069,'364149',24)
  for n in range(13):
   phi=n*4.26/12-.56
   box(.057*cos(phi),y+.431,h+.351+.057*sin(phi),.005,.003,.005,'e1e2c4',f=5)
  for s in (-1,1):
   box(s*.13,y+.469,h+.312,.045,.053,.059,rubber)
   box(s*.13,y+.438,h+.324,.023,.018,.014,'ca5738')
   tube((s*.148,y+.473,h+.311),(s*.219,y+.513,h+.321),.005,nickel)
   tube((s*.219,y+.513,h+.321),(s*.269,y+.513,h+.321),.005,nickel)
  handleMesh=groups.pop("HANDLEBAR")
  continue
 _,L,W,H,_,_,front,_,_,back,_=models[t-1]
 w=W/2
 suede=['24282a','253339','483935','262b31','482e23'][t-1]
 # A real footwell. There is no solid slab through the occupants.
 floor=max(.121,h-.44)
 box(0,.05,floor,w*1.897,L*.755,.074,'16191d')
 for side in (-1,1):chair(x0*side,y-(.125 if side<0 else 0),h,suede)
 # These panels are removed in the cutaway camera only.
 group(nm)
 for side in (-1,1):
  # Interior door panel with grab handle, belt rail and latch.
  box(side*(w-.077),y,(belt+floor)/2,.049,1.12,belt-floor-.04,'1c2025')
  box(side*(w-.133),y+.072,h+.129,.11,.52,.052,'4a4643')
  tube((side*(w-.147),y+.08,h+.22),(side*(w-.147),y+.204,h+.223),.012,nickel,7)
 group('INSIDE'+nm)
 if t!=5:
  slab(0,y-.789,h-.114,w*1.7,.46,.143,suede)
  slab(0,y-1.04,h+.207,w*1.7,.157,.525,suede)
  for s in (-1,1):slab(s*x0,y-1.061,h+.546,.235,.109,.182,suede)
 box(0,y-.12,h-.054,.184,.677,.215,rubber)
 slab(0,y-.116,h+.061,.171,.423,.088,suede)
 # One instrument cluster on the right, switchgear and centre stack.
 group(nm)
 top=min(h+.381,belt+.017)
 slab(0,y+.826,top-.115,w*1.793,.401,.254,'24262c')
 box(0,y+.623,top-.066,w*1.672,.016,.012,'8b8275')
 box(0,y+.602,top-.032,.249,.029,.152,rubber)
 box(0,y+.586,top-.032,.224,.009,.125,'273a45')
 for j in range(4):
  box(-.063,y+.58,top-.071+.025*j,.043+j*.012,.007,.007,'81d1d9',f=5)
 for sx in [-1,1]:
  box(sx*(w-.255),y+.616,top-.119,.124,.027,.065,rubber)
  for i in range(3):box(sx*(w-.255),y+.601,top-.135+.017*i,.115,.011,.004,'777b81')
  tube((x0+sx*.068,y+.619,top-.015),(x0+sx*.068,y+.601,top-.015),.062,rubber,16)
  for i in range(30):
   b=i*4.38/29-.67
   box(x0+sx*.068+.048*cos(b),y+.598,top-.015+.048*sin(b),.0027,.003,.006 if i%5==0 else .0022,'e5e5c9',f=5)
  tube((x0+sx*.068,y+.589,top-.015),(x0+sx*.068,y+.596,top-.015),.008,'cfb990',10)
  for k0 in range(36):
   def dpt(a):return (x0+sx*.068+.062*cos(a),y+.596,top-.015+.062*sin(a))
   tube(dpt(k0*tau/36),dpt((k0+1)*tau/36),.0021,'808083',5,f=26)
 for a in (-.086,-.041,.037,.089):
  tube((a,y+.59,top-.15),(a,y+.572,top-.15),.016,'61686c',14)
  tube((a,y+.57,top-.15),(a,y+.565,top-.15),.012,'272830',16)
 for j0 in range(6):box(.087,y+.58,top-.084+j0*.019,.023,.011,.006,'54888d',f=5)
 for j0 in range(42):box(j0*.017-.35,y+.626,top-.108,.012,.013,.004,'aea487')

 tube((x0,y+.682,h+.213),(x0,y+.489,h+.31),.043,rubber,10)
 tube((0,y+.321,h-.11),(0,y+.299,h+.097),.014,nickel)
 oval(0,y+.295,h+.105,.029,.026,.034,trim)
 for s in [-1,1]:
  box(x0+s*.1,y+.668,floor+.141,.075,.021,.105,trim)
 # Rear-view mirror, visor mounts and glass gasket.
 box(0,y+.404,H-.154,.228,.048,.068,trim)
 box(0,y+.378,H-.154,.207,.006,.053,'758997')
 tube((0,y+.405,H-.151),(0,y+.401,H-.035),.009,rubber)
origin()
group('STEER')
for i in range(44):
 def rim(a):return (.171*cos(a),0,.171*sin(a))
 tube(rim(i*tau/44),rim((i+1)*tau/44),.017,'151719',8)
for i in range(96):
 a=tau*i/96
 tube((.16*cos(a),-.014,.16*sin(a)),(.16*cos(a+.033),-.014,.16*sin(a+.033)),.00123,'988977',4)
for side in [-1,1]:
 tube((side*.023,0,.004),(side*.161,0,.018),.023,trim,8,.017)
 tube((side*.011,0,-.023),(side*.055,0,-.158),.014,nickel,6)
tube((0,-.032,0),(0,.055,0),.058,rubber,18)
tube((0,-.035,0),(0,-.034,0),.022,nickel,14)
group('RESTRAINT')
box(0,0,.5,.046,.008,1.,'1a1d22',f=14)
for s in [-1,1]:box(s*.019,-.004,.5,.002,.002,1.,'65666b')
group('BUCKLE')
box(0,0,0,.054,.031,.069,'232529')
box(0,.017,.011,.04,.004,.031,'b94830')

origin()

group('HANDSET')
slab(0,0,0,.083,.013,.163,'191922',0)
box(0,-.007,.002,.075,.002,.146,'407181',f=5)
for j in range(4):box(0,-.008,.04-.025*j,.062,.001,.017,'e8dcb8',f=5)
box(0,.007,0,.077,.002,.15,'184345')
for h0 in [.048,.064]:tube((-.025,.008,h0),(-.025,.012,h0),.007,rubber,10)
for i in [-1,1]:
 group('BARR' if i>0 else 'BARL')
 oval(0,-.017,.018,.046,.025,.023,skin,16,6)
 oval(i*.003,-.027,-.001,.032,.023,.028,skin,14,6)
 for j in range(4):
  x=i*(j-1.5)*.018
  tube((x,-.014,.027),(x,.019,.024),.011,skin,9,.01,6)
  oval(x,.019,.024,.010,.011,.011,skin,10,6)
  tube((x,.019,.024),(x,.026,-.004),.01,skin,10,.009,6)
  tube((x,.026,-.004),(x,.007,-.022),.009,skin,9,.007,6)
 tube((-i*.02,-.03,.014),(-i*.039,-.003,-.022),.013,skin,9,.009,6)
 group('GRIPR' if i>0 else 'GRIPL')
 oval(i*.006,-.019,0,.028,.026,.042,skin,15,6)
 oval(i*.013,.003,0,.018,.019,.038,skin,15,6)
 for k in range(4):
  z=.029-.018*k
  tube((i*.014,.002,z),(i*.021,.025,z-.001),.009,skin,8,.008,6)
  tube((i*.021,.025,z-.001),(-i*.006,.034,z-.003),.008,skin,8,.007,6)
  tube((-i*.006,.034,z-.003),(-i*.022,.021,z-.007),.007,skin,6,.005,6)
 tube((i*.012,-.015,.024),(-i*.021,-.007,.042),.012,skin,7,.009,6)

groups["HANDLEBAR"]=handleMesh
origin()
group('SPEEDARM')
tube((0,0,0),(-.042,0,-.025),.003,'eb6433',7,f=5)
# A real seven-segment display. Segments lie in the XZ plane.
segments=[(-.014,0,.026,.014,0,.026),(.014,0,.026,.014,0,0),(.014,0,0,.014,0,-.026),
          (.014,0,-.026,-.014,0,-.026),(-.014,0,-.026,-.014,0,0),(-.014,0,0,-.014,0,.026),(-.014,0,0,.014,0,0)]
for k,mask in enumerate([63,6,91,79,102,109,125,7,127,111]):
 group('DIAL'+str(k))
 for j,ab in enumerate(segments):
  if mask&(1<<j):tube(ab[:3],ab[3:],.0027,'89ce79',5,f=5)
