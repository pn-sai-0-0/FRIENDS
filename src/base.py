"""Build original game meshes, in metres. X right, Y forward, Z up."""
from math import sin,cos,pi,sqrt,radians
import random as R, json, os,struct,zlib,base64
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
dir=Path(__file__).resolve().parent
os.chdir(dir)
R.seed(4932)
pick=R.choice; rand=R.uniform; tau=pi*2
white='f4e4c1'; dark='242638'; ink='142433'; gold='ffb329'; iron='364253'; glass='214453'; sun='fff4c5'; red='d34432'; green='287868'
walls=[]; groups={}; labels=[]; poses=[]
def group(a):
 global m
 m=groups.setdefault(a,[])
def origin(x=0,y=0,z=0,a=0):
 global off,rot_c,rot_s
 off=(x,y,z); rot_c,rot_s=cos(a),sin(a)
def tf(v):
 x,y,z=v
 return off[0]+x*rot_c-y*rot_s, off[1]+y*rot_c+x*rot_s, off[2]+z
def sub(p,q): return [a-b for a,b in zip(p,q)]
def cross(p,q):
 a,b,c=p; x,y,z=q
 return b*z-y*c,c*x-a*z,a*y-b*x
def norm(v):
 d=sqrt(sum(a*a for a in v)) or 1
 return [a/d for a in v]
def face(pts,col,flag=0,tex=-1):
 pts=[tf(p) for p in pts]
 n=norm(cross(sub(pts[1],pts[0]),sub(pts[2],pts[0])))
 if not any(n):return
 uv=[(0,1),(1,1),(1,0),(0,0)] if tex>=0 else [(0,0)]*4
 for i in ([0,1,2,0,2,3] if len(pts)==4 else [0,1,2]):
  u,v=uv[i]
  m.append((*pts[i],*n,*bytes.fromhex(col),flag,(tex%4+u*.996+.002)/4 if tex>=0 else 0,(tex//4+v*.98+.01)/32 if tex>=0 else 0))
def box(x,y,z,w,d,h,col,a=0,f=0):
 C,S=cos(a)*.5,sin(a)*.5
 q=[(x+i*C*w-j*S*d,y+i*S*w+j*C*d,z+k*h*.5) for k in [-1,1] for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]]
 for ids in [[0,3,2,1],[4,5,6,7],[0,1,5,4],[1,2,6,5],[2,3,7,6],[3,0,4,7]]: face([q[i] for i in ids],col,f)
def tube(p,q,r,col,n=7,r2=None,f=0):
 v=norm(sub(q,p)); u=norm(cross(v,[0,0,1] if abs(v[2])<.95 else [0,1,0])); b=cross(v,u)
 def ring(p,r):
  return [tuple(p[j]+r*(u[j]*cos(i*tau/n)+b[j]*sin(i*tau/n)) for j in range(3)) for i in range(n)]
 a=ring(p,r); e=ring(q,r if r2 is None else r2)
 for i in range(n):
  face([a[i-1],a[i],e[i],e[i-1]],col,f)
  if i>1:
   face([a[0],a[i],a[i-1]],col,f); face([e[0],e[i-1],e[i]],col,f)
def cyl(x,y,z,h,r,col,n=10,r2=None,f=0): tube((x,y,z),(x,y,z+h),r,col,n,r2,f)
def sign(x,y,z,w,h,text,bg,fg=white):
 key=(text,bg,fg)
 if key not in labels: labels.append(key)
 face([(x-w/2,y,z-h/2),(x+w/2,y,z-h/2),(x+w/2,y,z+h/2),(x-w/2,y,z+h/2)],'ffffff',3,labels.index(key))
def wall(x,y,w,d,h):
 x,y,_=tf([x,y,0]); W=(abs(rot_c)*w+abs(rot_s)*d)*.5; D=(abs(rot_s)*w+abs(rot_c)*d)*.5
 walls.append([round(t,3) for t in [x-W,y-D,x+W,y+D,h]])
origin(); group('Road')
box(0,0,-.15,100,68,.3,'464551',f=1)
for i in [-1,1]:
 box(i*14.3,0,.06,20,68,.12,'968581')
 for j in range(-32,34):
  box(i*4.29,j,.06,.23,.985,.15,white if j%2 else '393644')
 box(i*3.96,0,.004,.09,66,.004,'f6c260',f=1)
for j in range(-32,34,4):box(0,j,.005,.105,1.7,.004,'eddfbc',f=1)
for j in [-14,14,28]:
 for i in range(-5,6):box(i*.72,j,.006,.36,2.3,.004,'d3c6ac',f=1)
for i in range(300):
 x=rand(-4,4); y=rand(-28,31)
 box(x,y,.009,rand(.035,.095),rand(.03,.13),.008,pick(['ba7752','d99e3e','815337']),rand(-2,2))
box(0,36,.045,90,4,.09,'cbb39b');box(0,38,.24,90,.33,.48,'c5b49c')
box(0,135,-.65,470,199,.3,'36798d',f=4)
for j in range(180):
 box(rand(-76,76),rand(39,120),-.47,rand(.5,6),.13,.1,'8bb7bc',f=4)
exec(Path("skyline.py").read_text())
for i in range(20):
 x=pick([-1,1])*rand(30,70); h=rand(8,28)
 surround(x,rand(-55,25) if x<0 else rand(-13,25),h,rand(6,13),rand(8,18),i)
def shop(idx,name,col,accent,floors):
 group('Block_%02d'%idx)
 w=8.92; h=floors*3.1+3.7
 wall(0,4.5,9,9,h);box(0,4.6,h/2,w,9,h,col)
 box(0,0,1.55,8.3,.26,3.1,ink)
 for i in range(-3,4):
  box(i*1.1,-.16,1.47,1.05,.1,2.53,pick([glass,'387076','623836','f8ad55']),f=2)
  for k in [1.04,2.31]:box(i*1.1,-.23,k,1.08,.055,.053,iron)
 for x in (-4.23,0,4.23):
  box(x,-.23,1.67,.34,.56,3.35,col)
  box(x,-.23,.39,.43,.63,.78,accent)
 box(0,-.28,3.21,8.75,.42,.99,accent)
 sign(0,-.51,3.23,8.52,.85,name,accent)
 for i in range(16 if idx%4 in (0,3) else 0):
  x=-4.05+i*.54; co=accent if i%2 else white
  face([(x-.27,-.42,2.78),(x-.27,-1.65,2.48),(x+.27,-1.65,2.48),(x+.27,-.42,2.78)],co)
  box(x,-1.65,2.41,.539,.05,.17,co)
 if idx%4 in (1,2):
  box(0,-.77,2.74,8.9,1.35,.11,'445158')
  for x in [-3.7,-1.9,0,1.9,3.7]:
   box(x,-1.22,2.65,1.19,.076,.045,'ffe0a3',f=5)
   tube((x,-1.38,2.78),(x,-.34,3.5),.018,iron)
 if idx%3==0:
  for xx in [-4.18,-3.93,3.93,4.18]:
   box(xx,-.347,h*.5+.23,.109,.117,h-.13,'dac4a6')
 if idx%4==1:
  for xx in [-4.3,-2.24,2.24,4.3]:
   box(xx,-.471,(h+3.71)*.5,.31,.92,h-3.57,'b9b3a9')
 for j in range(floors):
  z=4+j*3.1
  box(0,-.06,z-.23,w+.12,.42,.22,white)
  for x in [-2.88,0,2.88]:
   box(x,0,z+1.26,1.67,.26,1.81,white)
   box(x,-.157,z+1.26,1.48,.09,1.66,pick([glass,glass,ink,'ce9458','547683']),f=2)
   box(x,-.224,z+1.26,.066,.07,1.66,iron)
   box(x,-.22,z+1.57,1.7,.065,.065,iron)
   box(x,-.24,z+2.37,2.18,.74,.105,accent)
  if (idx+j)%3!=0 and idx%4!=1:
   box(0,-.41,z+.08,8.27,1.4,.18,white)
   for k in [0.32,.68,1.04]:box(0,-1.1,z+k,8.24,.055,.056,iron)
   for i in range(-7,8):box(i*.58,-1.11,z+.57,.045,.045,.99,iron)
   for i in range(3):
    x=rand(-3.7,3.7)
    cyl(x,-.75,z+.17,.32,.13,'b45539',7,.21)
    for _ in range(4):tube((x,-.75,z+.48),(x+rand(-.22,.22),-.8,z+rand(.61,1.01)),.105,'4b733e',4,.008)
 box(0,4.5,h,w+.2,9.25,.23,white)
 box(0,.05,h+.32,w,.18,.72,col)
 for j in range(2):
  x=rand(-3.3,3.3);cyl(x,rand(2,4),h+.1,1.69,.81,'303643',10)
 if idx%2:
  x=3.94;box(x,-.24,5.76,1.04,.66,.67,'e5d4bb')
  for j in range(5):box(x,-.59,5.54+j*.107,.86,.04,.045,'686274')
 if idx in (3,12,5,9):
  for x in [-2.36,2.36]:
   wall(x,-.89,2,1,1);box(x,-.86,.56,2,.94,.94,'834333')
   box(x,-.86,1.1,2.11,1,.09,'d7ad7f')
   for j in range(6):
    if idx==3:cyl(x+j*.22-.57,-1,1.14,.34,.096,'c9b491',6)
    else:cyl(x+j*.26-.64,-1,1.14,rand(.22,.41),.118,pick(['be4921','a3ac53',gold]),6)
def auto():
 wall(0,0,1.47,2.85,1.89)
 box(0,0,.51,1.47,2.38,.27,'232633')
 for x,y in [(-.68,.85),(.68,.85),(0,-1.13)]:
  tube((x-.115,y,.33),(x+.115,y,.33),.316,'191f29',12)
  tube((x-.12,y,.33),(x+.12,y,.33),.16,'b4ada3',10)
 box(0,.66,.87,1.47,1.08,.62,gold)
 box(0,1.16,1.27,1.5,.22,1.27,'242638')
 box(0,1.29,1.45,.9,.04,.34,glass)
 box(0,-1.12,.91,1.29,.4,.61,gold)
 box(0,0,1.805,1.48,2.48,.13,'272333')
 box(0,-1.16,1.46,1.27,.024,.63,glass,f=2)
 box(0,.48,1.07,1.17,.46,.19,'613d35')
 box(0,-.43,.607,.65,.32,.086,'3b373c')
 for x in [-.64,.64]:
  for y in [-1.12,.21]:cyl(x,y,.57,1.26,.045,iron)
  box(x,-1.07,1.41,.08,.38,.71,gold)
  box(x*.75,-1.34,.95,.22,.055,.16,sun,f=5)
  box(x*.83,1.3,.77,.16,.05,.28,red,f=5)
 box(0,-1.33,.67,.56,.04,.16,'fcc229')
 sign(0,-1.36,.67,.54,.135,'TN 07  1500','f0b72b','111326')
 box(0,-.64,1.948,.5,.22,.19,gold)
 sign(0,-.76,1.948,.46,.16,'AUTO','fbb638','192336')
names=['ANBU   •   STORES','KAVI   CINEMAS','SUDHA  •  CLINIC','மணி தேநீர் கடை','LOTUS   PHARMACY','FLOWER   MARKET','MADRAS   PRESS','THE   BOOK   CLUB','LITTLE   TAILORS','IDLI   &   DOSA','SEA   VIEW   LODGE','CYCLE   WORKS','FRUIT   MARKET','SUNRISE   TRAVELS']
for k in range(14):
 side=1 if k>=7 else -1; y=-27+(k%7)*9
 origin(7.6*side,y,0,side*-pi/2)
 shop(k,names[k],pick(['efba88','72b7b4','e89578','d1c9bb','e0aec1','86a7bc','e8c477']),[green,'963348','345176','a83d24',green,'a84253','3f5166'][k%7],pick([1,2,2,3,4]))
for j,(x,y,a) in enumerate([(-3,-6,-.12),(3,10,3.16),(-3,24,.05),(3,-22,0),(3,29,.16)]):
 group('Auto_%d'%j);origin(x,y,0,a);auto()
def palm(h):
 col='936445'
 wall(0,0,.6,.6,h)
 lean=rand(-1.22,1.22)
 for i in range(9):
  t=i/9;u=t+1/9;tube((0,lean*t*t,h*t),(0,lean*u*u,h*u),.25-.095*t,col if i%2 else '785146',13,.232-.095*t,23)
 for j in range(12):
  a=j*2.4;l=rand(2.1,3.72);rise=rand(.35,2.28)
  def pt(t,b=0):
   return (cos(a)*l*t-b*sin(a),lean+sin(a)*l*t+b*cos(a),h+rise*t*2-(rise+1.23)*t*t-abs(b)*.66)
  co=pick(['456c39','2b6146','516933','608440','356346'])
  for k in range(9):
   t=k/9;u=t+1/9;b=.03+.37*sin(t*pi)**.6
   for d in [-1,1]:
    face([pt(t),pt(t+.045,d*b*.14),pt(u+.045,d*b*.14),pt(u)],co)
    for subleaf in range(3):
     r0=t+.036*subleaf
     a1=d*b*(.79+.18*sin(43*r0+j*11))
     # Individual palm leaflets catch sunlight along their folded edges.
     leaf=pt(r0+.135,a1)
     tip=(leaf[0],leaf[1],leaf[2]-.13-.16*abs(a1))
     face([pt(r0),tip,pt(r0+.031)],co,15)
     face([pt(r0+.031),tip,pt(r0+.04)],'83934b',15)
 for j in range(4):cyl(.21*cos(j*1.55),lean+.21*sin(j*1.55),h-.31,.34,.18,'8c9a37',6)
group('Palms')
for side in [-1,1]:
 for y in [-25,-13,-3.2,7,17,27,35]:
  origin(side*4.79,y+rand(-1,1));palm(rand(6.3,11.6))
for x in [-18,-11,-7,8,12,17]:
 origin(x,36);palm(rand(6,10))
group('Power')
for side in [-1,1]:
 for y in [-21,-9,3,15,27]:
  origin(side*4.78,y)
  wall(0,0,.25,.25,7);cyl(0,0,0,7.6,.107,'686058')
  tube((0,0,5.28),(-side*1.52,0,5.89),.05,iron)
  box(-side*1.59,0,5.89,.94,.36,.13,iron)
  box(-side*1.59,0,5.8,.8,.31,.066,'ffda8a',f=5)
  for z in [6.73,7.27]:
   box(0,0,z,1.25,.106,.105,iron)
   for x in [-.53,.53]:
    cyl(x,0,z,.2,.077,ink,5)
    if y<27:
     def p(t):return x,t*12,z+.16-3*t*(1-t)
     for i in range(9):tube(p(i/9),p((i+1)/9),.017,'242733',3)
  if side<0:
   def p(t):return 9.56*t,0,7.3-4*t*(1-t)
   for j in range(20):
    t=j/20;u=t+.05;tube(p(t),p(u),.014,ink,3)
    x,_,z=p(t);face([p(t),(x+.14,0,z-.37),p(u)],pick(['e66932','f9da87','209b89','b64449']))
group('Promenade')
origin()
for x in range(-28,30,3):
 cyl(x,37,.08,.67,.11,iron,6)
 box(x,37,.61,3,.055,.06,iron)
for x,y in [(-5,12),(5,-5),(5,21),(-5,-17),(5,3)]:
 origin(x,y);wall(0,0,.68,1.82,.613)
 for j in range(4):box(-.21+j*.14,0,.57,.12,1.81,.085,'a66443')
 for j in [-.64,.64]:box(0,j,.31,.39,.11,.48,iron)
for x,y in [(-5.25,1.9),(-5.22,8.75),(5.25,-.8),(5.3,25.2)]:
 origin(x,y);wall(0,0,.57,.57,.9);cyl(0,0,.12,.74,.27,'266359');cyl(0,0,.85,.1,.3,iron)
origin()
for j in range(5):
 group(['Rohit','Amal','Gopal','Vendor','Driver'][j])
 shirt=['197f86','d7683b','ffba42','efe1c5','8e5572'][j];skin=['ad6640','84452f','be7449','9a5138','8a4c30'][j]; hair='211c27'
 # actors face +Y
 for side in [-1,1]:
  x=side*.106
  group('Leg%d_%d'%(j,side))
  tube((x,0,.13),(x,0,.89),.078,'26354d',8,.102)
  box(x,.039,.084,.163,.28,.102,'e9decd')
  box(x,.039,.035,.172,.292,.037,'a78e76')
  group('Arm%d_%d'%(j,side))
  tube((side*.273,0,.88),(side*.235,0,1.36),.062,skin,8,.082)
  tube((side*.26,0,1.12),(side*.226,0,1.39),.089,shirt,8,.094)
  cyl(side*.275,0,.79,.124,.063,skin,8)
  if side==1:cyl(.275,0,.91,.05,.071,ink,8)
 group(['Rohit','Amal','Gopal','Vendor','Driver'][j])
 # lofted clothing and face
 def loft(levels,co):
  rows=[[(x*cos(a*pi/6),y*sin(a*pi/6)+cy,z) for a in range(12)] for z,x,y,cy in levels]
  for q,r in zip(rows,rows[1:]):
   for i in range(12):face([q[i-1],q[i],r[i],r[i-1]],co)
 loft([(.79,.205,.14,0),(1,.19,.142,0),(1.32,.237,.154,0),(1.397,.239,.13,0),(1.45,.096,.082,0)],shirt)
 cyl(0,0,1.39,.17,.085,skin)
 loft([(1.455,.066,.063,.052),(1.52,.112,.12,.03),(1.625,.137,.135,.022),(1.739,.12,.122,0)],skin)
 loft([(1.54,.116,.094,-.05),(1.65,.145,.141,-.016),(1.717,.154,.156,.012),(1.785,.13,.127,.013),(1.825,.05,.056,.035),(1.831,.001,.001,.04)],hair)
 for side in [-1,1]:
  box(.054*side,.149,1.605,.027,.012,.021,hair)
  box(.054*side,.149,1.637,.055,.01,.012,hair)
  cyl(side*.133,0,1.542,.081,.023,skin,6)
 box(0,.15,1.51,.058,.01,.012,'603534')
 box(0,.159,1.57,.032,.039,.042,skin)
 if j==1 or j==4:box(0,.148,1.54,.104,.026,.023,hair)
 if j<3:
  for side in [-1,1]:
   tube((side*.131,.132,1.07),(side*.152,.096,1.412),.03,ink)
   tube((side*.152,.096,1.412),(side*.147,-.121,1.396),.03,ink)
  box(0,-.178,1.155,.367,.196,.49,'23304a')
  box(0,-.286,1.06,.303,.054,.204,'374963')
  box(0,-.32,1.135,.27,.01,.016,'df8c41')
  box(0,-.286,1.3,.11,.031,.065,'c87c41')
 group('Coat%d'%j)
 loft([(.69,.238,.174,0),(1.37,.275,.169,0),(1.454,.101,.088,0)],'ef9f24')
 cyl(0,0,1.68,.104,.211,'ffb723',12,.138)
 cyl(0,0,1.78,.066,.138,'ffb723',12,.025)
def atlas():
 im=Image.new('RGB',(2048,1024)); d=ImageDraw.Draw(im)
 for i,(t,bg,fg) in enumerate(labels):
  x,y=i%4*512,i//4*128
  d.rectangle((x,y,x+511,y+127),fill='#'+bg)
  d.rectangle((x+6,y+7,x+504,y+120),outline='#'+fg,width=3)
  tamil='/usr/share/fonts/truetype/noto/NotoSansTamil-Bold.ttf'
  latin='/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
  font=ImageFont.truetype(tamil if 'ம' in t else latin,70)
  box=d.textbbox((0,0),t,font=font)
  a=Image.new('L',(box[2]-box[0]+8,box[3]-box[1]+8))
  ImageDraw.Draw(a).text((4-box[0],4-box[1]),t,font=font,fill=255)
  w=min(459,int(a.width*85/a.height))
  im.paste('#'+fg,(x+256-w//2,y+23,x+256-w//2+w,y+108),a.resize((w,85)))
 im.save('signs.png')
if not Path('signs.png').exists() or os.getenv('REDRAW_SIGNS')=='1':atlas()
obj=dict(groups=groups,walls=walls)
Path('street.json').write_text(json.dumps(obj,separators=(',',':')))
print(len(labels),len(walls),sum(len(g) for g in groups.values())//3,'triangles',len(groups),'groups')
