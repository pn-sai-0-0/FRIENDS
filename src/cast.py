# Character-specific face topology and grooming. Shared joints, independent sculpt profiles.
# width, chin, forward nose, style, brow, accessory
profiles=[
 (1.00,.84,1.04,'flow',.008,'trim'),(.918,.97,.83,'crop',.002,'none'),(1.10,1.12,1.13,'wave',.005,'moustache'),
 (.904,.80,.78,'bun',.013,'stud'),(1.03,.97,.93,'thin',.001,'spectacles'),
 (1.03,1.09,1.02,'curly',.006,'beard'),(.96,.88,1.14,'braid',.012,'stud'),
 (1.06,.89,.97,'bald',.004,'moustache'),(.91,1.01,1.11,'wave',.012,'spectacles'),
 (.954,.86,1.,'bob',.008,'stud'),(1.02,.84,1.26,'thin',.005,'beard'),
 (1.013,1.04,.96,'crop',.009,'spectacles'),(.94,.76,.89,'curly',.002,'none'),
 (1.08,1.06,1.02,'flow',.006,'trim'),(.936,.87,1.18,'bun',.012,'spectacles')]
exec(Path('portrait.py').read_text())
exec(Path('needlework.py').read_text())
group('COLLAR')
for a in [-1,1]:
 face([(a*.074,.029,1.486),(a*.018,.107,1.423),(a*.08,.129,1.382),(a*.115,.081,1.447)],shirt,7)
 tube((a*.075,.03,1.486),(a*.018,.107,1.423),.004,'243633',6)
 tube((a*.018,.107,1.423),(a*.081,.128,1.382),.0019,'233638',6)
 # Turn-down collar following the back and side of the neck
 for k in range(18):
  def lapel(t,u):
   ang=.61+2.532*t
   return (a*(.082+.022*u)*sin(ang),(.079+.02*u)*cos(ang),1.486-.041*u-.012*cos(ang))
  face([lapel(k/18,0),lapel((k+1)/18,0),lapel((k+1)/18,1),lapel(k/18,1)],shirt,7)
  tube(lapel(k/18,1),lapel((k+1)/18,1),.0013,'383832',5)
hull([(1.451,.087,.08,0,.003),(1.476,.083,.078,0,.003),(1.48,.071,.064,0,.003)],shirt,22,7)
# The centre placket tracks the chest. Its threads and buttons sit above it.
def stitching(x,z):
 baseY=.132+.023*gaus((z-1.295)/.108)-.029*gaus((z-1.436)/.055)
 return x,baseY-.128*(x/.189)**2*.54,z
for n in range(66):
 z=1.424-n*.0067
 for k in [-1,1]:
  face([stitching(0,z),stitching(k*.015,z),stitching(k*.015,z-.0067),stitching(0,z-.0067)][::k],shirt,7)
  tube(stitching(k*.014,z),stitching(k*.014,z-.0067),.00094,'23322d',5)
  tube(stitching(k*.011,z),stitching(k*.011,z-.0032),.00048,'9b9581',4)
for n in range(6):
 z=1.398-.074*n
 x,y,_=stitching(0,z)
 tube((x,y-.002,z),(x,y+.003,z),.0063,'aba68d',18,.0059)
 tube((x,y+.0031,z),(x,y+.0033,z),.004,'cdc4a9',16)
 for a0 in (-1,1):tube((x+.0014*a0,y+.0033,z),(x+.0014*a0,y+.0038,z),.00061,'554e44',6)
for n in range(16):
 def pocket(u,v):
  x=.033+.098*u
  z=1.323-.093*v-.018*v*(1-abs(2*u-1))
  return x,.011+stitching(x,z)[1],z
 for v in range(10):
  face([pocket(n/16,v/10),pocket((n+1)/16,v/10),pocket((n+1)/16,(v+1)/10),pocket(n/16,(v+1)/10)],shirt,7)
 tube(pocket(n/16,0),pocket((n+1)/16,0),.0014,'394a42',5)
 tube(pocket(n/16,.076),pocket((n+.65)/16,.076),.00061,'a5a692',4)
 tube(pocket(n/16,1),pocket((n+.61)/16,1),.00069,'aaa58e',4)
group('SCARF')
for a in [-1,1]:
 tube((a*.088,-.018,1.441),(a*.089,.142,1.347),.043,'95402e',10,.04)
 tube((a*.089,.142,1.347),(a*.052,.158,1.057),.04,'95402e',10,.036)
