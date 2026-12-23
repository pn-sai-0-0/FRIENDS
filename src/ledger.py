"""Mani's register. A bound double-page prop with typeset vector ink.
All page details use triangles and cast no dependency on a platform font at runtime.
"""
from fontTools.ttLib import TTFont
from fontTools.pens.basePen import BasePen
from functools import lru_cache
class Pen(BasePen):
 def __init__(self,font):
  super().__init__(font)
  self.edges=[]
 def _moveTo(self,p):self.p=self.first=p
 def _closePath(self):self._lineTo(self.first)
 def _lineTo(self,p):
  if self.p[1]!=p[1]:self.edges.append((self.p,p))
  self.p=p
 def _qCurveToOne(self,q,p):
  a=self.p
  for i in range(1,5):
   t=i/4
   self._lineTo(tuple((1-t)**2*x+2*t*(1-t)*y+t**2*z for x,y,z in zip(a,q,p)))
ledgerFonts=[TTFont('/usr/share/fonts/truetype/dejavu/'+t+'.ttf') for t in ('DejaVuSans-Bold','DejaVuSerifCondensed-Italic')]
@lru_cache(None)
def typeset(ch,it):
 font=ledgerFonts[it];glyphs=font.getGlyphSet();g1=glyphs[font.getBestCmap()[ord(ch)]]
 p=Pen(glyphs);g1.draw(p)
 ys=sorted(set(v[1] for e in p.edges for v in e))
 strips=[]
 for y0,y1 in zip(ys,ys[1:]):
  spans=[]
  for (x,y),(u,v) in p.edges:
   if min(y,v)<=y0 and max(y,v)>=y1:
    dx=(u-x)/(v-y)
    spans.append((x+dx*(y0-y),x+dx*(y1-y)))
  spans.sort(key=sum)
  for (a,c),(b,d) in zip(spans[::2],spans[1::2]):
   strips.append([(a,y0),(b,y0),(d,y1),(c,y1)])
 return g1.width,strips
def registerText(s,x,y,w,col,it=0,z=.02765):
 chars=[typeset(a,it) for a in s]
 f=w/sum(q[0] for q in chars)
 x-=w/2
 for width,strips in chars:
  for strip in strips:
   pts=[(x+u*f,y+v*f,z) for u,v in strip]
   if pts[0]==pts[1]:pts.pop(0)
   if pts[-1]==pts[-2]:pts.pop()
   if len(pts)>2:face(pts,col)
  x+=width*f
origin()
group('REGISTER')
for side in [-1,1]:
 x=side*.099
 box(x,0,.003,.198,.264,.006,'672a23')
 for j in range(7):
  box(x-.002*side,0,.0075+.003*j,.189,.249-j*.0004,.003,('b3925e','c6ae80','cdb98f','d8bb83','baa88b','d0b88a','f2e0b7')[j])
 for j in range(12):
  box(x,.091-.0164*j,.0271,.168,.00049,.00014,'809e9a')
 box(x-.056,0,.0271,.00064,.223,.00015,'c87961')
tube((0,-.126,.017),(0,.126,.017),.007,'773221',12)
for j in range(11):
 tube((-.006,-.118+.022*j,.027),(.006,-.117+.022*j,.027),.00085,'e3c79b',5)
registerText("MANI'S TEA STALL",-.099,.096,.143,'87312d')
registerText("SUNDAY   /   8 PM",.099,.096,.129,'87312d')
for j,name0 in enumerate(('Rohit','Amal','Gopal')):
 registerText('0'+str(j+1),-.169,.062-j*.0328,.013,'544635')
 registerText(name0,-.101,.061-j*.0328,.052,'2d445e',1)
 registerText('Tea',-.034,.061-j*.0328,.024,'2d445e',1)
registerText('Paid in advance',-.091,-.055,.115,'713324',1)
registerText('Mani',-.065,-.087,.056,'253d5a',1)
registerText('Keep this table',.101,.047,.112,'263954',1)
registerText('for my boys.',.098,.029,.098,'263954',1)
# Bookmark and fountain pen
box(-.141,-.109,.028,.009,.09,.0007,'af3e27',-.068)
tube((.198,-.074,.007),(.241,.067,.007),.006,'143144',12)
tube((.235,.046,.007),(.236,.049,.007),.0068,'c59349',12)
tube((.198,-.074,.007),(.195,-.084,.007),.004,'daab62',9,.0006)
for i,phrase in enumerate(('With thanks,','Four cups,')):
 group('INSCRIBE'+str(i))
 registerText(phrase,.101,-.04,.105,'613022',1)
 registerText('all three of us' if i==0 else 'next Sunday.',.103,-.063,.124,'613022',1)
