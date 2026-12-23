origin()
# Traffic assets face negative Y, with rotating wheel groups added in engine.

def hull(rows,co,n=14,flag=0):
 # x/y cross sections with soft edge approximation
 vs=[]
 for z,w,d,x,y in rows:
  vs.append([(x+w*cos(tau*i/n),y+d*sin(tau*i/n),z) for i in range(n)])
 for A,B in zip(vs,vs[1:]):
  for j in range(n):face([A[j-1],A[j],B[j],B[j-1]],co,flag)
def oval(x,y,z,w,d,h,co,n=10,flag=0):
 hull([(z+h*sin(t),w*cos(t),d*cos(t),x,y) for t in [-1.56,-.91,-.33,.33,.91,1.56]],co,n,flag)
skin='b16b47';hair='231d20';shirt='397379';pants='283345'
def plate(y,z,width,height,side):
 x=side*width*.5;h=height*.5
 face([(x,y,z-h),(-x,y,z-h),(-x,y,z+h),(x,y,z+h)],white,27,0)
exec(Path('auto_body.py').read_text())
exec(Path('motors.py').read_text())
exec(Path('cast.py').read_text())
group('TOP')
# Profiled neck and shaped trapezius. The lower collar follows the chest.
hull([(1.383,.114,.082,0,.005),(1.423,.088,.078,0,.005),(1.46,.068,.064,0,.002),(1.498,.057,.055,0,.003),(1.527,.057,.058,0,.007),(1.563,.064,.063,0,.012),(1.593,.068,.061,0,.01)],skin,24,6)
def garment(rows,c,n,flag):
 prior=[]
 for z,w,d,x,y in rows:
  ring=[]
  for k in range(n):
   phi=k*tau/n
   r=.0033*sin(11*phi+z*6)+.0027*sin(19*phi-z*4)+.0023*cos(5*phi+z*34)
   dr=r+.0041*sin(z*97+4*cos(phi*3+z*8))*max(0,1-abs(z-.99)*6)
   ring.append((x+(w+dr)*cos(phi),y+(d+dr)*sin(phi),z+.0023*sin(phi*4+z*17)))
  if prior:
   for j in range(n):face([prior[j-1],prior[j],ring[j],ring[j-1]],c,flag)
  prior=ring
garment([(z,x,y,0,cy) for z,x,y,cy in [(.842,.184,.126,-.012),(.865,.184,.13,-.01),(.91,.184,.134,-.006),(.951,.181,.128,-.01),(.968,.172,.12,-.008),(.982,.178,.123,-.006),(1,.168,.119,.002),(1.033,.161,.118,.004),(1.049,.166,.119,.005),(1.12,.168,.122,.004),(1.22,.178,.133,.005),(1.295,.194,.135,.006),(1.354,.199,.12,.002),(1.395,.216,.103,.002),(1.414,.192,.092,.002),(1.428,.162,.086,.003),(1.442,.124,.079,.003),(1.467,.078,.073,.004)]],shirt,40,7)
hull([(1.458,.081,.078,0,.004),(1.467,.076,.074,0,.004),(1.472,.069,.068,0,.004)],shirt,28,7)
# Backpack with sculpted gussets, adjusters, rolled webbing, pull tabs and a drinks flask
group('PACK')
hull([(z,x,y,0,-.157) for z,x,y in [(.918,.063,.043),(.934,.139,.082),(.957,.16,.102),(1.058,.172,.102),(1.224,.168,.098),(1.31,.152,.083),(1.372,.113,.068),(1.388,.039,.019)]],'50473b',30,22)
for a in (-1,1):
 pts=[(a*.121,.098,1.105),(a*.15,.112,1.263),(a*.146,.093,1.395),(a*.122,.019,1.451),(a*.126,-.073,1.43),(a*.133,-.124,1.359),(a*.156,-.167,1.285)]
 for aa,bb in zip(pts,pts[1:]):
  tube(aa,bb,.024,'372e26',12,f=22)
  tube((aa[0]+a*.019,aa[1],aa[2]),(bb[0]+a*.019,bb[1],bb[2]),.006,'968572',7)
 for l in [1.003,1.218]:
  box(.139*a,-.222,l,.027,.025,.118,'473527')
  box(.139*a,-.24,l,.039,.011,.022,'ad9569')
  box(.139*a,-.246,l,.024,.005,.011,'27201a')
 tube((a*.15,-.205,.99),(a*.151,-.191,1.29),.005,'94725a',5)
for kz,z in enumerate([1.035,1.195]):
 hull([(z+u,v,k,0,-.249) for u,v,k in [(-.074,.091,.014),(-.065,.127,.035),(-.039,.13,.046),(.053,.126,.043),(.067,.103,.02)]],'776145' if not kz else '615440',28,22)
 tube((-.103,-.29,z+.024),(.103,-.29,z+.024),.005,'30291f',7)
 for t in range(21):box(-.098+t*.0098,-.294,z+.023,.004,.003,.003,'c1aa83')
 tube((.086,-.296,z+.025),(.067,-.306,z-.009),.004,'b19c75',5)
 box(.067,-.306,z-.022,.013,.006,.032,'825032')
box(0,-.247,1.303,.092,.016,.041,'c39560')
box(0,-.257,1.303,.07,.005,.021,'715032')
for a in [-1,1]:tube((.044*a,-.15,1.354),(.032*a,-.159,1.407),.009,'463724')
tube((-.032,-.159,1.407),(.032,-.159,1.407),.009,'443526')
cyl(.161,-.157,.975,.209,.034,'55636b',15)
cyl(.161,-.157,1.184,.025,.034,'acbbc3',15,.024)
cyl(.161,-.157,1.209,.022,.026,'31373d',14)
cyl(.161,-.157,.956,.135,.039,'463d30',16,f=22)
group('COAT')
hull([(.748,.215,.164,0,0),(1.32,.237,.171,0,0),(1.46,.11,.092,0,0)],gold)
oval(0,-.086,1.412,.161,.123,.104,gold)
for a,suffix in [(1,'R'),(-1,'L')]:
 def limb(name,x,rows,co,fl=0):
  group(name+suffix)
  hull([(z,r,t,x*a,b) for z,r,t,b in rows],co,21,fl)
 limb('BICEP',.218,[(1.019,.011,.014,0),(1.028,.031,.033,0),(1.05,.045,.046,0),(1.079,.05,.049,0),(1.129,.056,.055,.002),(1.158,.056,.057,.002),(1.187,.052,.051,.001),(1.207,.04,.04,0)],skin,6)
 limb('BICEP',.218,[(1.158,.069,.064,0),(1.184,.07,.069,0),(1.205,.063,.068,0),(1.251,.072,.074,0),(1.286,.074,.081,0),(1.337,.073,.081,0),(1.367,.066,.079,0),(1.396,.055,.065,0),(1.413,.042,.046,0),(1.423,.018,.019,0)],shirt,7)
 for j in range(8):
  a0=j*.77
  def stitch(t):return (.218*a+.073*cos(a0+t*.079),.075*sin(a0+t*.079),1.194+.017*t+.045*(j%2))
  tube(stitch(0),stitch(1),.0012,'756953',6)
 limb('BICEP',.218,[(1.149,.068,.07,0),(1.155,.073,.074,0),(1.168,.074,.074,0),(1.183,.074,.073,0),(1.191,.071,.071,0)],shirt,7)
 for st in range(68):
  aa=tau*st/68
  def welt(d):return (a*.218+.07345*cos(d),.074*sin(d),1.161+.00046*sin(3*d))
  tube(welt(aa),welt(aa+.041),.00049,'a9ab97',4)
 limb('ARM',.218,[(.794,.026,.028,0),(.827,.028,.032,0),(.88,.033,.037,.001),(.934,.043,.046,.002),(.979,.051,.048,.002),(1.022,.049,.049,0),(1.07,.045,.044,0),(1.092,.021,.024,0),(1.096,.008,.009,0)],skin,6)
 group('HAND'+suffix)
 hull([(.757,.016,.031,.217*a,0),(.769,.021,.040,.218*a,0),(.796,.023,.038,.218*a,.002),(.815,.024,.031,.218*a,0),(.83,.019,.024,.218*a,0)],skin,16,6)
 for j,length in enumerate([.054,.069,.075,.068]):
  Y=(j-1.5)*.0184
  P0=(a*.218,Y,.771); P1=(a*.212,Y*1.04,.771-.42*length)
  P2=(a*.203,Y*1.09,.771-.78*length); P3=(a*.19,Y*1.08,.771-length)
  for u,v,rad in [(P0,P1,.0099),(P1,P2,.0088),(P2,P3,.0079)]:
   tube(u,v,rad,skin,9,rad*.88,6)
   oval(*v,rad*.9,rad*.9,rad*.94,skin,9,6)
 oval(.205*a,.022,.792,.017,.018,.028,skin,12,6)
 tube((a*.204,.025,.803),(a*.184,.043,.778),.014,skin,9,.011,6)
 tube((a*.184,.043,.778),(a*.18,.041,.753),.011,skin,9,.009,6)
 oval(.18*a,.041,.753,.009,.009,.009,skin,9,6)
 group('ARM'+suffix)
 if a==-1:
  cyl(a*.218,0,.85,.029,.038,ink,14)
  tube((a*.249,0,.865),(a*.262,0,.865),.022,'b4a17e',16)
  tube((a*.262,0,.865),(a*.263,0,.865),.017,'162037',16)
  tube((a*.264,0,.865),(a*.264,.009,.873),.0015,'fdedcc',4)
 limb('THIGH',.09,[(.462,.056,.062,0),(.513,.062,.061,0),(.56,.063,.069,0),(.61,.07,.077,0),(.795,.092,.105,-.01),(.911,.087,.112,-.014),(.948,.07,.09,0)],pants,20)
 limb('SHIN',.09,[(.088,.055,.057,0),(.116,.055,.063,0),(.134,.06,.058,0),(.157,.053,.06,0),(.182,.056,.061,-.006),(.235,.05,.059,-.007),(.354,.061,.071,-.015),(.409,.057,.062,-.009),(.453,.058,.059,.006),(.479,.057,.061,0),(.531,.045,.045,0)],pants,20)
 tube((a*.143,0,.114),(a*.151,-.004,.358),.0028,'63594b',6)
 limb('SHOE',.09,[(.012,.053,.137,.065),(.048,.06,.148,.066),(.082,.057,.134,.049),(.108,.051,.076,.007),(.142,.05,.061,0)] ,'776458',21)
 limb('SHOE',.09,[(.005,.054,.142,.061),(.018,.062,.149,.066),(.034,.061,.149,.066)],'ccc2ae')
 for j in range(4):
  tube((a*.09-.036,.082+.018*j,.103-.005*j),(a*.09+.036,.085+.018*j,.103-.005*j),.003,'ddceb9')
 cyl(a*.09,0,.112,.039,.055,'677684')
 box(.09*a,-.076,.078,.063,.013,.032,'4b3229')
# A simplified copy of each face for distant characters and shadow passes.
# Decimate the original matching rings, keeping the same layout and pigmentation.
for idx in range(16):
 group('LOFACE%d'%idx)
 dense=groups['FACE%d'%idx]
 cols=72
 prev=None
 for row in list(range(0,len(levels),4))+[len(levels)-1]:
  if row>=len(levels):continue
  curr=[dense[6*(cols*max(0,row-1)+j)+(2 if row else 1)][:3] for j in range(0,cols,3)]
  if prev is not None:
   for j in range(len(curr)):
    face([prev[j-1],prev[j],curr[j],curr[j-1]],skin,18)
  prev=curr
 # Curved occiput and crown
 color='251e1b' if idx not in (4,10,15) else '53493f'
 oval(0,-.037,1.703,.096,.101,.113,color,11)
 oval(0,.009,1.759,.089,.105,.064,color,11)
exec(Path('places.py').read_text())
exec(Path("opening_set.py").read_text())
exec(Path("harbour.py").read_text())
exec(Path("wardrobe.py").read_text())
exec(Path("grandtour.py").read_text())
# smooth normals, split by mesh and colour
from collections import defaultdict
# Collect transparent and reflective shop fronts for a separate glass pass.
glazing=[]
for key,groupdata in list(groups.items()):
 if key.startswith('Block'):
  glazing.extend([v for v in groupdata if v[9]==10])
  groups[key]=[v for v in groupdata if v[9]!=10]
groups['PANES']=glazing
group('SPRAY')
for i in range(840):
 x=rand(.13,1.);y=rand(-.75,.75);z=rand(.16,1.)*(1.05-x*.64)
 dx=rand(.00061,.0031);dy=rand(.0017,.006);dz=rand(.003,.017)
 co=pick(['626f77','a2bac7','c1c3bd','808993','477187','c9dbee'])
 face([(x-dx,y-dy,z),(x+dx,y+dy,z),(x+.005,y+.001,z+dz)],co,12)
 face([(x+dx,y-dy,z),(x-dx,y+dy,z),(x+.005,y+.001,z+dz)],co,12)
exec(Path("umbrella.py").read_text())
exec(Path("driving_detail.py").read_text())
exec(Path("ledger.py").read_text())
blob=bytearray();ids=[]
for key,mesh in groups.items():
 
 human=key.startswith(('FACE','LOFACE')) or key in ['STEER','EYEWEAR','COLLAR','GREETING','TUNIC','KURTAHEM','TOP','PACK','COAT','HANDL','HANDR','GRIPL','GRIPR','BARL','BARR'] or key.startswith(('BICEP','ARM','SHIN','SHOE','THIGH'))
 smooth=defaultdict(lambda:[0,0,0])
 if human or key=='Sealine':
  for v in mesh:
   if not human and v[9]!=32:continue
   n=smooth[(*v[:3],*v[6:9])]
   for j in range(3):n[j]+=v[3+j]
 ids.append((key,len(blob)//24,len(mesh)))
 for v in mesh:
  n=norm(smooth[(*v[:3],*v[6:9])]) if human or v[9]==32 else v[3:6]
  if not any(n):n=v[3:6]
  if v[9]==18:
   v=(*v[:10],*faceUV(int(key.split('FACE')[-1]),v[0],v[2]))
  elif human:
   v=(*v[:10],.5+v[0]*1.25+v[1]*.38,v[2]*.5)
  blob+=struct.pack('<3f3bx4B2H',*v[:3],*(round(x*127) for x in n),*v[6:10],*(round(max(0,min(1,x))*65535) for x in v[10:]))
# atlas with high-contrast signage and type
firstRegistration=len(labels)
for i in range(14):
 code='TN %02d  %s%s %04d'%([7,10,11,22,5,14,9,12,7,10,23,5,9,1][i],chr(65+i),chr(65+(7*i+3)%25),[1627,9151,2183,2657,1031,5420,8463,3914,1500,7051,6274,4506,7089,1198][i])
 labels.append((code,'edb62b' if i in (2,7,8) else 'ecebe8','11141c'))
image=Image.new('RGB',(2048,4096));draw=ImageDraw.Draw(image)
for i,(txt,bg,fg) in enumerate(labels):
 x=i%4*512;y=i//4*128;draw.rectangle((x,y,x+511,y+127),fill='#'+bg)
 draw.rectangle((x+8,y+7,x+503,y+120),outline='#'+fg,width=3)
 font=ImageFont.truetype('/usr/share/fonts/truetype/noto/NotoSansTamil-Bold.ttf' if any(ord(letter)>128 and letter!='•' for letter in txt) else '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',69)
 bb=draw.textbbox((0,0),txt,font=font)
 mask=Image.new('L',(bb[2]-bb[0]+6,bb[3]-bb[1]+6))
 ImageDraw.Draw(mask).text((3-bb[0],3-bb[1]),txt,font=font,fill=255)
 w=min(458,int(mask.width*85/mask.height));image.paste('#'+fg,(x+256-w//2,y+22,x+256-w//2+w,y+107),mask.resize((w,85)))
assert len(labels)<=84
exec(Path("printworks.py").read_text())
printworks(image)
atlas=Image.new('L',(1024,512));dd=ImageDraw.Draw(atlas);widths=[]
for k in range(2):
 ft=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans'+('-Bold' if k else '')+'.ttf',28)
 for i in range(96):
  dd.text((i%24*42+2,(i//24+k*4)*56+4),chr(32+i),font=ft,fill=255)
  widths.append(round(dd.textlength(chr(i+32),font=ft)))
dd.rectangle((0,478,12,490),fill=255)
data=blob+image.tobytes()+atlas.tobytes()
portraits=Image.open('people.png').convert('RGBA')
assert portraits.size==(1254,1254)
from skydome import diffuse
diffuse(blob,next(i for key,i,n in ids if key=='RICK'))
layers=[Path('detail.bin').read_bytes(),Path('sunlight.bin').read_bytes(),portraits.tobytes()]
assert list(map(len,layers))==[2048*2048*4,4096*1152*4,1254*1254*4]
data+=b''.join(layers)
Path('../Beach.dat').write_bytes(data)
with open('assets.h','w') as f:
 f.write('#define FIRST_REGISTRATION %d\n'%firstRegistration)
 crowns=[max(v[2] for v in groups['FACE%d'%i]) for i in range(16)]
 f.write('static const float crowns[]={'+','.join('%.8ff'%x for x in crowns)+'};\n')
 f.write('#define VERTS %d\n#define FILESIZE %d\n'%(len(blob)//24,len(data)))
 f.write('enum {'+','.join(k for k,_,_ in ids)+'};\nstatic const int meshes[][2]={'+','.join('{%d,%d}'%(b,n) for k,b,n in ids)+'};\n')
 f.write('static const float barriers[][5]={'+','.join('{'+','.join(map(str,b))+'}' for b in walls)+'};\n')
 f.write('static const int advance[]={'+','.join(map(str,widths))+'};\n')
print(len(labels),len(data),len(walls),len(blob)//72)
