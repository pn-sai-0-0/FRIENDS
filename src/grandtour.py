# Optional fastback roof and bonded glass for the traffic coupe.
# Edges follow glasspt() in skins.py. The player's car remains an open roadster.
origin()
group('HARDTOP')
def roofline(x,t):
 y=-.281+.112*x*x+(.854-.086*x*x)*t
 z=1.346-.039*x*x+.069*sin(pi*t)-.014*t
 return x*(.73-.014*t),y,z
def rearGlass(x,t):
 a,b,c=roofline(x,1)
 return a*(1+.068*t),b+t*(.823-.121*x*x),c-(.418-.02*x*x)*t+.053*sin(t*pi)
def sideGlass(s,u,t):
 a,b,c=roofline(s,u)
 return (a*t+s*.801*(1-t),b*t+(-.782+1.599*u)*(1-t),(.866+.017*u)*(1-t)+c*t)
xx=line(-1,1,32);tt=line(0,1,15)
patch([[roofline(x,t) for t in tt] for x in xx])
patch([[(x,y,z-.034) for x,y,z in [roofline(u,t) for t in tt]] for u in xx],0,'292932',True)
for s in [-1,1]:
 piping([roofline(s,t) for t in tt],.033,'282f34',0,10)
 piping([roofline(s,t) for t in tt],.034,'78818a',26,10)
 piping([rearGlass(s,t) for t in tt],.041,white,9,10)
 piping([sideGlass(s,.977,t) for t in tt],.037,'12171c',0,10)
 def edge(t):return sideGlass(s,1,t)
 patch([[tuple(a+(b-a)*u for a,b in zip(edge(1-t),rearGlass(s,t))) for u in tt] for t in tt],9,white,s<0)
 piping([sideGlass(s,u,0) for u in tt],.024,'393837',0,8)
 piping([sideGlass(s,u,0) for u in tt],.025,'7a8283',26,8)
for t in [0,1]:piping([roofline(x,t) for x in xx],.031,'1b2229',0,10)
piping([rearGlass(x,1) for x in xx],.032,'1c2126',0,10)
for j in range(9):piping([rearGlass(x,.14+j*.087) for x in line(-.93,.93,15)],.0014,'514338',0,4)
group('HARDGLASS')
patch([[rearGlass(x,t) for t in tt] for x in xx],11,glass)
for s in [-1,1]:patch([[sideGlass(s,u,t) for t in tt] for u in tt],11,glass,s<0)
# Rear aerofoil, two sculpted supports and concave end plates.
group('AEROFOIL')
def aero(x,t):
 return .833*x,1.648+.131*x*x+.227*t,1.051+.063*x*x+.028*sin(t*pi)+.04*t
patch([[aero(x,t) for t in tt] for x in xx],0,'222a2e')
patch([[(x,y,z-.023) for x,y,z in [aero(u,t) for t in tt]] for u in xx],0,'111718',True)
for t in (0,1):piping([aero(x,t) for x in xx],.012,'27282c',0,6)
for s in (-1,1):
 for t in (.23,.79):tube((s*.412,1.599+.238*t,.864),aero(.5*s,t),.026,'292c2e',6,.039)
 patch([[(s*.839,y,z+.138*u-.071-.051*t*t) for u in (0,1)] for t in tt for x,y,z in [aero(s,t)]],9,white,s<0)
origin()
