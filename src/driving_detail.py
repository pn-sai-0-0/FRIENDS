"""Close cockpit meshes. Positions in metres in the steering column frame."""
origin()
def shell(rows,colour,material,reverse=False):
 for row,other in zip(rows,rows[1:]):
  for j in range(len(row)):
   quad=[row[j-1],row[j],other[j],other[j-1]]
   face(quad[::-1] if reverse else quad,colour,material)
def segment(path,rad,colour,material,n=12):
 # Parallel transport the section along the knuckles to prevent twisted joints.
 rings=[]
 u=(0,0,1)
 for k,p in enumerate(path):
  axis=norm(sub(path[min(k+1,len(path)-1)],path[max(0,k-1)]))
  if abs(sum(a*b for a,b in zip(u,axis)))>.98:u=(1,0,0)
  b=norm(cross(axis,u));u=cross(b,axis)
  rings.append([tuple(p[j]+rad[k]*(u[j]*cos(i*tau/n)+b[j]*sin(i*tau/n)) for j in range(3)) for i in range(n)])
 shell(rings,colour,material)
def wheelpoint(theta,phi):
 # Padded rim with inward thumb rests and a shallow flattened lower edge.
 c,s=cos(theta),sin(theta)
 u=.171+(.0182+.0048*exp(-((s-.318)/.11)**2))*cos(phi)
 return (c*u,.0187*sin(phi),s*u+max(0,-s-.88)**2*.56)
group('STEER')
m.clear()
shell([[wheelpoint(tau*(i%120)/120,tau*j/20) for j in range(20)] for i in range(121)],'272329',42,False)
def onRim(a,r,y):
 return (r*cos(a),y,r*sin(a)+max(0,-sin(a)-.88)**2*.56)
for k in range(198):
 a=tau*k/198
 for t in (1,-1):
  tube(onRim(a,.158+t*.0009,-.0132),onRim(a+.017,.158-t*.0009,-.0144),.00064,'b48b69',4)
for k in range(12):
 a=pi/2-.047+.008*k
 tube(onRim(a,.157,-.013),onRim(a,.171,-.0191),.00086,'bc7640',5)
 tube(onRim(a,.171,-.0191),onRim(a,.185,-.012),.00086,'bc7640',5)
for s in (-1,1):
 tube((s*.03,0,-.007),(s*.156,0,.018),.026,'282529',12,.017,42)
 tube((s*.05,-.019,-.022),(s*.148,-.013,.003),.004,'787b80',8,.002,26)
 tube((s*.03,0,-.041),(s*.061,0,-.147),.012,'4b484b',8)
 tube((s*.032,-.012,-.044),(s*.061,-.011,-.145),.004,'a78c67',8,.002,26)
 for j in range(3):
  x=s*(.083+.019*j)
  box(x,-.022,.002+j*.003,.017,.006,.021,'17191c')
  box(x,-.0255,.002+j*.003,.006,.001,.0013,'ddd9cf')
  if j==2:box(x,-.0255,.002+j*.003,.0013,.001,.006,'ddd9cf')
 tube((s*.046,.051,.012),(s*.197,.061,.021),.007,'16181c',10)
 tube((s*.161,.061,.019),(s*.208,.063,.023),.012,'191b21',14)
tube((0,-.037,0),(0,.046,0),.068,'26262a',36,.057,42)
tube((0,-.040,0),(0,-.037,0),.051,'28272a',32,.062,42)
for j in range(3):
 t=tau*j/3
 tube((.018*sin(t),-.041,.018*cos(t)),(.018*sin(t+tau/3),-.041,.018*cos(t+tau/3)),.0019,'b9986e',8,f=26)
# Each mesh has its origin on the centreline of the leather rim at +/- 56 degrees
# from the top. A curved thumb opposes the four articulated, tapering fingers.
for sign0 in (1,-1):
 group('GRIPR' if sign0>0 else 'GRIPL')
 m.clear()
 def handpt(r,y,t):
  angle=.565+t/.171
  return (sign0*((.171+r)*cos(angle)-.144424),y,(.171+r)*sin(angle)-.09156)
 def tendon(points,r,mc=43,co=skin):
  segment([handpt(*p) for p in points],r,co,mc)
 # Palm to wrist with extensor channels, webbing, and a thicker thenar pad.
 rows=[]
 for yy,cr,ct,w,h in [(-.080,-.001,-.039,.001,.001),(-.069,.002,-.032,.019,.022),(-.056,.003,-.026,.024,.029),(-.042,.004,-.018,.026,.032),(-.027,.005,-.009,.031,.038),(-.019,.007,-.004,.031,.041),(-.008,.013,.001,.022,.04),(.004,.021,.001,.014,.037),(.009,.024,0,.004,.022)]:
  def dorsum(a):
   t=sin(a)
   channel=.0015*cos(t*11+.17)*max(0,cos(a))**2
   return handpt(cr+(w+channel)*cos(a),yy+.003*t,ct+h*t)
  rows.append([dorsum(tau*k/44) for k in range(44)])
 shell(rows,skin,43,sign0>0)
 for k in range(4):
  t=.0305-.0196*k
  r=[.010,.0102,.00945,.0085][k]
  b=.002*(k==3)
  tendon([(.013,-.032,t*.74-.006),(.023,-.018,t*.91),(.027,-.007,t),(.027,.006,t),(.022,.016,t+.0007),(.016,.023,t+.001),(.006,.027,t),(-.002,.028,t-.0009),(-.014+b,.024,t-.001),(-.023+b,.016,t-.002),(-.025+b,.009,t-.002),(-.025+b,.006,t-.002)],
   [r*.72,r,r*1.09,r,r*.945,r,r*.91,r*.89,r*.82,r*.78,r*.52,.0001])
  for crease in (0,.002):
   tendon([(.0348,.001+crease,t-.004),(.0367,.0012+crease,t),(.0346,.001+crease,t+.004)],[.00016,.00046,.00012],44,'8d5040')
  tendon([(-.029+b,.009,t-.002),(-.030+b,.013,t-.002),(-.029+b,.017,t-.002)],[.0011,.0036,.0014],45,'e2b198')
 tendon([(.001,-.04,-.018),(-.010,-.034,.003),(-.018,-.027,.017),(-.024,-.023,.027),(-.026,-.014,.039),(-.027,-.01,.053),(-.025,-.008,.060),(-.025,-.007,.063)],[.014,.018,.017,.014,.012,.011,.007,.0001])
 tendon([(-.022,-.021,.044),(-.024,-.021,.049),(-.025,-.018,.056),(-.025,-.016,.058)],[.0021,.0045,.004,.0014],45,'d29882')
# Metal and dark acetate frame with curved polarized lenses, bridge and temples.
group("EYEWEAR")
for side0 in (1,-1):
 def lensPt(a,t):
  def power(v):return (1 if v>=0 else -1)*abs(v)**.713
  u,v=power(cos(a))*t,power(sin(a))*t
  x=.044+.0331*u+.0024*v
  return side0*x,.139-.014*u-.0034*t*t,1.653+.0227*v+.0014*u
 def edge(a,r):
  x,y,z=lensPt(a,r)
  return (x,y-.0012,z)
 shell([[lensPt(tau*k/52,r/8) for k in range(52)] for r in range(9)],'1a3635',46,side0<0)
 for k in range(52):
  a=tau*k/52
  tube(edge(a,1),edge(a+tau/52,1),.0027 if sin(a)>0 else .00185,'281e1a',8,f=47)
  tube(edge(a,.973),edge(a+tau/52,.973),.00066,'aa8350',6,f=26)
 tube((side0*.013,.148,1.666),(0,.15,1.665),.0023,'b29063',9,f=26)
 tube((side0*.013,.147,1.659),(0,.149,1.661),.00145,'956841',8,f=26)
 tube((side0*.075,.123,1.665),(side0*.093,.093,1.667),.0036,'281f1c',9,.004,47)
 tube((side0*.093,.093,1.667),(side0*.101,.008,1.661),.004,'221e19',9,.0025,47)
 tube((side0*.101,.008,1.661),(side0*.098,-.020,1.639),.0025,'211c1b',7)
 oval(side0*.081,.111,1.666,.002,.005,.002,'d7ad66',8,26)
