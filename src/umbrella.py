# Local origin at the handle. Eight individually curved fabric panels,
# a tension seam, ribs and braces under the canopy.
origin()
group('CANOPY')
def arcPanel(i,u,t):
 a=(i+u)*tau/8
 r=.612*t*(1-.034*sin(pi*u)*t**5)
 z=1.018-.243*t**1.74+.026*sin(pi*u)*t*t
 return r*cos(a),r*sin(a),z
for k in range(8):
 for j in range(7):
  for l in range(5):
   a,b=l/5,(l+1)/5
   q,r=j/7,(j+1)/7
   if j==0:face([arcPanel(k,a,q),arcPanel(k,a,r),arcPanel(k,b,r)],'5a657a',40)
   else:face([arcPanel(k,a,q),arcPanel(k,a,r),arcPanel(k,b,r),arcPanel(k,b,q)],'5a657a',40)
   if j==6:
    face([arcPanel(k,a,.976),arcPanel(k,a,1.004),arcPanel(k,b,1.004),arcPanel(k,b,.976)],'988068')
  def rib(t):
   x,y,z=arcPanel(k,0,t);return x,y,z-.004
  tube(rib(j/7),rib((j+1)/7),.0041,'28242a',5)
 tube((0,0,.68),rib(.47),.004,'43434a',5)
 tube(arcPanel(k,0,1),arcPanel(k,0,1.033),.006,'22262a',6)
group('SHAFT')
cyl(0,0,-.124,1.177,.009,'39393b',9)
cyl(0,0,1.013,.061,.016,'252325',8,.011)
cyl(0,0,.644,.079,.018,'161719',8)
cyl(0,0,-.126,.214,.019,'7b4f31',9)
for j in range(10):
 def hook(i):
  a=pi*i/10
  return .045-.045*cos(a),0,-.119-.049*sin(a)
 tube(hook(j),hook(j+1),.016,'72462e',7)
