# In-world print artwork. Board tile order comes directly from the simulation.
import re
def printworks(dst):
 bank=re.findall('"([^"]+)"',Path('business.h').read_text().split('static const char* square[]={')[1].split('};')[0])
 assert len(bank)==36
 cream='#faeac7';ink0='#223b40';sand='#ddad65';sea='#195b57';red0='#9f4132'
 def letters(x,y,s,n,fill=ink0,bold=False,anchor='mm',hand=False):
  name='/usr/share/fonts/truetype/dejavu/DejaVuSans'+('-Bold' if bold else '')+'.ttf'
  if hand and Path('/usr/share/fonts/truetype/artifacts/caveat/Caveat_700Bold.ttf').exists():name='/usr/share/fonts/truetype/artifacts/caveat/Caveat_700Bold.ttf'
  g.text((x,y),s,fill=fill,anchor=anchor,font=ImageFont.truetype(name,n))
 def line(a,b,c,d,col=ink0,width=2):g.line((a,b,c,d),col,width)
 board=Image.new('RGB',(1024,1024),cream);g=ImageDraw.Draw(board)
 for n,c,w0 in [(3,ink0,8),(11,red0,3),(112,ink0,4),(125,sand,3),(132,ink0,1)]:
  g.rectangle((n,n,1023-n,1023-n),outline=c,width=w0)
 for i,s in enumerate(bank):
  a=i%9;row=i//9
  x=62+100*[a,9,9-a,0][row];y=62+100*[9,9-a,0,a][row]
  c=[red0,'#257977','#335b93','#d88b29','#829442','#85456a','#944b2f','#5888a0'][i//5]
  g.rectangle((x-49,y-49,x+49,y+49),outline=ink0,width=2)
  g.rectangle((x-46,y-46,x+46,y-27),fill=c)
  letters(x,y-35,'START' if not i else str(i),13,cream,True)
  letters(x,y-6,s.upper(),11 if len(s)>9 else 13,ink0,True)
  line(x-23,y+12,x+23,y+12,c,2)
  for j in range(3):g.ellipse((x-13+j*10,y+21,x-6+j*10,y+28),fill=c)
 # Compass rose, a line drawing of the coast, ruled title and a handwritten pact.
 for i in range(48):
  a=i*pi/24;n=120 if i%6 else 154
  line(512+103*cos(a),364+103*sin(a),512+n*cos(a),364+n*sin(a),sand)
 for n in [62,94,101]:g.ellipse((512-n,364-n,512+n,364+n),outline=sea,width=3)
 for i in range(8):
  a=pi*i/4;u=cos(a);v=sin(a)
  for t in (-1,1):g.polygon([(512,364),(512+u*128,364+v*128),(512+t*v*31+u*38,364-t*u*31+v*38)],fill=red0 if t==1 else sea)
 letters(512,181,'T H E    S U N D A Y    C L U B',24,red0,True)
 for x in (168,708):
  for n in range(6):line(x,308+n*13,x+148,308+n*13,sand)
 g.rounded_rectangle((169,496,855,647),14,sea,outline=sand,width=5)
 letters(512,569,'BUSINESS',100,cream,True)
 letters(512,694,'36 STOPS     /     ENTRY   Rs 1,500',26,ink0,True)
 letters(512,805,'Same table. Sunday. Eight.',49,'#294965',True,hand=True)
 dst.paste(board,(0,2816))
 sheet=Image.new('RGB',(512,704),'#f7f2e7');g=ImageDraw.Draw(sheet)
 letters(256,48,'END SEMESTER EXAMINATION',25,ink0,True)
 letters(256,89,'QUANTITATIVE APTITUDE    /    PAPER  08',16,sea,True)
 line(36,122,476,122);letters(38,155,'Candidate    /    2041',18,ink0,False,'lm')
 letters(38,208,'Q. 24      Travel expenses',21,red0,True,'lm')
 for i,t in enumerate(['Three friends split Rs 4,500 equally.','What is each person’s share?']):
  letters(38,253+32*i,t,21,ink0,False,'lm')
 for i in range(7):line(43,380+i*42,469,380+i*42,'#a4bec3',1)
 line(59,335,59,650,'#d18e84',2)
 letters(74,362,'4500  /  3   =',34,'#204690',False,'lm',True)
 dst.paste(sheet,(1024,2816))
 page=Image.new('RGB',(512,704),'#f8ebca');g=ImageDraw.Draw(page)
 g.rectangle((12,12,499,691),outline=ink0,width=2)
 letters(256,63,'EXAMINATION CELL',32,ink0,True)
 letters(256,106,'FINAL SEMESTER    /    PASS LIST',17,sea,True)
 for i,t in enumerate(['ANJALI', 'GOPAL','SARAN','AMAL','MEERA','KIRAN','ROHIT','PRIYA']):
  y=185+i*53
  if i in [1,3,6]:g.rectangle((44,y-20,465,y+18),fill='#ecce78')
  letters(57,y,str(2035+i),18,ink0,False,'lm');letters(151,y,t,20,ink0,True,'lm');letters(396,y,'PASS',19,sea,True)
  line(42,y+24,469,y+24,'#a69478',1)
 letters(255,648,'OFFICE OF THE CONTROLLER',17,red0,True)
 dst.paste(page,(1536,2816))
 board=Image.new('RGB',(1024,384),'#183e37');g=ImageDraw.Draw(board)
 letters(512,84,'Final semester    /    Saturday',52,cream,True,hand=True)
 letters(512,195,'09:00   –   12:00',84,cream,True,hand=True)
 letters(512,303,'Check your roll number before handing in.',38,cream,True,hand=True)
 dst.paste(board,(1024,3520))
 # Late overs. The home television uses this scoreboard texture.
 panel=Image.new('RGB',(1024,160),'#122c42');g=ImageDraw.Draw(panel)
 g.rectangle((0,0,14,159),fill='#f7ab35')
 letters(62,50,'P A U S E D     /     FINAL OVER',28,'#f1b553',True,'lm')
 letters(62,108,'Chennai     143 / 6',49,cream,True,'lm')
 letters(928,89,'4 off 2',59,'#73d3cb',True,'rm')
 dst.paste(panel,(0,3872))
