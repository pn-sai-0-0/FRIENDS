from skydome import bake
bake()
from pathlib import Path
a=Path('base.py').read_text()
r=Path('rooms.py').read_text()
a=a[:a.index('for x,y in [(-5.25')]
a=a[:a.index(' wall(0,4.5')]+''' room(idx,col,accent,h,w)
'''+a[a.index(' box(0,-.28,3.21'):]
a=a[:a.index(' if idx in (3,12')]+a[a.index('def auto():'):]
a=a[:a.index('for j,(x,y,a) in enumerate')]+a[a.index('def palm'):]
a=a.replace('def shop(',r+'\ndef shop(').replace('wall(0,0,1.47,2.85,1.89)','pass').replace('origin(); group(\'Road\')','origin(); group(\'Road\')')
a=a.replace('for y in [-25,-13,-3.2,7,17,27,35]:','for y in [-23.7,-14,-4,5,14,23.7,35]:').replace('[-21,-9,3,15,27]','[-21,-9,3,15,27]')
a=a.replace('for side in [-1,1]:\n for y in [-23.7','for side in [-1,1]:\n for y in [-23.7')
a=a.replace("for j in range(-32,34,4):", "for side in [-1,1]:\n box(side*6.9,-18,.125,.4,2.8,.01,'654333',f=1)\n box(side*3.38,-14,.015,.87,2,.012,'735343',f=1)\nfor j in range(-32,34,4):")
a=a.replace('[-21,-9,3,15,27]','[-21,-9,3,15,25.5]')
a=a.replace('[-23.7,-14,-4,5,14,23.7,35]', '[-23.7,-14,-4,5,14,23.7,31.65]')
a=a[:a.index('def palm')]+Path('coconuts.py').read_text()+'\n'+a[a.index("group('Palms')"):]
exec(a)
origin()
# Landing on the raised seafront and three climbable steps
group('Promenade')
box(-4.25,35.42,.53,4.5,2.46,.88,'95704f')
for j in range(18):
 box(-6.375+j*.25,35.42,.989,.242,2.46,.04,pick(['a57753','986947','ab7a56']))
box(-4.25,34.2,.92,4.51,.11,.072,'f7b944')
for j in range(4):
 box(-1.825+j*.35,35.42,.205+(3-j)*.091,.35,2.46,.23+(3-j)*.182,'a89877')
for x in [-6.4,-2.1]:
 cyl(x,36.45,.97,.85,.055,iron,8)
tube((-6.4,36.45,1.78),(-2.1,36.45,1.78),.04,iron)

exec(Path('coast.py').read_text())
exec(Path("neighbourhood.py").read_text())
exec(Path('south.py').read_text())
exec(Path('figures.py').read_text())
