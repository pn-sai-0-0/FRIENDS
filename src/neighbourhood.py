# Green canopy, Tamil placards, tree wells, pole fittings and bougainvillea.
# Keep new ground props inside existing pole and palm footprints.
group('Promenade')
origin()
st=R.getstate()
R.seed(2355)
def leaf(a,az,r,c):
 x,y,z=a
 dx,dy=r*cos(az),r*sin(az)
 ht=rand(-.56,.6)*r
 A=x-dx*.38,y-dy*.38,z+.31*ht
 B=x-dx*.05-dy*.255,y-dy*.05+dx*.255,z+.105*r
 C=x+dx*.68,y+dy*.68,z+ht
 D=x+dx*.116+dy*.26,y+dy*.116-dx*.26,z-.06*r
 face([A,D,C,B],c,15)
def tuft(p,r,density,petals=False):
 x,y,z=p
 for j in range(density):
  a=j*2.39993
  L=r*rand(.01,1)**.4
  Z=(r-L)*.5+r*rand(-.4,.35)
  v=(x+L*cos(a),y+L*sin(a),z+Z)
  shade=['223825','253c1b','3a5624','2f502d'] if Z<0 else ['476727','5d8036','69843e','466727','92a541']
  leaf(v,a+rand(-.38,.38),rand(.095,.243) if r>.4 else rand(.063,.149),pick(shade))
  if petals and j%5==0:
   for b in (0,1,2):leaf(v,b*2.05,.07,pick(['d23c5c','9c1e51','fc627a','c62b5c']))
# Clumping foliage at the perimeter of the original trees.
for j,b in enumerate(walls):
 if abs(b[2]-b[0]-.60)>.015 or b[4]<6:continue
 x,y=(b[2]+b[0])*.5,(b[1]+b[3])*.5
 if abs(x)<4 or abs(x)>6.5:continue
 side=1 if x>0 else -1
 for k in range(10):
  a=tau*k/10
  h0=rand(.62,1.34)
  tube((x+.218*cos(a),y+.218*sin(a),h0),(x+.293*cos(a),y+.293*sin(a),.129),.028,'594334',6,.054)
 for k in range(73):
  a=tau*k/73
  v=x+rand(.175,.308)*cos(a),y+rand(.183,.297)*sin(a),.135
  leaf(v,a,rand(.083,.152),pick(['506421','56652a','808e3b','434723']))
 if j%2:continue
 # Branches fork over the road, clear of pedestrians and traffic.
 for i in range(4):
  a=(pi if side>0 else 0)+rand(-1.37,1.37)
  A=(x,y,3.13+rand(.2,.95))
  B=(x+cos(a)*.54,y+sin(a)*.62,4.55+rand(-.24,.31))
  C=(x+cos(a)*1.544,y+sin(a)*1.59,5.1+rand(-.36,.44))
  tube(A,B,.118,'594b38',9,.081);tube(B,C,.078,'635139',8,.039)
  for k in range(5):
   b=a+rand(-1.37,1.37);d=rand(.42,1.52)
   E=C[0]+cos(b)*d,C[1]+sin(b)*d,C[2]+rand(-.08,1.02)
   tube(C,E,.038,'5c4f39',6,.012)
   tuft(E,rand(.46,.89),143)
for side in [-1,1]:
 for k in range(7):
  y=k*9-27
  origin(side*7.6,y,0,-side*pi/2)
  x=3.87*(-1 if k%2 else 1)
  if k in (0,2,3,5,6):
   for a in range(6):
    xx=rand(-3.8,3.85); z=rand(4.06,4.47)
    tube((xx,-.15,4.21),(xx,-1.05,z),.018,'645039')
    for t in range(4):
     tuft((xx+.077*sin(t),-1.108,z-.213*t),.24,23,k in (2,3,5))
   for j in range(5):
    x0=j*1.46-2.9
    box(x0,-.938,4.148,.78,.29,.34,'865039')
    box(x0,-.938,4.303,.844,.31,.067,'b6724d')
    tuft((x0,-1.04,4.487),.419,50,k%2==1)
  # Hanging signs use the original lettering, with two faces.
  post=-3.46
  box(post,-.821,3.794,.076,1.27,.083,'403e34')
  if (side<0 and k in (0,2,3,5)) or (side>0 and k in (0,2,4)):
   box(post,-1.724,3.286,.113,.883,.812,'3b473e')
   for q in [-1,1]:
    origin(side*5.877,y+post*(-side)+q*.064,0,float(q>0)*pi)
    sign(0,0,3.292,.85,.731, ({0:'கடை',2:'கிளினிக்',3:'டீ',5:'பூ'} if side<0 else {0:'நூல்',2:'இட்லி',4:'சைக்கிள்'})[k],'254741','f1cd8e')
 origin()
 for y in [-21,-9,3,15,25.5]:
  x=4.78*side
  for z in (.184,.287,1.57,2.346,3.171,3.278):
   cyl(x,y,z,.056,.123,'403f3e',12)
  for j in range(5):
   a=.24+j*.86
   tube((x+.11*cos(a),y+.11*sin(a),.13),(x+.11*cos(a),y+.11*sin(a),3.23),.009,'35302a',6)
  for j in range(2):
   box(x-.112*side,y,2.928+j*.362,.12,.293,.293,'66645b')
   box(x-.172*side,y,2.928+j*.362,.018,.242,.216,'444342')
   for k in range(4):box(x-.187*side,y,2.91+j*.362+.023*k,.018,.181,.008,'afaaa0')
  for j in range(12):
   a=2.4*j
   leaf((x+.198*cos(a),y+.212*sin(a),.139),a,.145,'707238')
# Planting along the far side of the seawall.
origin()
for side in (-1,1):
 for k in range(21):
  tuft((side*(6.85+.631*k),37.944,.591),.48,82,k%3==0)
R.setstate(st)
