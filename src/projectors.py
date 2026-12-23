# Separate moulded housings: the inner end of each eye wraps around the
# grille. The side with the larger parameter recedes around the wing.
def lensBody(t,v,over=0):
 a=.394+.440*t+.013*v
 s=max(0,(t-.49)/.51)
 y=-d-.040+.016*t+.192*s**2.45+.009*v*v-over
 z=.642+.045*t+.026*t*t+v*(.042+.012*sin(pi*t)-.018*t**5)
 return (sign0*a,y,z)
U0=line(0,1,42);V0=line(-1,1,9)
patch([[lensBody(t,v) for v in V0] for t in U0],0,'101920',sign0<0)
for sideV in [-1,1]:
 piping([lensBody(t,sideV,.002) for t in U0],.0052,'212529',0,8)
 piping([lensBody(t,sideV,.005) for t in U0],.0021,'899a9f',26,6)
# Polished rings around a recessed reflector, a blue-grey optic and a
# curved highlight. The longer brow follows the body into the fender.
for t0,sz in [(.103,.027),(.272,.029),(.436,.025)]:
 def optic(a,r,level):
  return lensBody(t0+sz*r*cos(a)/.44,-.048+sz*r*sin(a)/.049,level)
 for j in range(24):
  a=j*tau/24;b=(j+1)*tau/24
  for rad1,rad2,lo,hi,c1,f0 in [(1.11,.98,.005,.008,'535960',26),(.98,.82,.008,.004,'171f24',0),(.82,.62,.004,.006,'94b1b6',26),(.62,.19,.006,.011,'577a93',36),(.19,0,.011,.012,'e7f6ff',5)]:
   face([optic(a,rad1,lo),optic(b,rad1,lo),optic(b,rad2,hi),optic(a,rad2,hi)],c1,f0)
for row in [.741,-.801]:
 path=[lensBody(t,row,.008) for t in U0]
 piping(path,.0068,'aebbc5',26,7)
 piping([lensBody(t,row,.013) for t in U0],.0037,'b9e3fc',5,7)
for n0 in range(7):
 t=.552+.049*n0
 piping([lensBody(t+.024*v,v,.009) for v in [-.48,.43]],.0048,'c2cccf' if n0<5 else 'e38622',26 if n0<5 else 5,6)
# Fill the short return behind the leading edge instead of leaving a gap.
for t in [0,1]:
 patch([[lensBody(t,v,k) for k in [-.039,.001]] for v in V0],0,'181a22',sign0<0)
