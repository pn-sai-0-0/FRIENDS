# Rolled perimeter of the intake, swept vanes, a curved splitter, side ducts
# and the separate cooling fins below each lamp.
def nose(x,z,bias=0):
 return (x,-d-.03-.026*(1-(x/.89)**2)+.014*(z-.47)**2+bias,z)
def intake(u,v,h=0):
 return nose(u*(.339+.062*v),.277+.372*v+.036*u*u*(1.-2.*v),h)
X=line(-1,1,29);Z=line(0,1,9)
patch([[intake(x,t) for t in Z] for x in X],0,'090f15')
for side in (-1,1):
 piping([intake(side,z,-.003) for z in Z],.011,'73777b',26,8)
for z in (0,1):piping([intake(u,z,-.004) for u in X],.011,'626467',26,8)
for i in range(-10,11):
 u=i*.091
 piping([intake(u,z,-.003) for z in Z],.011,'22262b',0,6)
 piping([intake(u,z,-.014) for z in Z],.0035,'828484',26,5)
for side in (-1,1):
 def duct(u,v,offset=0):
  return nose(side*(.42+.225*u+.064*v),.298+.021*u+v*(.156+.071*u),.009+offset)
 patch([[duct(u,v) for v in Z] for u in Z],0,'101518',side<0)
 for t in (0,1):
  piping([duct(t,v,-.002) for v in Z],.009,'3a414a',9)
  piping([duct(u,t,-.002) for u in Z],.009,'393f45',9)
 for t in [.21,.38,.55,.72]:
  piping([duct(u,t,-.008) for u in Z],.005,'373b42',0)
patch([[nose(x,.177+.066*abs(x)**2+.057*v,-.037+.026*v) for v in [0,.2,.74,1]] for x in line(-.722,.722,32)],0,'16191e')
piping([nose(x,.198+.066*abs(x)**2,-.034) for x in line(-.722,.722,42)],.005,'b4b6ae',26)
for side in (-1,1):
 patch([[nose(side*x,.23+.059*x*x+.068*u,-.021+.019*u) for u in Z] for x in line(.02,.71,24)],9,white,side<0)
 patch([[duct(0,v,k) for k in [.002,.026,.070]] for v in Z],0,'171e20',side<0)
 patch([[duct(1,v,k) for k in [.002,.026,.070]] for v in Z],0,'171e20',side>0)
for q in [-1,1]:
 tube((q*.21,-d-.113,.389),(q*.21,-d-.116,.389),.006,'878484',8)
exec(Path('joinery.py').read_text())
