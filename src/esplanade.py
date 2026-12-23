# Visible from the playable coast street. Keep all trunks behind the west
# pavement edge, and let only the upper canopy reach across the pavement.
def esplanade():
 save=R.getstate()
 R.seed(91271)
 for i,s in enumerate([8.45,23.53,40.9,57.82,76.29,96.61]):
  origin()
  base=spot(s,-7.56,.139)
  h=rand(3.17,4.65)
  def stalk(z):return base[0]+.12*sin(.55*z),base[1]+.088*sin(.88*z),z
  bark='524436'
  for q in range(7):
   t=q/7;u=(q+1)/7
   tube(stalk(.14+h*t),stalk(.14+h*u),.205-.083*t,bark,11,.205-.083*u)
  for j in range(8):
   a=(j/7-.5)*2.51
   c=stalk(h+rand(-.69,.04)); d=rand(.65,1.2)
   b=(c[0]+cos(a)*d,c[1]+sin(a)*d,c[2]+rand(.93,1.42))
   e=(b[0]+cos(a)*1.35,b[1]+sin(a)*1.35,b[2]+rand(.2,1.39))
   tube(c,b,.088,bark,8,.055);tube(b,e,.056,bark,7,.027)
   for z in range(5):
    angle=a+rand(-1.19,1.19)
    length=rand(.38,1.81)
    tip=(e[0]+cos(angle)*length,e[1]+sin(angle)*length,e[2]+rand(-.25,.79))
    tube(e,tip,.029,'554639',6,.009)
    tuft(tip,rand(.61,1.09),179)
 # Cornice planters, striped awnings, terracotta tiles, upper storey fabric.
 heights=[3,2,4,3,3,2,3,4,3,2,2,3,4]
 for k in range(11):
  s=4.69+9.8*k
  origin(road(s)-7.94,-34-s,0,pi/2-atan(slope(s)))
  w=9.93*sqrt(1+slope(s)**2)
  if k in (0,2,4,7,8,10):
   x=rand(-1.6,1.6)
   z=4.26+(3.72 if k==7 else 0)
   box(x,-.76,z,2.22,.54,.33,'a3754e')
   box(x,-.76,z+.17,2.29,.56,.055,'c0a381')
   for j in range(10):
    a=x-1.04+j*.227
    tuft((a,-.81,z+.36),rand(.30,.53),64,True)
    for q in range(R.randint(2,7)):
     tuft((a+sin(q*.73)*.08,-1.086,z+.34-.194*q),.212,21,True)
  if k in (0,3,4,7,10):
   tone=pick(['225152','9c392a','1a4a39','823a26'])
   span=w*.42
   for j in range(30):
    l,r=span*(j-15)/15,span*(j-14)/15
    colour='ddd2ae' if j%2 else tone
    def P(x,t):
     return x,-.32-1.12*t,3.34-.527*t-.093*sin(pi*t)
    for q in range(4):face([P(l,q/4),P(r,q/4),P(r,(q+1)/4),P(l,(q+1)/4)],colour)
    for q in range(4):
     a,b=l+(r-l)*q/4,l+(r-l)*(q+1)/4
     face([P(a,1),P(b,1),(b,-1.437,2.66-.062*sin(pi*(q+1)/4)),(a,-1.437,2.66-.062*sin(pi*q/4))],colour)
   for j in (-1,0,1):tube((j*span,-.26,2.42),P(j*span,1),.019,iron,6)
   tube(P(-span,1),P(span,1),.019,iron,7)
  if k in (1,5,9):
   H=3.72*heights[k]
   for side in (-1,1):
    x=side*2.34
    for r in range(6):
     z=H+.7+r*.171
     box(x,.35+r*.278,z,4.56,.34,.083,'9f5640')
     for j in range(19):tube((x-2.17+j*.239,.18+r*.278,z+.013),(x-2.17+j*.239,.525+r*.278,z+.091),.061,'bc704c',6,.049)
  # Metal sign brackets and enamel lettering facing oncoming traffic.
  if k in (1,3,6):
   x=-w*.28
   for z in (3.63,4.52):tube((x,-.18,z),(x,-1.89,z),.034,'282827',7)
   box(x,-1.19,4.082,.129,1.44,.826,'242b29')
   text,colour=[('CAFE','903428'),('TEA','19473e'),('INN','364967')][(1,3,6).index(k)]
   for side in (-1,1):
    def pt(y,z):return x+.067*side,-1.184+side*y,z
    key=(text,colour,white)
    if key not in labels:labels.append(key)
    face([pt(-.66,3.81),pt(.66,3.81),pt(.66,4.35),pt(-.66,4.35)],'ffffff',3,labels.index(key))
 # A continuous drain channel, inspection grilles and kerbstone joints.
 for side in (-1,1):
  origin()
  for j in range(116):
   s=j*.8
   strip(s,side*4.102,side*4.275,.004,.005,'68635a' if j%2 else '6f6c62')
   strip(s,side*4.304,side*4.46,.142,.142,pick(['b7aa95','aba390','9a8d77']))
   face([spot(s,side*4.293,.003),spot(s+.8,side*4.293,.003),spot(s+.8,side*4.293,.133),spot(s,side*4.293,.133)],'686562' if j%2 else 'bbb19b')
   if j%9==2:
    a,b=side*3.71,side*4.23
    strip(s,a,b,.008,.008,'363635')
    for k in range(12):
     t=s+.04+k*.065
     face([spot(t,a,.011),spot(t,b,.011),spot(t+.025,b,.011),spot(t+.025,a,.011)],'68665f')
  # Leaves caught at the kerb use the local tangent of the road.
  for i in range(710):
   s=rand(.3,92); size=rand(.015,.068)
   x,y,z=spot(s,side*(4.186-rand(.0,1.)**3*.48),rand(.013,.022))
   a=rand(0,tau);dx=cos(a)*size;dy=sin(a)*size
   face([(x-dx,y-dy,z),(x-.46*dy,y+.46*dx,z+.004),(x+dx,y+dy,z),(x+.37*dy,y-.37*dx,z+.003)],pick(['73512f','554124','8d733c','9b6626','6c6936']))
 R.setstate(save);origin()
esplanade()
