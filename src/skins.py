def patch(grid,material=9,col='eff2f4',reverse=False):
 def tangent(i,j,di,dj):
  a=grid[max(i-di,0)][max(j-dj,0)];b=grid[min(len(grid)-1,i+di)][min(len(grid[0])-1,j+dj)]
  return tuple(x+y for x,y in zip(norm(sub(grid[i][j],a)),norm(sub(b,grid[i][j]))))
 vertices={}
 for i,row in enumerate(grid):
  for j,p in enumerate(row):
   a,b=tangent(i,j,1,0),tangent(i,j,0,1)
   n=norm(cross(b,a) if reverse else cross(a,b))
   vertices[i,j]=(*p,*n,*bytes.fromhex(col),material,0,0)
 for i in range(1,len(grid)):
  for j in range(1,len(grid[0])):
   ids=[(i-1,j-1),(i,j-1),(i,j),(i-1,j-1),(i,j),(i-1,j)]
   for k in ids[::-1] if reverse else ids:m.append(vertices[k])
def ramp(a):return max(0,min(1,a))
def sm(a):
 a=ramp(a);return a*a*(3-2*a)
def arc(y):return abs(abs(y)-baseW*.5)
def shoulder(y):return exp(-arc(y)**2/(.18 if mi==4 else .135))
def outer(y):
 t=ramp((abs(y)-d+.34)/.34)
 return w-.023+.044*shoulder(y)-(.19 if mi==3 else .256)*(1-sqrt(max(0,1-t*t)))
def waist(y):return belt+.025+(.074 if mi==4 else .026)*shoulder(y)-.054*sm((-y-d+.638)/.638)+.022*y/d
def wing(y,t,s,extra=0):
 e=arc(y);lower=.171+.056*sm((abs(y)-d+.24)/.24)
 if e<=r+.045:lower=r+sqrt(max(0,(r+.045)**2-e**2))
 top=waist(y);z=lower+(top-lower)*t**.98
 ht=ramp((z-.178)/(top-.178))
 delta=(.027+.017*shoulder(y))*sin(pi*ht)-.048*ht**8-.036*(1-ht)**11
 delta+=.008*exp(-((ht-.768)/.032)**2)-.006*exp(-((ht-.688)/.075)**2)
 delta-=(.041 if mi==4 else .016)*exp(-((ht-.29-.056*y)/.15)**2)*(1-shoulder(y))
 return (s*(outer(y)+delta+extra),y,z)
def bonnet(x,y):
 lat=abs(x)
 center=belt+.061+.018*sm((y-d+.38)/.38) if y>0 else belt+.068-(.136 if mi==4 else .089)*sm((-y+front*d)/(d+d*front))
 if mi==4 and y>0:center+=.067*exp(-((lat-.469)/.204)**2)*sm((1.68-y)/.9)
 z=center+.017*(1.-lat**2)+.025*exp(-((lat-.695)/.097)**2)
 if mi==4 and y<0:
  frontT=ramp((-y+front*d)/(d+d*front))
  z+=.022*exp(-((lat-.52+.063*frontT)/.114)**2)*sin(pi*frontT)
  z-=.014*exp(-((lat-.354)/.094)**2)*sin(pi*frontT)
  z-=.031*sm((frontT-.87)/.13)
 return x*(outer(y)-.048),y,z+(waist(y)-z)*lat**5
def line(a,b,n):return [a+(b-a)*i/n for i in range(n+1)]
def piping(points,rad,c,mat=0,n=6):
 for a,b in zip(points,points[1:]):tube(a,b,rad,c,n,f=mat)
def panels():
 ys=line(-d,d,98 if mi==4 else 60)
 for s in (-1,1):
  for t in range(31):ys.append(s*baseW*.5+(r+.04499)*cos(pi*t/30))
  for a in (-1,1):
   for gap in (.0454,.049,.065,.088):ys.append(s*baseW*.5+a*(r+gap))
  for t in (.0009,.004,.016,.027,.053,.096,.152):ys.append(s*(d-t))
 ys=sorted(set(ys+[d*front,d*back,.595]))
 for s in (-1,1):
  patch([[wing(y,t,s) for t in [0,.027,.081,.16,.29,.425,.56,.669,.724,.758,.79,.838,.91,.97,1]] for y in ys],reverse=s<0)
  for axle in (-1,1):
   strip=[wing(y,0,s) for y in ys if arc(y)<r+.09 and y*axle>0]
   patch([[(x,y,z),(x-s*.241,y,z)] for x,y,z in strip],0,'141519',s<0)
   piping(strip,.014,'17181b',0 if mi in (2,3) else 9,6)
   y=axle*baseW/2
   # Recessed wheel well. Moving tires, rotors and rims are separate parts.
   tube((s*(w-.32),y,r),(s*(w-.212),y,r),r*.966,'101114',42)
  doors=[-.793,.771] if mi==4 else [-.81,.136,.81]
  for y in doors:piping([wing(y+.049*(1.-t),t,s,.0015) for t in line(.075,.992,14)],.0049,'10141a',0,5)
  for y in doors[1:]:piping([wing(y-.141+j,.795,s,.012) for j in [-.084,-.07,.07,.084]],.015,'8b9397',26,9)
  for ht,rad,clr,flag in [(.054,.026,'1b2028',0),(.097,.006,'bbb9ab',26)]:
   piping([wing(y,ht,s,.012) for y in line(-.85,.85,20)],rad,clr,flag)
  if mi==4:
   for j in range(4):piping([wing(-.855+.051*j-.045*t,.35+.187*t,s,.006) for t in line(0,1,5)],.013,'121317')
  rail=[wing(y,1,s) for y in ys if y>=front*d and y<=(.595 if mi==4 else d*back)]
  patch([[(x,y,z),(x-s*.092,y,z-.006),(x-s*.104,y,z-.112)] for x,y,z in rail],0,'20202a',s<0)
  piping(rail,.009,'9b9892',26)
  x=s*(w+.088);y=d*front+.249
  tube((s*(w-.07),y+.021,belt+.054),(x,y-.012,belt+.139),.021,'262931',9,.043)
  mirrorShell(s,x,y,belt+.152)
 for end in (-1,1):
  row=[y for y in ys if y<=d*front] if end<0 else [y for y in ys if y>=(.595 if mi==4 else d*back)]
  xx=line(-1.,1.,78 if mi==4 else 50)
  patch([[bonnet(x,y) for y in row] for x in xx])
  for t in [-.649,.649]:piping([bonnet(t+.011*sin(y*4),y) for y in row],.0024,'24282e',0,4)
  def bumper(x,t):
   p=wing(end*d,t,1)
   bulge=.014*(1-x*x)*sin(pi*t)
   if mi==4 and end<0:bulge+=.010*sin(t*9)*(.25+.75*x*x)*(1-t**8)
   return p[0]*x,end*(d+bulge),p[2]+(bonnet(x,end*d)[2]-waist(end*d))*t
  patch([[bumper(x,t) for t in line(0.,1.,12)] for x in xx],reverse=end>0)
  if not(mi==4 and end>0):box(0,row[-1] if end<0 else row[0],belt-.049,w*1.817,.12,.189,'212426')
 if mi==4:
  box(0,.621,.581,1.59,.137,.584,'232428')
  for s in [-1,1]:
   a=s*.376;piping([(a+.168*cos(u),.416,.915+.18*sin(u)) for u in line(0,pi,18)],.024,'949797',26,10)
   box(a,.424,.877,.384,.129,.086,'25262a')
  def glasspt(t,k):return ((.801-.071*k)*t,-.894+.613*k+.112*t*t,.884+.441*k-.018*t*t+.021*(1-t*t))
  patch([[glasspt(t,k) for k in line(0,1,4)] for t in line(-1,1,24)],2,glass)
  for t in [-1,1]:tube(glasspt(t,0),glasspt(t,1),.039,'292932',10)
  for t in [0,1]:piping([glasspt(q,t) for q in line(-1,1,24)],.028,'292c31',0,9)
  tube((0,-.27,1.327),(0,-.168,1.239),.012,'202124');box(0,-.164,1.239,.231,.041,.064,'12151a')

exec(Path("mirror.py").read_text())
