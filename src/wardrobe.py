# Folded work apron, utility gilet, lanyard and a crossbody satchel.
origin()
group("LANYARD")
for s in (-1,1):
 path=[(s*.084,.036,1.464),(s*.092,.117,1.391),(s*.064,.149,1.324),(s*.011,.168,1.197)]
 for u,v in zip(path,path[1:]):
  face([u,v,(v[0]+s*.012,v[1],v[2]),(u[0]+s*.012,u[1],u[2])],'1f455b',22)
  tube(u,v,.0016,'e7d098',4)
box(0,.168,1.185,.03,.006,.024,'899999')
box(0,.165,1.128,.081,.009,.104,'263d49')
box(0,.171,1.128,.074,.006,.094,'d8ccae')
box(.015,.175,1.145,.031,.001,.043,'495b58')
for i in range(3):box(.002,.176,1.11-.007*i,.056-.008*i,.002,.003,'373839')
group('APRON')
for s in (-1,1):
 a=(s*.072,.031,1.473);b=(s*.094,.124,1.396);c=(s*.095,.146,1.355)
 for u,v in [(a,b),(b,c)]:tube(u,v,.011,'473425',7,f=22)
 box(s*.09,.15,1.322,.022,.009,.069,'71482d')
 tube((s*.09,.151,1.311),(s*.09,.164,1.311),.005,'c09553',9)
def apronPoint(j,k):
 z=.747+j*.05
 u=k/13
 return (u*(.187-.086*clip((z-1.015)*3.4)),.154+.011*sin(k*.98+z*7.3)*(1-.73*clip(j*.146))-.044*u*u,z+.008*sin(6*u))
for j in range(12):
 for k in range(-13,13):
  face([apronPoint(j,k),apronPoint(j+1,k),apronPoint(j+1,k+1),apronPoint(j,k+1)],'454439',22)
for j in [0,4,8,12]:
 for k in range(-13,13):tube(apronPoint(j,k),apronPoint(j,k+1),.0018,'ad8f59',4)
for k in [-1,1]:box(k*.063,.163,1.012,.11,.008,.129,'595447',f=22)
box(-.088,.163,1.095,.01,.012,.073,'bb7337')
group('SATCHEL')
def strap(y):
 return [(-.128,.062*y,1.446),(-.101,.138*y,1.368),(-.059,.156*y,1.291),(.048,.163*y,1.127),(.138,.124*y,.991),(.184,.07*y,.914)]
for side in (-1,1):
 path=strap(side)
 for u,v in zip(path,path[1:]):
  tube(u,v,.016,'604732',9,f=22)
  tube((u[0]+.01,u[1]+.011*side,u[2]),(v[0]+.01,v[1]+.011*side,v[2]),.002,'ac8b60',5)
hull([(.706,.052,.092,.175,.042),(.729,.068,.124,.175,.042),(.883,.062,.125,.179,.042),(.941,.051,.11,.177,.042),(.953,.016,.102,.177,.042)],'68442d',24,22)
box(.237,.041,.857,.017,.19,.095,'8c6245',f=22)
box(.249,.042,.816,.014,.033,.063,'463223')
box(.256,.041,.812,.009,.048,.023,'be9a52')
group('GILET')
def panel(t,z,w,d):
 return (w*sin(t),d*cos(t)+.006,z+.006*sin(t*3))
rows=[(.91,.201,.154),(.925,.207,.153),(.956,.193,.147),(1.033,.182,.142),(1.178,.187,.148),(1.285,.205,.148),(1.338,.204,.142),(1.391,.189,.117),(1.426,.146,.093),(1.473,.081,.077),(1.495,.084,.081)]
for s in (-1,1):
 for j in range(len(rows)-1):
  for k in range(24):
   a=.16+k*(pi-.16)/24;b=.16+(k+1)*(pi-.16)/24
   pts=[panel(a*s,*rows[j]),panel(a*s,*rows[j+1]),panel(b*s,*rows[j+1]),panel(b*s,*rows[j])]
   face(pts if s==1 else pts[::-1],'34414a',22)
  tube(panel(.16*s,*rows[j]),panel(.16*s,*rows[j+1]),.0026,'9b8d6c',6)
 for z in (1.061,1.256):
  box(.087*s,.145,z,.103,.022,.118,'48524e',-.31*s,22)
  box(.087*s,.156,z+.039,.102,.014,.034,'606861',-.31*s,22)
  tube((s*.087,.161,z+.037),(s*.087,.171,z+.037),.0053,'a79d76',8)
group('PEAKCAP')
for j in range(40):
 a=j*tau/40;b=(j+1)*tau/40
 def visor(a,k):return (.093*sin(a),.102*cos(a)+k*.103*max(0,cos(a))**.52,1.725-.025*k+.016*cos(a))
 if cos(a)>.021 and cos(b)>.021:
  face([visor(a,0),visor(a,1),visor(b,1),visor(b,0)],'344857',22)
  tube(visor(a,1),visor(b,1),.0027,'ac8e58',5)
 for d in range(8):
  def peak(t,q):
   u=q*pi/16
   return (.11*sin(t)*cos(u),.133*cos(t)*cos(u)-.009,1.704+.129*sin(u)+.019*cos(t))
  face([peak(a,d),peak(a,d+1),peak(b,d+1),peak(b,d)],'2e4556',22)
  if not j%8:tube(peak(a,d),peak(a,d+1),.0014,'867c69',4)
cyl(0,-.009,1.832,.008,.009,'435968')
