# Folded rear lip, convex mirror glass, indicator repeater and satin bezel.
def mirrorShell(side,x,y,z):
 def section(theta,k,along):
  a=cos(theta);b=sin(theta)
  a=(1 if a>=0 else -1)*abs(a)**.773
  b=(1 if b>=0 else -1)*abs(b)**.771
  return x+side*(.126*k*a-.009*b),y+along-.039*k*a,z+(.061-.009*a)*k*b+.009*k*a
 a0=line(-pi,pi,46)
 def ring(t,r,d):return section(t,r,d)
 shapes=[(.002,-.111),(.193,-.109),(.364,-.104),(.629,-.091),(.757,-.079),(.861,-.061),(.946,-.042),(.99,-.013),(1,.001),(1,.014),(.989,.031),(.963,.044),(.931,.052),(.869,.053),(.851,.048),(.836,.042)]
 for lo,hi,f0,c0 in [(0,8,9,'1e252e'),(8,10,0,'161a21'),(10,15,0,'212528')]:
  patch([[section(t,r,d) for r,d in shapes[lo:hi+1]] for t in a0],f0,c0,side>0)
 patch([[section(t,r,.042+.009*(1.-r*r)) for r in line(.002,.841,11)] for t in a0],26,'778796',side>0)
 piping([ring(t,.851,.049) for t in a0],.0028,'303237',0,6)
 def led(u,v):
  q=1.34*u
  return section(-.153+v,cos(q)+.029,.002-.115*sin(q))
 patch([[led(u,v) for v in [-.066,.018,.066]] for u in line(0,1,30)],26,'aaa799',side>0)
 piping([led(u,-.02) for u in line(.02,.93,18)],.002,'dd9235',0,6)
