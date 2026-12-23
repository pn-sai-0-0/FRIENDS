# negative Y is the leading end. Each body has its own belt, roof and axle positions.
# name, length, width, height, wheelbase, wheel radius, cabin start, roof front, roof end, rear pillar, belt
models=[('SEDAN',4.47,1.78,1.465,2.65,.317,-.52,-.214,.367,.77,.907),
 ('HATCH',3.73,1.68,1.535,2.41,.295,-.605,-.256,.645,.91,.919),
 ('SUV',4.54,1.865,1.713,2.73,.355,-.518,-.231,.599,.927,1.06),
 ('VAN',4.79,1.85,1.998,2.93,.333,-.731,-.518,.852,.969,1.04),
 ('COUPE',4.31,1.849,1.348,2.62,.322,-.394,-.136,.248,.709,.832)]
exec(Path('skins.py').read_text())
for mi,(name,L,W,H,baseW,r,front,roofF,roofR,back,belt) in enumerate(models):
 group(name)
 w=W/2;d=L/2
 def ring(z,x,a,b,cut):
  return [(x*k,a+q,z) for k,q in [(-.7,0),(.7,0),(.89,.19*cut),(.982,.56*cut),(1,cut)]]+[(x*k,b-q,z) for k,q in [(1,cut),(.976,.56*cut),(.865,.17*cut),(.7,0),(-.7,0),(-.865,.17*cut),(-.976,.56*cut),(-1,cut)]]+[(-x,a+cut,z),(-x*.982,a+.56*cut,z),(-x*.89,a+.19*cut,z)]
 def layer(a,b,col,f):
  for i in range(len(a)):face([a[i-1],a[i],b[i],b[i-1]],col,f)
 # rocker panels, wraparound bumper, bonnet, belt, canopy
 panels()
 if mi!=4:
  cabin=ring(belt+.027,.951*w,d*front,d*back,.159)
  high=ring(H-.074,.839*w,d*roofF,d*roofR,.15)
  layer(cabin,high,glass,2)
  # Bonded rubber seals and sheet-metal frame around the whole greenhouse.
  for row,rad,shade in [(cabin,.018,'22292b'),(high,.021,'242629')]:
   for j in range(len(row)):tube(row[j-1],row[j],rad,shade,7)
  box(0,(roofF+roofR)*d*.5,H-.039,.44,.36,.041,'35393e')
  for side in [-1,1]:
   for k in [2,3,4,5,6,7]:
    idx=k if side>0 else (17-k)%16
    if k in (3,6):tube(cabin[idx],high[idx],.049,white,9,.042,9)
  for j in range(7):
   u=.20+j*.092
   tube((-.51,d*(back+(roofR-back)*u)+.003,belt+.027+u*(H-.101-belt)),(.51,d*(back+(roofR-back)*u)+.003,belt+.027+u*(H-.101-belt)),.0016,'5e4940',4)
  # Rear spoiler lip and the high brake light.
  if mi in (1,2,3):
   box(0,d*roofR+.054,H-.067,w*1.57,.164,.051,'242831')
   box(0,d*roofR+.14,H-.07,.335,.009,.019,'c42c27')
  top=ring(H-.018,.775*w,d*roofF+.071,d*roofR-.063,.12)
  layer(high,top,white,9);layer(top,ring(H,.041,d*(roofF+roofR)/2-.05,d*(roofF+roofR)/2+.05,.03),white,9)
  for sign0 in (-1,1):
   # windscreen rim, pillars, glass trim
   for u,v in [(front+.04,roofF+.03),(back-.041,roofR-.05)]:
    tube((sign0*w*.91,d*u,belt+.006),(sign0*w*.812,d*v,H-.054),.046,'858689',8,.043,9)
   for u in ([.067,.516] if mi==3 else [.168 if mi==4 else .081]):
    tube((sign0*w*.965,d*u,belt),(sign0*w*.849,d*u,H-.055),.052,ink,8)
   tube((sign0*.952*w,d*front+.095,belt+.025),(sign0*.952*w,d*back-.073,belt+.025),.019,'86898b')

 for sign0 in (-1,1):
  # wraparound tail lamps and multi-part headlamps
  for end in [-1,1]:
   z=belt*(.762 if end<0 else .799)
   # Curved, tapered lamp enclosures with individual lenses and running lights.
   def lens(t,v,o=0):
    x=([.401,.43,.459,.493,.414][mi]+[.467,.455,.43,.382,.468][mi]*t)*w
    q=t*t
    return (sign0*x,end*(d+.024-.087*q+o),z+[.041,.066,.016,.027,.079][mi]*q+v*[.74,.92,1.13,1.18,.498][mi]*(.76+.32*t))
   if mi==4 and end<0:
    exec(Path("projectors.py").read_text())
    continue
   for q in range(9):
    a0=q/9;a1=(q+1)/9
    for bot,top0,clr,flag,of in [(-.095,.084,'1b2026' if end<0 else '781924',0,0),(.055,.074,'d7f3fb' if end<0 else 'ff3426',5,.006),(-.079,-.064,'b4bcbd' if end<0 else 'ea241e',0,.006)]:
     face([lens(a0,bot,of),lens(a1,bot,of),lens(a1,top0,of),lens(a0,top0,of)],clr,flag)
   if mi in (0,4):
    for f0 in range(12):
     a0=f0/12;a1=(f0+1)/12
     for v0 in ([-.045,.024] if mi==4 else [-.037]):
      face([lens(a0,v0,.014),lens(a1,v0,.014),lens(a1,v0+.019,.014),lens(a0,v0+.019,.014)],'dfefff' if end<0 else 'ff1917',5)
   for off1 in ([.63] if mi==0 else [] if mi==4 else [.24,.57,.769] if mi==2 else [.3,.709]):
    x,y,z0=lens(off1,-.009,.006)
    color=('ffebb7' if end<0 else 'ff3525') if off1<.8 else 'ee9b2c'
    tube((x,y,z0),(x,y+end*.014,z0),.052 if off1<.8 else .03,'a09d95',14)
    tube((x,y+end*.014,z0),(x,y+end*.019,z0),.035 if off1<.8 else .021,color,14,f=5)
   if end<0 and mi==4:continue
   if end<0:
    x=sign0*.582
    box(x,-d-.006,.362,.247,.053,.165,'131921',sign0*.109)
    for i0 in range(3):box(x,-d-.041,.323+i0*.038,.17,.021,.007,'474c55')
    tube((x,-d-.033,.36),(x,-d-.047,.36),.039,'d5d7ce',14)
    tube((x,-d-.048,.36),(x,-d-.053,.36),.03,'ecc78c',10)
   else:
    x=sign0*w*.656
    box(x,d-.019,.302,.212,.08,.044,'831929')
    if sign0>0 or mi==4:
     tube((x,d-.15,.158),(x,d+.01,.158),.05,'777673',14)
     tube((x,d+.009,.158),(x,d+.013,.158),.039,'0e1114',12)
  frontRoadster=mi==4 and sign0<0
  distPlate=d+(.089 if frontRoadster else .038)
  midPlate=.387 if frontRoadster else .41
  box(0,sign0*distPlate,midPlate,.51,.042,.135,'191f23')
  plate(sign0*(distPlate+.023),midPlate,.474,.106,sign0)
  if not frontRoadster:
   box(0,sign0*(d-.021),.217,w*1.47,.086,.078,ink)
   box(0,sign0*(d+.003),.241,w*1.395,.061,.013,'a9aba6')
 if mi==4:
  exec(Path('roadster.py').read_text())
 else:
  box(0,-d-.004,belt*.674,w*.897,.055,.262,'111721')
 for j in range(7 if mi!=4 else 0):box(0,-d-.039,belt*.674+.035*j-.11,w*(.628+.041*j),.022,.011,'818994' if j in (0,6) else '373e49')
 for j in range(-6,7 if mi!=4 else -6):box(j*.047,-d-.035,belt*.674,.008,.014,.216,'626367')
 if mi!=4:box(0,-d-.002,.319,w*.875,.058,.113,'11161c')
 for j in range(0 if mi==4 else 3):box(0,-d-.038,.297+j*.028,w*.844,.013,.005,'636b74')
 for end in [-1,1]:
  z=belt*(.711 if end<0 else .774)
  y=end*(d+(.086 if end<0 and mi==4 else .057))
  for side in [-1,1]:
   tube((0,y,z+.039),(side*.073,y,z+.01),.008,'c1c1bd',6)
   tube((side*.073,y,z+.01),(0,y,z-.036),.008,'a0a3a4',6)
   tube((0,y,z-.036),(side*.026,y,z+.028),.006,'b1b2ac',6)
 if mi==0:box(0,d+.008,belt-.034,1.23,.054,.042,white,f=9)
 else:box(0,d+.006,belt*.646,1.277,.021,.013,'aaa39a')
 if mi==3:
  for j in range(4):box(0,d-.036,belt+.1*j,1.47,.027,.03,iron)
  box(0,d-.02,.72,.014,.018,.55,ink)
for old,new in [('RICK','RICKGLASS')]+[(m[0],m[0]+'PANE') for m in models]:
 # Per-pane coordinates travel with the vehicle. Only the front window
 # carries a blade. V is distance along the sloping glass in metres.
 def glaze(v):
  x,y,z=v[:3]
  if old=='RICK':
   frontGlass=y<-.95
   up=(z-1.146)/.603;span=.617
  elif old=='COUPE':
   frontGlass=y<-.08
   up=(z-.905+.039*(x/.77)**2)/.441;span=.755
  else:
   _,length,width,height,_,_,nose,top,_,_,rail=next(r for r in models if r[0]==old)
   up=(z-rail-.027)/(height-.101-rail)
   forward=length*.5*(nose+(top-nose)*up)
   frontGlass=y<forward+.092
   span=sqrt((height-.101-rail)**2+((top-nose)*length*.5)**2)
  tag=(.25 if old=='RICK' else .5) if frontGlass else 0.
  return (*v[:9],11,tag,min(1.,max(0.,up*span)) if frontGlass else 0.)
 groups[new]=[glaze(v) for v in groups[old] if v[9]==2]
 # A facet belongs to one pane. Never interpolate blade tags onto side windows.
 for vi in range(0,len(groups[new]),3):
  tri=groups[new][vi:vi+3]
  if min(v[10] for v in tri)==0:
   groups[new][vi:vi+3]=[(*v[:10],0,0) for v in tri]
 assert any(v[10] and v[11]>.55 for v in groups[new]),old
 groups[old]=[v for v in groups[old] if v[9]!=2]
# Axle-local wheel assemblies. Radius is 316 mm before scaling.
group('TYRE')
profile=[(-.099,.21),(-.104,.248),(-.1,.288),(-.092,.303),(-.074,.313),(-.061,.316)]
for c0 in [-.042,0,.042]:
 profile.extend([(c0-.005,.316),(c0-.003,.31),(c0+.003,.31),(c0+.005,.316)])
profile.extend([(.061,.316),(.074,.313),(.092,.303),(.10,.288),(.104,.248),(.099,.21)])
patch([[(x,f*cos(t),f*sin(t)) for x,f in profile] for t in line(0,tau,48)],0,'1d1c1e')
for i in range(48):
 for side in (-1,1):
  def cut(x,l):
   t=tau*i/48+.37*x+l
   return (x*side,.3162*cos(t),.3162*sin(t))
  face([cut(.012,0),cut(.078,0),cut(.078,.012),cut(.012,.012)],'0d0d10')
tube((-.099,0,0),(.099,0,0),.213,'191a1e',38)
tube((-.102,0,0),(.102,0,0),.163,'494d4e',38)
for s in [-1,1]:
 for rr,th,xoff0,clr,flag in [(.213,.008,.104,'a4a8ad',26),(.236,.002,.104,'373537',0),(.281,.002,.102,'292629',0)]:
  piping([(s*xoff0,rr*cos(t),rr*sin(t)) for t in line(0,tau,38)],th,clr,flag,5)
 for j in range(17):
  a=tau*j/17
  for rr in (.117,.141):
   tube((s*.102,rr*cos(a),rr*sin(a)),(s*.103,rr*cos(a),rr*sin(a)),.005,'1c1c22',5)
group('FORK')
for s in [-1,1]:tube((s*.134,0,0),(s*.134,-.052,.328),.024,'868381',8)
group('BRAKE')
for z,r in [(0,.016),(.03,.021),(.068,.024)]:
 tube((-.012,.12,z),(.012,.12,z),r,'9d3427',10)
for side in (-1,1):
 for r in (.109,.142):
  piping([(side*.009,r*cos(t),r*sin(t)) for t in line(-.36,.66,13)],.017,'a53722',0,8)
 for t in [.022,.44]:
  tube((side*.016,.133*cos(t),.133*sin(t)),(side*.022,.133*cos(t),.133*sin(t)),.0072,'adaea6',7,f=26)
group('WHEEL')
tube((-.01,0,0),(.01,0,0),.052,'383a3b',24)
tube((-.016,0,0),(.016,0,0),.029,'9ba8af',19,f=26)
for j in range(5):
 a=tau*j/5
 for step in (-1,1):
  def spoke(v,z):
   t=a+step*(.056+.182*v)+z*(.16-.118*v)
   return (.044+.172*v)*cos(t),(.044+.172*v)*sin(t)
  for k in (-1,1):
   def spt(v,z):return (k*(.009-.013*v),*spoke(v,z))
   face([spt(0,-1),spt(0,1),spt(1,1),spt(1,-1)],'b3b4b2',26)
  for l in [-1,1]:
   face([(-.009,*spoke(0,l)),(.009,*spoke(0,l)),(.006,*spoke(1,l)),(-.006,*spoke(1,l))],'373c40')
 tube((-.014,.039*cos(a),.039*sin(a)),(.014,.039*cos(a),.039*sin(a)),.006,'171a20',7)
group('UTILITY')
tube((-.008,0,0),(.008,0,0),.085,'a0a6ac',20,f=26)
for i0 in range(7):
 a=tau*i0/7
 for s in (-1,1):
  def st(r,t):return (s*.009,r*cos(a+t),r*sin(a+t))
  face([st(.078,-.31),st(.215,-.103),st(.215,.091),st(.078,.18)],'939594',26)
 tube((-.011,.054*cos(a),.054*sin(a)),(.011,.054*cos(a),.054*sin(a)),.011,'373635',8)
group('BLADE')
tube((-.01,0,0),(.01,0,0),.054,'25292d',24)
for j in range(5):
 a=tau*j/5
 tube((-.014,.036*cos(a),.036*sin(a)),(.014,.036*cos(a),.036*sin(a)),.0089,'737278',6,f=26)
tube((-.016,0,0),(.016,0,0),.019,'a49f99',32,f=26)
for j in range(10):
 a=tau*j/10
 for side in (-1,1):
  def pt(r,t,h):return (side*h,r*cos(a+t),r*sin(a+t))
  face([pt(.036,-.13,.012),pt(.219,.171,.004),pt(.218,.225,.004),pt(.044,.19,.012)],'b6b5b1',26)
  face([pt(.05,.192,.012),pt(.218,.225,.004),pt(.212,.307,.002),pt(.054,.32,-.002)],'48494a')
exec(Path('cabin.py').read_text())
