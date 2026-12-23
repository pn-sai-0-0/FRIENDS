# Two physical interiors, in metres. No collisions or triangles from the street.
openingSeed=R.getstate();R.seed(1993)
def paper(quad,region,f=30):
 x,y,w,h=region
 old=len(m);face(quad,'ffffff',f)
 assert len(m)==old+6
 for u,(i,j) in enumerate([(0,1),(1,1),(1,0),(0,1),(1,0),(0,0)]):
  m[old+u]=(*m[old+u][:10],(x+2+(w-4)*i)/2048,(y+2+(h-4)*j)/4096)
def woodbox(x,y,z,w,d,h,c='734128',a=0):box(x,y,z,w,d,h,c,a,28)
def metal(x,y,z,w,d,h):box(x,y,z,w,d,h,'303737')
def window(x,y,w,height,low):
 # Sill, jambs, louvres and thin brass grille in the west wall
 for z in [low,low+height]:woodbox(x,y,z,.28,w+.33,.11)
 for t in [-1,0,1]:
  woodbox(x,y+t*w*.5,low+height*.5,.12,.088,height,'644832')
 for i in range(3):
  woodbox(x+.01,y,low+height*(i+1)/4,.066,w,.046,'74533d')
 for i in range(15):
  tube((x+.09,y-w*.48+w*.96*i/14,low),(x+.09,y-w*.48+w*.96*i/14,low+height),.009,'50463a',6)
 for z in [low+.23,low+height-.23]:metal(x+.09,y,z,.03,w,.026)
def residence(w,d,h,flat):
 box(0,0,-.07,w*2,d*2,.14,'bca48a' if flat else 'a39886',f=29)
 box(0,0,h+.09,w*2,d*2,.18,'e3d7bd')
 for side in [-1,1]:
  box(0,side*d,h/2,w*2,.16,h,'dab78a' if flat else 'dccfae')
  box(0,side*(d-.086),.645,w*2,.02,1.29,'537b72' if flat else '6f8877')
  woodbox(0,side*(d-.111),1.286,w*2,.062,.059)
  woodbox(0,side*(d-.112),.072,w*2,.074,.144,'513422')
  box(0,side*(d-.15),h-.108,2*w,.16,.119,'d3c6a6')
 box(w,0,h/2,.19,2*d,h,'caa979' if flat else 'dfd4b4')
 woodbox(w-.14,0,.072,.12,2*d,.144,'513422')
 def wallWest(y,z,l,H):box(-w,y,z,.17,l,H,'c9aa80' if flat else 'ded4c6')
 wallWest(0,.422,2*d,.844);wallWest(0,h-.373,2*d,.746)
 width=2.24 if flat else 3.68
 at=1.382 if flat else .63
 bot=at-width/2;top=at+width/2
 wallWest((bot-d)/2,h/2,d+bot,h);wallWest((top+d)/2,h/2,d-top,h)
 window(-w+.096,at,width,h-1.59,.845)
 if flat:
  tube((-w+.25,bot-.26,h-.472),(-w+.25,top+.26,h-.472),.021,'a68c57')
  for side in [-1,1]:
   for j in range(16):
    y=at+side*(width/2-j*.024)
    def edge(k,q):
     return (-w+.251+.052*sin(k*1.52)+.039*sin(q*2.71),y-side*((k-j)*.024+.07*q*q),h-.5-q*2.484-.022*sin(k))
    for q in range(6):face([edge(j,q/6),edge(j+1,q/6),edge(j+1,(q+1)/6),edge(j,(q+1)/6)],'9e5734' if j%5 else 'c39865',14)
 for i in range(8):
  a=-w-6.1-rand(0,8);b=-14+i*4.3
  h0=rand(2.37,7.4)
  box(a,b,h0/2-1.5,5,4,h0,pick(['a6805f','8c8374','a7996a','a59882']))
  for z in (0,2.48):
   for j in (-1,1):box(a+2.52,b+j,z,.12,.86,1.27,'354245')
  cyl(a,b,h0-1.5,1.13,.64,iron,14)
def chair(x,y,ang):
 origin(x,y,0,ang)
 for side in [-1,1]:
  for t in [-1,1]:
   woodbox(.204*side,t*.18,.23,.041,.049,.46,'553723')
  woodbox(side*.199,-.202,.677,.043,.043,.51)
 woodbox(0,0,.449,.472,.462,.052)
 for k in range(3):woodbox(0,-.209,.72+k*.091,.451,.045,.078)
 origin()
def cup(x,y,z):
 cyl(x,y,z,.014,.079,'c9b899',20)
 cyl(x,y,z+.012,.09,.033,'ded3b7',20,.044)
 cyl(x,y,z+.103,.006,.037,'5f341e',20)
 for j in range(9):
  def p(i):return (x+.033+.027*sin(i*pi/9),y,z+.061+.024*cos(i*pi/9))
  tube(p(j),p(j+1),.005,'ddd2b5',6)
def stack(x,y,z,n):
 for j in range(n):
  a=rand(-.21,.21)
  box(x,y,z+.014,.254,.17,.028,pick(['374f5d','963b2d','e09c32','315b47']),a)
  box(x,y,z+.014,.249,.173,.019,'d4c9ad',a);z+=.029
def clockFace(y):
 tube((0,y,2.56),(0,y-.05,2.56),.214,'36332f',32)
 tube((0,y-.05,2.56),(0,y-.065,2.56),.188,'f8e9c8',32)
 for i in range(12):
  a=tau*i/12
  tube((.142*cos(a),y-.069,2.56+.142*sin(a)),(.174*cos(a),y-.069,2.56+.174*sin(a)),.005,'272e32')
 for i,r in ([(pi/2+pi/72,.092),(pi*2/3,.149)] if y>4 else [(pi*1.29,.091),(pi,.143)]):
  tube((0,y-.075,2.56),(r*cos(i),y-.075,2.56+r*sin(i)),.007,'1b2124')
origin();group('FLAT')
residence(2.97,3.24,3.19,True)
# Glazed book cabinet and framed prints.
for side in (-1,1):
 x=side*1.88
 woodbox(x,2.927,1.018,1.04,.363,2.036,'573521')
 for r in range(4):
  z=.353+r*.411
  woodbox(x,2.699,z,1.04,.128,.048)
  for b in range(15):
   hh=rand(.198,.341);dx=x+(b-7)*.059
   co=pick(['304045','883927','5e6b4a','ae6832','b29c72','426170','564643'])
   box(dx,2.697,z+.029+hh/2,.053,.111,hh,co)
   box(dx,2.64,z+.054,.046,.008,.008,'ba9b60')
 for b in [-1,1]:woodbox(x+b*.488,2.671,1.021,.052,.206,2.042)
 cyl(x,2.88,2.04,.18,.107,'8d522f',12,.155)
 for i in range(39):
  a=i*2.399;L=rand(.126,.45);H=rand(.25,.56)
  def v(q,t):return (x+L*q*cos(a)-.047*sin(a)*t,2.88+L*q*sin(a)+.047*cos(a)*t,2.208+H*q*(2.4-1.88*q))
  face([v(0,0),v(.5,1),v(1,0),v(.5,-1)],pick(['324a27','566533','536a24']),15)
clockFace(3.104)
for i in [-1,0,1]:
 x=i*.63
 woodbox(x,3.103,1.875,.551,.073,.761,'362e24')
 box(x,3.062,1.875,.51,.017,.72,'e8d5ad')
 box(x,3.049,1.875,.438,.014,.617,['af643c','3b6563','9b4131'][i+1])
 for j in range(9):
  a=tau*j/9;tube((x,3.026,1.872),(x+.148*sin(a),3.026,1.872+.148*cos(a)),.005,'dcc395',6)
# Sofa, console television, controller, wires, cartridge drawer and books.
woodbox(2.358,-1.35,.236,.87,2.42,.272)
for j in range(3):
 y=-1.35+(j-1)*.736
 box(2.38,y,.421,.793,.704,.191,'396260',f=14)
 box(2.715,y,.728,.187,.71,.727,'416b67',f=14)
 oval(2.432,y+.035,.697,.142,.285,.249,'b56438' if j!=1 else 'cbad6f',15,14)
for a in [-1,1]:woodbox(2.394,-1.35+1.156*a,.497,.91,.131,.476)
woodbox(-2.518,-1.32,.33,.613,2.428,.66)
for s in [-1,0,1]:
 woodbox(-2.205,-1.32+s*.764,.34,.033,.733,.483,'91643c')
 box(-2.17,-1.32+s*.764,.37,.044,.193,.026,'ba9a57')
box(-2.579,-1.32,1.307,.084,1.79,1.04,'14191d')
box(-2.534,-1.32,1.307,.011,1.718,.969,'17292e')
for s in [-1,1]:
 metal(-2.564,-1.32+s*.599,.734,.116,.053,.187)
 metal(-2.56,-1.32+s*.599,.675,.345,.156,.03)
box(-2.374,-.408,.728,.258,.351,.121,'202526');box(-2.238,-.414,.747,.018,.217,.011,'252728')
stack(-2.39,-2.311,.661,4)
for x in [-1.082,1.07]:
 box(x,-1.522,.011, .05,1.817,.015,'ba9049')
box(0,-1.522,.009,2.13,1.817,.017,'863d2f',f=14)
for j in range(23):
 for s in (-1,1):box(j*.092-1.015,-1.522+s*.944,.011,.022,.101,.009,'c6b092')
for s in [-1,1]:
 for v in [-1,1]:woodbox(s*.71,1.72+v*.467,.36,.085,.085,.72)
 chair(s*1.239,1.72,s*pi/2)
woodbox(0,1.72,.721,1.761,1.161,.088)
woodbox(0,1.72,.772,.991,.991,.015,'2d352d')
paper([(-.486,1.234,.781),(.486,1.234,.781),(.486,2.206,.781),(-.486,2.206,.781)],(0,2816,1024,1024))
cup(.687,2.114,.765);cup(-.722,1.354,.765);stack(-.679,2.141,.765,2)
for j in range(4):
 box(.654,1.379+j*.039,.779+j*.004,.173,.088,.005,['bd805e','97a787','d89d48','83647e'][j],.107)
# Separate powered screen, handheld controller and three enamel pawns.
group('SPORTTV')
paper([(-2.522,-2.163,1.159),(-2.522,-.477,1.159),(-2.522,-.477,1.435),(-2.522,-2.163,1.435)],(0,3872,1024,160),31)
group('PAD')
oval(0,0,0,.102,.047,.021,'1b2028',18)
for a in [-1,1]:
 oval(.071*a,-.032,0,.031,.067,.024,'242b31',16)
 cyl(a*.033,-.019,.013,.019,.012,'121317',14)
 cyl(a*.033,-.019,.032,.006,.015,'363336',14)
for i0 in range(4):cyl(.068+.014*cos(i0*pi/2),.009+.014*sin(i0*pi/2),.018,.009,.005,['b9433a','dda341','3a8fa4','548844'][i0],10)
for a in [0,pi/2]:box(-.065,.011,.022,.031,.009,.008,'767679',a)
for i,clr in enumerate(['146c68','b13b24','ed9226']):
 group('PAWN'+str(i))
 cyl(0,0,0,.009,.014,clr,16);cyl(0,0,.009,.026,.012,clr,16,.005)
 oval(0,0,.039,.0085,.0085,.009,clr,16)
group('DICE')
def rounded(i,j,k):
 v=[i,j,k];inner=[max(-.78,min(.78,x)) for x in v]
 u=norm(sub(v,inner))
 return tuple(.021*(a+.22*b) for a,b in zip(inner,u))
for side in (-1,1):
 for axis in range(3):
  pips=([3,2,1] if side==1 else [4,5,6])[axis]
  def vertex(i,j,t=1):
   v=[i,j];v.insert(axis,side*t);return rounded(*v)
  knots=[-1,-.964,-.867,-.78,.78,.867,.964,1]
  for l,r0 in zip(knots,knots[1:]):
   for b,t in zip(knots,knots[1:]):
    corners=[vertex(l,b),vertex(r0,b),vertex(r0,t),vertex(l,t)]
    face(corners if side==(-1)**axis else corners[::-1],'913519')
  dots=([(0,0)] if pips%2 else [])+([(-1,-1),(1,1)] if pips>1 else [])+([(1,-1),(-1,1)] if pips>=4 else [])+([(-1,0),(1,0)] if pips==6 else [])
  for i,j in dots:
   def pip(d):
    v=[.0106*i,.0106*j];v.insert(axis,side*d);return tuple(v)
   tube(pip(.0208),pip(.02123),.00286,'ffedbd' if pips!=1 else 'ffeec5',9)
group('FAN')
cyl(0,0,.04,.36,.019,'463937',9)
oval(0,0,0,.115,.115,.082,'846344',20)
for j in range(3):
 a=tau*j/3
 woodbox(.355*cos(a),.355*sin(a),0,.58,.117,.017,'5e4831',a)
 tube((.138*cos(a),.138*sin(a),.01),(.375*cos(a),.375*sin(a),.01),.011,'b38855',6)
group('HALL08')
origin();residence(4.83,5.42,3.62,False);clockFace(5.27)
woodbox(0,5.255,1.527,4.51,.104,1.741)
paper([(-2.164,5.199,.72),(2.164,5.199,.72),(2.164,5.199,2.341),(-2.164,5.199,2.341)],(1024,3520,1024,384))
woodbox(0,5.114,.69,4.57,.298,.065)
for t in [-3.5,3.5]:
 woodbox(t,5.276,1.548,1.716,.181,1.791)
 box(t,5.169,1.548,1.642,.07,1.717,'625244')
 for q in range(6):
  X=t+(q%3-1)*.48;H=1.212+q//3*.69
  box(X,5.121,H,.426,.012,.608,pick(['e5d3bb','d1cdb8','dabe83']))
  for i0 in range(7):box(X,5.112,H+.209-i0*.061,.28,.005,.012,'73685b')
  cyl(X,5.104,H+.27,.009,.015,'b24e28',8)
for side in (-1,1):
 for y in [-3,-.18,2.94]:
  metal(side*2.278,y,3.473,1.317,.159,.081)
  box(side*2.278,y,3.421,1.278,.101,.025,'ffedd4',f=5)
for j in range(4):
 for k in range(5):
  x=(k-2)*1.716;y=2.58-1.724*j
  chair(x,y-.46,0)
  woodbox(x,y,.74,.94,.588,.051,'a7764f')
  woodbox(x,y+.22,.579,.842,.037,.231)
  for a in (-1,1):
   for b in (-1,1):metal(x+.397*a,y+b*.221,.369,.033,.033,.719)
   metal(x+a*.397,y,.115,.032,.469,.035)
  if j!=2 or k!=2:
   box(x,y,.773,.211,.294,.009,'f3ebd4',rand(-.11,.11))
   tube((x+.095,y-.063,.78),(x+.145,y+.082,.78),.005,'1d353e')
  if (j+k)%3==1:
   cyl(x-.33,y+.16,.768,.194,.038,'297882',12)
   cyl(x-.33,y+.16,.962,.025,.027,'256472',12)
  for h in range(8):
   sx=rand(-.422,.413);sy=rand(-.245,.248)
   tube((x+sx,y+sy,.766),(x+sx+.032,y+sy+.014,.766),.0008,'5d4027',4)
group('EXAMFORM')
box(0,0,-.004,.25,.346,.009,'f4eddb')
paper([(-.124,-.17,.002),(.124,-.17,.002),(.124,.17,.002),(-.124,.17,.002)],(1024,2816,512,704))
tube((.14,-.121,.009),(.169,.067,.009),.006,'294991',12)
tube((.14,-.121,.009),(.139,-.133,.009),.006,'bdad7f',10,.0008)
group('WRITTEN')
for i,lines in enumerate([[(0,0),(.5,.35),(.5,-1)],[(1,.38),(0,.38),(0,-.19),(.94,-.19),(.99,-.92),(0,-1)] ]+ [[(0,0),(.13,.28),(.75,.37),(.99,-.14),(.88,-.88),(.27,-1),(0,0)]]*2):
 row=[(-.014+i*.009+u*.006,.003+v*.007,.0024) for u,v in lines]
 for a,b in zip(row,row[1:]):tube(a,b,.00065,'244182',5)
group('PASSLIST')
paper([(-.339,0,-.474),(.339,0,-.474),(.339,0,.474),(-.339,0,.474)],(1536,2816,512,704))
for x in [-.3,.3]:tube((x,-.01,.43),(x,-.021,.43),.014,'c6472b',12)
origin();R.setstate(openingSeed)
