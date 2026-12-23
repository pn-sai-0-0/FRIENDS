# Rough weathered stones, rounded edges with several independent fracture planes.
stoneRng=R.Random(8020)
def boulder(x,y,z,h,r,co):
 rr=stoneRng.uniform
 squash=rr(.65,1.14)
 rotation=rr(-pi,pi)
 planes=[]
 for k in range(7):
  ang=k*.8976+rr(-.27,.27);nz=rr(-.41,.63)
  planes.append((cos(ang),sin(ang),nz,rr(.62,.98)))
 a,b=rr(-.374,.374),rr(-.203,.203)
 def stone(u,t):
  dx=cos(u)*cos(t);dy=sin(u)*cos(t);dz=sin(t)
  m=max(1.,abs(dz)*1.18)
  for p,q,n,l in planes:m=max(m,(p*dx+q*dy+n*dz)/l)
  m=(1.+.059*sin(u*4+t*3)+.058*cos(t*6-u*2)+rr(-.03,.03))/m
  px,py=m*dx*r,m*dy*r*squash
  return x+px*cos(rotation)-py*sin(rotation),y+px*sin(rotation)+py*cos(rotation),z+h*(.5+.61*m*dz)+a*px+b*py
 low=(x,y,z)
 for j in range(8):
  t=(j-3.5)*pi/9
  row=[stone(i*tau/15,t) for i in range(15)]
  for i in range(15):
   if not j:face([low,row[i],row[i-1]],co,32)
   else:
    face([prev[i-1],prev[i],row[i-1]],co,32)
    face([prev[i],row[i],row[i-1]],co,32)
  prev=row
 for i in range(15):face([row[i-1],row[i],(x,y,z+h)],co,32)
def scree(s):
 for j in range(8):
  u=s+j*.302
  x=road(u)+stoneRng.uniform(9.08,11.81)
  boulder(x,-34-u,-2.065,stoneRng.uniform(.38,.933),stoneRng.uniform(.224,.582),stoneRng.choice(['867767','57544e','81776a','4b4b42']))
