from math import exp,atan
def palm(h):
 wall(0,0,.6,.6,h);lean=rand(-1.22,1.22)
 for j in range(12):
  rand(2.1,3.72);rand(.35,2.28);pick(range(5))
 state=R.getstate();R.seed(int(h*43702))
 wx=rand(-.39,.38)
 def stem(t):return wx*t*t,lean*t*t+.145*sin(t*5.6)*t,h*t
 def radius(t):return .21-.087*t+.097*exp(-t*17)+.055*exp(-(1-t)*17)+.005*sin(t*44)
 for k in range(18):
  t=k/18;v=(k+1)/18
  tube(stem(t),stem(v),radius(t),'86634a',12,radius(v),23)
 x,y,z=stem(1);seed=rand(0,tau)
 for j in range(R.randint(21,27)):
  a=j*2.39996+rand(-.12,.12)+seed
  side=rand(.11,.36);e=.066*j+rand(-.27,.18)
  L=rand(2.41,3.69) if j<17 else rand(1.63,2.61)
  u,v=cos(a),sin(a)
  def mid(t):
   r=t*(1.03-.19*e)*L;w=side*sin(t*pi)
   return (x+u*r+v*w,y+v*r-u*w,z-.16+e*.21+L*(t*(.41+e*.79)-t*t*(1.04-.20*e)))
  c0=pick(['253a12','383f17','554922','605227']) if j<4 else pick(['2c4f15','284223','425817','4e6618','5e7220','374726'])
  c1=pick(['736126','58491d','4c4f1e']) if j<5 else pick(['516518','375c1e','415d17','476e1e','78872c'])
  for q in range(9):
   A=mid(q/9);B=mid((q+1)/9);r=.034-.029*q/9
   face([(A[0]+r*v,A[1]-r*u,A[2]),(A[0]-r*v,A[1]+r*u,A[2]),(B[0]-r*v,B[1]+r*u,B[2]),(B[0]+r*v,B[1]-r*u,B[2])],c0,15)
  for s in [-1,1]:
   for k in range(27):
    t=k/29+rand(.002,.012);span=(.062+.59*sin(t*pi)**.67)*rand(.72,1.24)
    drop=span*rand(.35,.92)+.035;along=rand(.06,.198)
    def barb(b,offset):
     X,Y,Z=mid(t+offset+along*b)
     return X+v*s*span*b,Y-u*s*span*b,Z-drop*b**1.54+.04*sin(pi*b)
    A,B,C,D=barb(0,0),barb(.59,.006),barb(.59,.035),barb(0,.034)
    face([A,B,C,D],c0,15);face([B,barb(1,.017),C],c1,15)
 for k in range(15):
  a=k*2.39996;v,u=cos(a),sin(a)
  face([(x-.133*u,y+.133*v,z+.2),(x+.133*u,y-.133*v,z+.23),(x+.31*v,y+.31*u,z-rand(.38,1.19))],pick(['45321a','533b17','342621']),23)
  if not k%3:cyl(x+.17*v,y+.17*u,z-.36,.263,.128,'61541a',8,.108)
 R.setstate(state)
