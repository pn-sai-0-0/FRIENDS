# South promenade. Dimensions in metres, street bends west around the harbour.
state=R.getstate();R.seed(8072)
group('Sealine')
def road(s):return -.0055*max(0,s-12)**2
def slope(s):return max(0,s-12)*.011
def local(s,dx=0,z=0):origin(road(s)+dx,-34-s,z,-atan(slope(s)))
def spot(s,x,z):return road(s)+x,-34-s,z
def strip(s,a,b,z,w,c,k=0):
 if b<a:a,b,z,w=b,a,w,z
 face([spot(s+.8,a,z),spot(s+.8,b,w),spot(s,b,w),spot(s,a,z)],c,k)
origin()
exec(Path("breakwater.py").read_text())
for n in range(162):
 s=n*.8
 strip(s,-4.3,4.3,0,0,'706960',1)
 for t in (-1,1):
  strip(s,t*.042,t*.126,.004,.004,'ffbc1d',1);strip(s,t*3.991,t*4.064,.004,.004,'eee8d4',1)
  strip(s,4.29*t,4.31*t,0,.137,'a09283');strip(s,4.303*t,4.51*t,.139,.139,pick(['928e83','b6ac99','aba69a']))
 strip(s,-10.4,-4.3,.128,.128,'b29f89');strip(s,4.3,8.35,.128,.128,'b9a990')
 strip(s,8.305,8.335,-2.2,.412,'9b846f');strip(s,8.31,8.8,.416,.416,'cec1a9');strip(s,8.8,8.84,.42,-2.71,'6d6d66')
 if n%3==0:
  scree(s)
  for j in range(5):
   boulder(road(s)+rand(9.1,11.42),-34-s-.49*j,-2.43,rand(1.43,2.57),rand(.65,1.28),pick(['625e58','5d5652','978678','4e4841']))
box(45,-116,-1.96,364,164,.22,'165972',f=4)
for i in range(17):
 origin(rand(18,93),rand(-149,-39),-1.92,rand(-1.4,1.3))
 for t in (-1,1):
  def keel(n,q):
   a=n/10
   return t*(.21+.67*q)*sin(pi*a)**.68,(a-.5)*5.19,.61*q+.285*(a*2-1)**2
  for j in range(10):
   for z,h,c in [(0,.52,'285352'),(.52,.86,'225287' if i%2 else 'b24c28'),(.86,1,'ffdda6')]:
    face([keel(j,z),keel(j+1,z),keel(j+1,h),keel(j,h)],c)
 for j in (-1,0,1):box(0,j*1.26,.49,1.58-.38*abs(j),.45,.08,'714c30')
 cyl(0,-.58,.35,2.43,.035,'583e29',7)
 face([(0,-.58,2.78),(0,-.58,2.52),(.489,-.43,2.38)],pick(['d54921','ffbb2b','218665']))
def arch(x,z,r,c):
 def pt(i,b,d):return (x+b*cos(i*pi/15),d,z+b*sin(i*pi/15))
 for i in range(15):
  for ri in (r,r+.16):
   face([pt(i,ri,-.43),pt(i+1,ri,-.43),pt(i+1,ri,.02),pt(i,ri,.02)],c)
  face([pt(i,r,-.431),pt(i,r+.16,-.431),pt(i+1,r+.16,-.431),pt(i+1,r,-.431)],c)
  face([(x,-.14,z),pt(i,r,-.14),pt(i+1,r,-.14)],'252f33',2)
  if not i%2:tube((x,-.18,z),pt(i,r,-.18),.018,'282a24',5)
 box(x,-.31,z+r+.078,.218,.454,.26,c)
exec(Path("shopfront.py").read_text())
def building(i,s):
 vertices=groups["Sealine"]
 col=['ad967c','d4c9b5','b16247','b19d74','a6b1b3','788982','e4c7a9','996255','d4b78c','bb8458','dbccaa','d6ad86','ac6939'][i]
 style=[2,1,0,3,0,2,3,1,0,2,1,3,0][i]
 trim=['c6bfa7','d5c4a6','d6cbbb','b1aaa0'][style]
 floors=[3,2,4,3,3,2,3,4,3,2,2,3,4][i]
 H=floors*3.72;w=9.93*sqrt(1+slope(s)**2)
 origin(road(s)-7.94,-34-s,0,pi/2-atan(slope(s)))
 box(0,4.52,H/2,w,8.91,H,col)
 box(0,-.051,.29,w,.246,.58,'706458')
 for j in range(floors):
  low=j*3.72
  for dz,hh,dd in [(3.367,.085,.53),(3.456,.1,.725),(3.565,.123,.919),(3.692,.129,.737)]:
   box(0,-.11,low+dz,w+.025,dd,hh,trim)
  for b in [-1,0,1]:
   curved=style==2 or (style==1 and not j) or (style==0 and j==floors-1)
   x=b*w/3;r=(.91 if style==3 else 1.033)*w/10
   sill=low+(.22 if not j else .628);top=low+(2.013 if curved else 2.894);mid=(sill+top)/2
   wood=pick(['292e2b','473c32','202625','32413a'])
   glass0=pick(['20272f','303a3b','192023','222a2a'])
   box(x,-.02,mid,r*2,.15,top-sill,'272622')
   # Each pane carries normalized coordinates for view-dependent rooms.
   box(x,-.115,mid,r*1.933,.103,top-sill,glass0)
   firstPane=len(vertices)
   face([(x-r*.967,-.179,sill),(x+r*.967,-.179,sill),(x+r*.967,-.179,top),(x-r*.967,-.179,top)],glass0,37)
   for n0,(u,v) in enumerate([(0,0),(1,0),(1,1),(0,0),(1,1),(0,1)]):
    vertices[firstPane+n0]=(*vertices[firstPane+n0][:6],i*12+j*3+b+1,*vertices[firstPane+n0][7:10],u,v)
   for t in (-1,1):
    a=x+t*(r+.086)
    box(a,-.165,mid,.184,.454,top-sill,trim)
    box(a,-.405,mid,.079,.057,top-sill,'b2a68f')
    box(a,-.213,top-.066,.34,.52,.128,trim)
    box(a,-.215,top-.187,.271,.473,.066,trim)
    box(a,-.232,sill+.128,.271,.506,.271,trim)
   for d in (-.54,0,.54):box(x+r*d,-.204,mid,.047,.091,top-sill,wood)
   for z in (.29,.7):box(x,-.202,sill+(top-sill)*z,r*1.984,.087,.046,wood)
   if curved:arch(x,top,r,trim)
   else:
    box(x,-.198,top+.114,2*r+.419,.75,.151,trim);box(x,-.116,top+.231,2*r+.21,.46,.06,'978978')
   box(x,-.216,sill-.061,2*r+.44,.53,.136,trim)
   if j and (style==2 or j%2==1 and style!=3):
    box(x,-.443,sill-.167,2*r+.347,.967,.152,trim)
    for z in [0,.125,.75,.83]:box(x,-.869,sill+z,2*r+.292,.043,.051,'202322')
    for n in range(15):
     X=x+(n/7-1)*(r+.114)
     box(X,-.871,sill+.41,.022,.026,.832,'24231f');box(X,-.871,sill+.377,.042,.041,.134,'393738')
    for d in [-1,1]:box(x+d*(r+.12),-.55,sill+.817,.047,.71,.044,'282727')
    if (i+b+j)%3==1:
     box(x-.21,-.56,sill+.04,.88,.45,.36,'85422b')
     for d in [-1,0,1]:tuft((x-.21+d*.35,-.817,sill+.39),.39,64,(i+j)%2==0)
   if not j:displayBay(i,b,x,r,top,style)
   if style==3 and not j:
    for m0 in range(20):box(x,-.229,sill+m0*.133,2*r,.064,.129,'686961')
   if j and style==1:
    for side in [-1,1]:
     x0=x+side*r*.78
     for m0 in range(16):box(x0,-.28,sill+.102+m0*.136,r*.38,.125,.111,'36493d')
  if not j and style==1:
   box(0,-.52,3.16,w-.17,1.161,.168,'514f49')
   for t in range(17):box(w*(t-8)/17,-1.09,2.944,w/17,.124,.355,'99371f' if t%2 else 'c9b9a1')
  if j and style in (0,3) and j%2:
   for t in [-1,1]:
    x=t*w*.18
    box(x,-.369,low+1.077,.97,.81,.67,'a6a698')
    for m in range(8):box(x,-.787,low+.844+.068*m,.87,.042,.041,'384348')
 for side in [-1,1]:
  x=side*(w*.5-.232)
  if style%2:
   for j in range(int(H/.47)):box(x,-.17,.23+j*.47,.418,.49,.439,trim)
  else:cyl(x,-.18,0,H,.144,trim,12)
  tube((x-side*.391,-.309,.19),(x-side*.391,-.309,H+.42),.051,'574e41',9)
  for k in range(floors*2):box(x-side*.391,-.286,.72+k*1.86,.139,.282,.088,'38342e')
 box(0,0,H+.281,w,.29,.58,col);box(0,0,H+.574,w+.158,.53,.079,trim)
 for j in range(8):box((j-3.5)*w/8,-.137,H+.292,.164,.392,.539,trim)
 if i%2:
  for q in [-2,2]:
   cyl(q,1.32,H,.344,.878,'666253',15);cyl(q,1.32,H+.34,1.45,.762,'323034',15)
  cyl(-3,1.87,H,3.1,.029,iron)
 if i%3!=1:
  txt,c=[('கடற்கரை','244a41'),('CORAL  LODGE','753723'),('RAVI   PRESS','523827'),('MADRAS   SILKS','733124'),('மீன் சந்தை','23555a'),('PORT  ROAD','303f56'),('அஞ்சலகம்','a72927'),('SOUTHERN  ARTS','543427'),('MARINE  HOUSE','254454')][i-i//3-(i%3==2)]
  z=3.76 if i%3==0 else 3.282
  box(-2.7,-.728,z,3.154,.161,.674,'2e2823');sign(-2.7,-.824,z,3.04,.57,txt,c)
  for u in (-3.8,-1.62):tube((u,-.68,z+.262),(u,-.16,z+.55),.023,iron)
for i in range(13):building(i,4.69+i*9.8)
for i in range(18):
 s=1.93+i*7.14+rand(-.65,.65)
 local(s,5.53);palm(rand(5.84,10.4))
 wall(0,0,1.08,1.08,.67)
 color=pick(['81503a','a1927b','826259','857867'])
 cyl(0,0,.129,.534,.57,color,18,.682);cyl(0,0,.642,.079,.698,'b7ad91',18)
 for j in range(87):
  a=j*2.39996;l=rand(.217,.816);z=rand(.861,1.43);u,v=cos(a),sin(a)
  def leaf2(t,k):
   return .21*u+t*l*u-.052*k*v,.21*v+t*l*v+.052*k*u,.71+(z-.71)*sin(t*2.426)
  c=pick(['3d4817','334a1b','49571c','445f21'])
  for q in (0,.25,.5):face([leaf2(q,-1),leaf2(q,1),leaf2(q+.25,1),leaf2(q+.25,-1)],c,15)
  face([leaf2(.75,-1),leaf2(.75,1),leaf2(1,0)],c,15)
for i in range(11):
 s=3.+i*11.9
 for side in (-1,1):
  local(s+side*1.75,side*(7.88 if side>0 else 4.71))
  wall(0,0,.41,.41,5);color='282e2e'
  for z,h,r0,r1 in [(.121,.314,.192,.177),(.435,.058,.183,.171),(.49,.57,.131,.119),(1.06,.19,.126,.072),(1.25,3.13,.068,.049),(4.38,.314,.174,.106)]:
   cyl(0,0,z,h,r0,color,10,r1)
  for z0 in (.218,.46,.841,1.072,1.21,4.29,4.4,4.49):cyl(0,0,z0,.051,.081 if z0>1.13 else .144,'474135',10)
  cyl(0,0,4.696,.468,.139,'f3d7a1',6,.22,5);cyl(0,0,5.15,.128,.281,color,6,.115);cyl(0,0,5.273,.183,.115,color,6,.017)
  for j in range(6):
   a=pi*j/3;tube((.139*cos(a),.139*sin(a),4.69),(.229*cos(a),.229*sin(a),5.168),.017,color,5)
 if i<10:
  origin()
  for j in range(3):
   def wire(t):return spot(s+t*11.9-1.75,-4.75-j*.14,4.29-.09*j-2.23*t*(1.-t))
   for q in range(15):tube(wire(q/15),wire((q+1)/15),.011,'191b1e',4)
origin()
for i in range(60):
 s=i*2.12
 tube(spot(s,8.44,.976),spot(s+2.12,8.44,.976),.036,'434e50')
 tube(spot(s,8.44,.409),spot(s,8.44,.976),.036,'3b4142');tube(spot(s,8.44,.61),spot(s+2.12,8.44,.61),.018,'414b50',5)
for t in [-3,-1,1,3]:
 local(85,t);box(0,0,.33,1.97,.63,.66,'b4aa92')
 for j in range(7):box((j-3)*.274,.331,.395,.254,.036,.352,'d15128' if j%2 else 'ece4cb')
for t in [8.72,34.52,67.54]:
 local(t,6.04);wall(0,0,.16,.16,3.12)
 cyl(0,0,.139,2.94,.047,iron,9);box(0,0,2.691,.812,.093,.894,'2b353b');box(0,.06,2.691,.758,.054,.84,'d3cbb6')
 for side in [-1,1]:tube((0,.098,2.955),(.239*side,.098,2.711),.038,iron,6)
 box(0,.101,2.671,.069,.042,.569,iron)
for t in [15.64,27.33,52.06,76.49]:
 local(t,7.71);wall(0,0,.68,1.82,.94)
 for j in range(4):box(-.219+j*.14,0,.57,.12,1.81,.068,'875232')
 for j in range(3):box(.223,0,.68+j*.112,.065,1.81,.09,'875232')
 for j in [-.64,.64]:box(0,j,.31,.39,.114,.48,iron);box(.202,j,.732,.055,.06,.446,iron)
origin()
box(29,-160,-1.13,126,17,2.81,'7f786e')
for i in range(83):
 x=-29+i*1.45;box(x,-151.39,-.521,.22,.52,1.98,'595657')
 if i%2:box(x,-151.04,-.387,.342,.409,1.55,'222528')
for i in range(22):
 x=-29+5.86*i;y=-155.96+rand(-1.9,1.2)
 if i%4==3:continue
 for k in range(R.randint(1,3)):
  z=1.28+k*2.32;co=pick(['984023','28374b','7c7468','3e6960','95422f','544a4c','5c6a6b'])
  box(x,y,z,5.716,2.25,2.232,co)
  for a in (-1,1):box(x,y+1.158,z+1.038*a,5.715,.108,.094,'393b3b')
  for n in range(14):box(x+(n-6.5)*.394,y+1.13,z,.11,.123,2.116,co)
for j in range(16):
 X=-38+j*9.455;Y=rand(-188,-166);H=rand(4.4,10.3);W=rand(6.7,9.3)
 box(X,Y,H/2,W,11,H,pick(['959489','786d5c','55616a','a9735b']))
 for s in (-1,1):
  face([(X,Y+5.55,H+2.03),(X+s*W/2,Y+5.55,H),(X+s*W/2,Y-5.55,H),(X,Y-5.55,H+2.03)],'676260')
  face([(X,Y+5.49,H+2.03),(X+s*W/2,Y+5.49,H),(X,Y+5.49,H)],'625f5b')
  for k in range(int(H//2.48)):
   for a in (1,2):box(X+s*(a*1.49-.52),Y+5.56,1.51+k*2.32,1.188,.121,1.188,'252c34')
 if j%4==1:
  for k in range(6):cyl(X,Y-3,H+1.5+k*1.09,1.13,.631-.046*k,'b5a388' if k%2 else '924338',9)
for X,Y,H in [(-15,-153,12),(12,-155,14.5),(53,-162,15)]:
 for a in (-1,1):
  for b in (-1,1):tube((X+a*3.6,Y+b*3.9,0),(X+a*1.12,Y+b*1.12,H),.243,'88512b',6)
  tube((X-6,Y+a,H),(X+14,Y+a,H+6),.227,'a55a33')
  tube((X,Y,H+6),(X+13,Y+a,H+6),.065,iron)
  tube((X-6,Y+a,H),(X,Y,H+6),.074,iron)
  for j in range(13):
   x=X-6+20*j/13;z=H+6*j/13
   tube((x,Y+a,z),(x+.79,Y+a,z+1.06),.055,'8f5233',4)
   tube((x+.79,Y+a,z+1.06),(x+1.54,Y+a,z+.461),.058,'8f5233',4)
  tube((X-5.4,Y+a,H+.968),(X+14.1,Y+a,H+6.81),.074,'a15a38')
  for k in range(5):
   x=3.6-k*.496
   tube((X-x,Y+3*a,k*H/5),(X+x-.49,Y+a*2.7,(k+1)*H/5),.069,'7b4a2a')
   tube((X+x,Y+3*a,k*H/5),(X-x+.49,Y+a*2.7,(k+1)*H/5),.069,'7b4a2a')
 box(X,Y,H,3.63,4.16,2.32,'894735');box(X-4.63,Y,H+.19,2.291,2.732,1.264,'4b514f')
 box(X+.29,Y+1.97,H+.448,2.841,.737,.84,'333a42');box(X+13,Y,H-3,.541,.613,.54,'513325')
 tube((X,Y,H),(X,Y,H+6.6),.164,iron);tube((X+13,Y,H+6),(X+13,Y,H-3),.073,iron)
exec(Path("esplanade.py").read_text())
origin();R.setstate(state)
