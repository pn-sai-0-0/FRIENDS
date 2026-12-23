# Curved fastening tabs under the nose and the rolled edge of the front
# skirt. Finish the grille and the central ducts against the bodywork.
for side in [-1,1]:
 patch([[intake(side,z,k) for k in [0,.036,.082]] for z in Z],0,'1e252a',side<0)
 for depth in [.34,.56,.78]:
  A=wing(-.84+depth*.15,.61,side,.014);B=wing(-.816+depth*.151,.333,side,.014)
  tube(A,B,.005,'789297',6,.002,26)
 for i in range(15):
  x0=.478+.18*(i%3)*.49
  z=.304+.013*(i//3)
  tube(nose(side*x0,z,.019),nose(side*(x0+.035),z+.008,.019),.002,'252624',5)
patch([[intake(x,1,k) for k in [.0,.037,.07]] for x in X],9,white)
for side in [-1,1]:
 def deflect(t,v):
  x,y,z=nose(side*(.608+.206*t),.201+.091*t*t+.032*v,-.022+.013*v)
  return x,y+.282*t**2,z
 patch([[deflect(t,v) for v in [0.,1.]] for t in line(0,1,24)],0,'161b21',side<0)
 piping([deflect(t,.81) for t in line(.0,1.,24)],.0045,'929493',26,7)
