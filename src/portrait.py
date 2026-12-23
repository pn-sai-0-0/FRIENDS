# Fields are centre, eyes, half the distance between eyes, mouth and chin
# in the original 1254px square albedo. These determine vertex UVs, not
# screen location. Every character has a continuous three dimensional head.
from math import exp
landmarks=[
(161,143,49,241,311),(473,138,50,238,308),(786,143,51,239,306),(1100,144,50,243,308),
(161,446,49,552,622),(473,442,50,539,621),(787,453,51,554,620),(1098,446,52,545,618),
(160,761,50,858,928),(474,762,50,866,934),(788,754,53,857,930),(1102,758,50,866,933),
(161,1075,51,1182,1250),(474,1075,49,1174,1251),(787,1079,51,1184,1249),(1103,1076,51,1184,1244)]
profiles.append((.971,1.02,.93,'bun',.006,'stud'))
def faceUV(k,x,z):
 ox,eyes,span,mouth,chin=landmarks[k]
 w=profiles[k][0]
 if z>1.679:z=1.679+(z-1.679)/.784
 ty=(eyes+(1.652-z)*(mouth-eyes)/.078 if z>1.574 else mouth+(1.574-z)*(chin-mouth)/.055)
 tx=ox+x*span/(.0375*w)
 return (min(k%4*313.5+311,max(k%4*313.5+2,tx))/1254,
         min(k//4*313.5+311,max(k//4*313.5+2,ty))/1254)
def gaus(a):return exp(-a*a)
def clip(a):return min(1,max(0,a))
def shape(z):
 for (a,ra,ya,ca),(b,rb,yb,cb) in zip(profile,profile[1:]):
  if z<=b:
   h=clip((z-a)/(b-a))
   return (ra+h*(rb-ra),ya+h*(yb-ya),ca+h*(cb-ca))
 return profile[-1][1:]
for idx,(w,ch,nose,style,brow,detail) in enumerate(profiles):
 group('FACE%d'%idx)
 co=['19161a','1f1b1b','1d1918','1e1819','484038','211e1b','1e1919','19191b','221b17','251e1e','6a6257','211c19','221915','211b16','1f1919','3a3534'][idx]
 # Skull rings. Front and back depth differ so ears sit on the jaw hinge.
 profile=[(1.515,.007,.015,.071),(1.522,.031*ch,.043,.061),(1.534,.049*ch,.071,.045),
  (1.55,.065*ch,.087,.026),(1.582,.076,.105,.011),(1.618,.085,.112,.002),
  (1.647,.085,.112,-.001),(1.68,.086,.116,-.003),(1.714,.087,.116,-.006),
  (1.745,.081,.107,-.009),(1.766,.066,.09,-.009),(1.786,.046,.062,-.011),
  (1.796,.027,.038,-.015),(1.802,.004,.008,-.015)]
 def skinPoint(theta,z):
  r,d,cy=shape(z)
  sx=sin(theta);fw=cos(theta)
  x=-r*w*sx
  y=cy+d*(fw if fw<0 else fw**.72)
  if fw>0:
   v=abs(x)/w
   # orbital rim, eyelids, cheeks and temples
   y+=.0053*gaus((v-.038)/.026)*gaus((z-1.672)/.012)
   y-=.008*gaus((v-.036)/.022)*gaus((z-1.654)/.013)
   y+=.005*gaus((v-.038)/.016)*gaus((z-1.652)/.0063)
   y+=.009*gaus((v-.044)/.022)*gaus((z-1.628)/.019)
   y-=.007*gaus((v-.056)/.013)*gaus((z-1.592)/.029)
   # cartilaginous bridge, tip and alae
   y+=.016*nose*gaus(v/.0124)*gaus((z-1.633)/.029)
   y+=.0146*nose*gaus(v/.0128)*gaus((z-1.616)/.0106)
   y+=.012*gaus((v-.015)/.007)*gaus((z-1.61)/.008)
   y-=.004*gaus((v-.011)/.005)*gaus((z-1.603)/.003)
   y+=.006*gaus(v/.032)*gaus((z-1.584)/.014)
   y+=.006*gaus(v/.026)*(gaus((z-1.579)/.004)+gaus((z-1.568)/.005))
   y+=.005*gaus(v/.024)*gaus((z-1.539)/.012)
   y-=.003*gaus(v/.025)*gaus((z-1.555)/.004)
  return x,y,z
 levels=sorted(set([r[0] for r in profile]+[1.522+.004*i for i in range(65)]+[1.57392,1.57408,1.652,1.575,1.571,1.579,1.599,1.603,1.607,1.61,1.614,1.617,1.621,1.626,1.648,1.656]))
 levels=[j for j in levels if abs(j-1.574)>.00002]
 A=None
 for z in levels:
  B=[skinPoint((a/72-.5)*tau-.45*sin((a/72-.5)*tau),z) for a in range(72)]
  if A:
   for j in range(72):
    mouth=A[0][2]<1.574<B[0][2] and B[j][1]>.093 and abs(B[j][0])<.031
    face([A[j-1],A[j],B[j],B[j-1]],'361a18' if mouth else skin,25 if mouth else 18)
  A=B
 for sgn in [-1,1]:
  # Outer helix, conchal bowl, ear lobe and antihelix.
  oval(sgn*.085*w,.004,1.628,.015,.019,.032,skin,20,6)
  oval(sgn*.091*w,.008,1.607,.009,.011,.011,skin,14,6)
  # Asymmetric curled ridge with the lower end disappearing into the lobe.
  def helix(t):
   return (sgn*(.0962*w+.0013*sin(t)),.005+.0139*cos(t)-.005*sin(t),1.63+.025*sin(t))
  for step in range(21):
   t=-.11+step*.213
   tube(helix(t),helix(t+.213),.0022,skin,7,.00225,6)
  oval(sgn*.0994*w,.004,1.631,.00145,.007,.011,'a46a50',14)
  oval(sgn*.100*w,.006,1.625,.00185,.003,.0048,'794833',12)
  oval(sgn*.100*w,.012,1.625,.0023,.004,.0055,skin,12,6)
  for path in [[(.002,1.615),(-.003,1.625),(-.004,1.638),(.003,1.646)],[(-.003,1.635),(.006,1.639),(.010,1.637)]]:
   for v0,v1 in zip(path,path[1:]):
    tube((sgn*.1004*w,*v0),(sgn*.0998*w,*v1),.00155,skin,7,.0013,6)
  if detail=='stud':oval(sgn*.091*w,.001,1.602,.004,.004,.004,gold)
  if detail=='spectacles':
   def p(t):return (sgn*(.037*w+.033*cos(t)),.127-.009*cos(t),1.653+.022*sin(t))
   for j in range(22):tube(p(j*tau/22),p((j+1)*tau/22),.0018,'42382e',5)
   tube((sgn*.073,.118,1.659),(sgn*.09,0,1.655),.002,'494038',5)
   tube((sgn*.011,.136,1.656),(0,.144,1.662),.0019,'524e45',5)
 # Swept hair cap follows the skull independently of skin and eyelids
 rng=R.Random(100+idx)
 female=idx in (3,6,9,14,15)
 def crown(i,t,expand=0):
  a=i*tau/64
  u=cos(a)
  # Uneven sideburns, temples, parting and a receding hairline.
  z0=1.624+.08*u+.042*max(0,u)**1.3+.004*sin(5*a+idx)+.003*sin(3*a)
  z0-=.027*gaus((abs(sin(a))-.939)/.043)*max(0.,u)*2.4
  z0+=.006*gaus((u-.68)/.16)+.003*cos(14*a+idx)
  if style in ('thin','bald'):z0+=.013*max(0.,u)+.006*sin(3*a)
  if style=='flow':z0-=.022*(1-max(0.,u))
  if style=='wave':z0-=.008*sin(3*a)*max(0.,u)
  if style in ('thin','bald'):z0+=.01*max(0,u)
  if style in ('crop','wave','flow','curly'):z0-=.008*max(0,u)
  # Tuck behind the pinna, leave exposed temples, avoid low detached roots.
  earEdge=gaus((u-.02)/.27)
  z0=max(z0,1.591+.076*earEdge+.021*max(0,u))
  if style=='crop':z0=max(z0,1.631+.053*max(0,u))
  z0+=.009*max(0,u)
  if style=='crop':z0+=.006*max(0,u)
  z=z0+(1.802-z0)*t
  x,y,_=skinPoint(a,z)
  lift=.004 if style in ('thin','bald') else .008 if style=='crop' else .013
  r=.0029+.004*min(1,t*13)+expand+lift*.38*sin(pi*t)+.0019*cos(21*a+t*4)
  puff=(.005 if style=='crop' else .018 if style=='flow' else .014)
  bow=max(0,u)*sin(t*pi*.95)*puff
  return (x-r*sin(a)+.004*sin(idx)*t*t,y+r*u-.004*t+.58*bow,z+lift*t*t+expand*t+bow)
 # Individual tapered locks at the hairline and parting. Keep their roots close
 # to the scalp to avoid holes in the profile when the head turns.
 for k in range(118):
  u=64*(k+rng.random()*.6)/118
  length=rng.uniform(.086,.283)
  r=rng.uniform(.0005,.0020)
  dx=(1.1 if style in ('flow','wave') else .27)*sin(u*.1)+.122
  low=crown(u,0,-.0003)
  depth=.001 if style=='crop' else rng.uniform(.0008,.0044)
  mid=crown(u+dx*.42,length*.42,r)
  high=crown(u+dx,length,.0006)
  end=(low[0],low[1],low[2]-depth)
  shade=co if k%4 else '382e28'
  tube(end,mid,.00032,shade,4,.00156,19)
  tube(mid,high,.00156,shade,4,.00054,19)
 for k in range(64):
  for r in range(9):
   lo=r/9;hi=(r+1)/9
   face([crown(k,lo),crown(k+1,lo),crown(k+1,hi),crown(k,hi)],co,19)
  if 11<k<53:
   pts=[crown(k+r*r*.24,r*.16,.0016) for r in range(6)]
   for a,b in zip(pts,pts[1:]):tube(a,b,.00085,'302527' if k%4 else '211d1b',4,.00035,19)
 oval(0,-.017,1.791,.042,.055,.015 if style in ('bald','thin') else .021,co,14)
 for s in [-1,1]:
  tube((s*.084*w,.027,1.641),(s*.084*w,.023,1.692),.0037,co,8,.008,19)
  for strand in range(6):
   angle=s*(1.09+strand*.036)
   pt=crown(angle*64/tau,.015,.001)
   tube((pt[0],pt[1],pt[2]-.008-.006*sin(strand*12.1)),crown(angle*64/tau,.24,.001),.0028,co,4,.006,19)
 if style in ('crop','curly','flow','wave'):
  # Tapered swept locks share the scalp contour and follow the part.
  # The roots and tips bury themselves at the hairline and the vertex.
  for tuft in range(138 if idx<3 else 71):
   ratio=tuft/(138 if idx<3 else 71)
   a=(ratio-.5)*3.09+rng.uniform(-.018,.018)
   u=cos(a)
   curl={'crop':.003,'wave':.017,'flow':.022,'curly':.015}[style]
   pitch=1 if style=='wave' else -1
   swing=curl*rng.uniform(.66,1.26)
   root=rng.uniform(-.008,.046)
   thickness=rng.uniform(.0014,.0033) if style!='crop' else rng.uniform(.00085,.0019)
   step0=rng.uniform(0,6.28)
   def strandpos(t):
    x,y,z=crown((a+.22*sin(a)*t)*64/tau,root+t*(.976-root))
    arc=sin(pi*t)
    curve=arc*(1+.11*cos(9*t+step0))
    return x+pitch*swing*curve+.002*sin(t*7+step0),y+curve*swing*.35,z+curve*swing*.66-.002
   for n in range(7):
    t=n/7
    size=lambda v:thickness*(.11+.89*sin(pi*v)**.6)
    tube(strandpos(t),strandpos(t+1/7),size(t),co if tuft%6 else '372821',5,size(t+1/7),19)
 if idx==0:
  # Tied back waves, with narrow, offset tips crossing the nape.
  oval(0,-.107,1.661,.06,.056,.069,co,18,19)
  for k in range(23):
   a=tau*k/23
   def tail(t):
    return (.046*cos(a)*(1-.55*t)+.01*sin(6*t+a),-.139+.032*sin(a)+.026*t*t,1.676-.152*t-.024*t*sin(a))
   for j in range(5):
    tube(tail(j/5),tail((j+1)/5),.011-j*.0011,co,6,.009 if j<4 else .0019,19)
  tube((0,-.131,1.642),(0,-.131,1.656),.05,'151c23',18)
 if female:
  oval(0,-.106,1.695,.061,.057,.062,co,12)
  if idx in (6,9):
   for i in range(7):oval(.012*sin(i*2),-.116,1.65-i*.029,.032,.03,.042,co,9)
 # Reduce crown height relative to the jaw, applied to both scalp and hair.
 for q,v in enumerate(m):
  z=v[2]
  if z>1.679:
   m[q]=(*v[:2],1.679+(z-1.679)*.784,*v[3:])
