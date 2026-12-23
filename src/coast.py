# Keep these distant and facade details separate from the existing collision layout.
origin()
group('Promenade')
st=R.getstate()
R.seed(2167)
# Curving harbour and skyline further along the shore.
for side in [-1,1]:
 for row in range(3):
  for j in range(9):
   X=side*(25+j*8.9+row*9+rand(-2.,2.));Y=40+j*4.3+row*12
   w=rand(6,9);d=rand(5,10);floors=R.randint(2,6)+row*2
   if j in (3,7):floors+=4
   h=floors*2.94
   box(X,Y,h/2-.55,w,d,h,pick(['acaa9f','c1b8a2','caa17d','95999b','a7a391','9c9694']))
   box(X,Y,h-.45,w+.172,d+.172,.29,'dad2bb')
   box(X+.55,Y-.43,h+.39,2.4,3.1,1.68,'929293')
   if j%2:cyl(X,Y,h+.9,2,.48,'474650',9)
   for k in range(floors):
    z=1.08+k*2.94
    box(X,Y-d*.5-.057,z,w*.88,.14,1.27,'454958')
    box(X-side*(w/2+.05),Y,z,.126,d*.83,1.27,'525465')
    if k%3==1:box(X,Y,z-.944,w+.35,d+.33,.19,'e4d3ba')
   for n in (-1,0,1):
    box(X+w*.251*n,Y-d/2-.123,h/2-.61,.24,.176,h,'bfb6a3')
    box(X-side*(w/2+.14),Y+d*.247*n,h/2-.61,.15,.26,h,'b1a495')
 box(53*side,53,-.65,66,43,1.76,'776e59')
 # Maritime lights on a stone breakwater.
 box(side*21,55,.18,19,3,1.05,'656869')
 for j in range(45):
  x=(11.66+j*.41)*side
  cyl(x,53+rand(-.4,.4),-.5,rand(.51,1.41),rand(.29,.61),pick(['474850','605d5b','625955']),6,.24)
 for n in range(7):cyl(12*side,55,.68+.68*n,.68,.79-.045*n,'e8dcca' if n%2 else 'aa4230',14,.79-.045*(n+1))
 cyl(12*side,55,5.43,.19,.78,'333235',13)
 cyl(12*side,55,5.62,.87,.37,'ffcb74',12,f=5)
 cyl(12*side,55,6.49,.49,.52,'413638',12,.09)
 for k in range(7):
  x=12*side+.624*cos(tau*k/7);y=55+.624*sin(tau*k/7)
  cyl(x,y,5.56,.59,.026,'252328',5)
# Fishing boats on the horizon.
for x,y,sc in [(-7,83,.77),(9,110,.89),(24,95,1.32),(-19,101,1.16)]:
 origin(x,y,-.39,rand(-.24,.24))
 box(0,0,.2,6*sc,1.36*sc,.66*sc,'9c442d')
 box(0,0,.53,6.34*sc,1.45*sc,.074*sc,'f3d19e')
 box(.24,0,.92,1.71*sc,1.23*sc,.921*sc,'d0a36e')
 box(.24,-.635*sc,1.05,1.412*sc,.07,.36,'235275')
 cyl(-.32,0,.55,2.81*sc,.045,'58352c',6)
 face([(-.32,0,2.8*sc),(-.32,0,3.35*sc),(.46,0,3.24*sc)],'d67224')
# Small-scale street materials, drains, window frames, planters and utilities.
origin()
for side in [-1,1]:
 for y in range(-29,33,6):
  box(4.10*side,y,.017,.175,.698,.022,'39353b')
  for k in range(9):box(4.10*side,y-.31+.077*k,.031,.139,.027,.009,'0e151a')
 for j in range(7):
  origin(side*7.6,-27+9*j,0,-side*pi/2)
  for x in [-3.78,3.82]:
   tube((x,-.32,.49),(x,-.32,6.18),.037,'726b5b',7)
   box(x,-.364,2.11,.321,.117,.34,'716f67')
   box(x,-.432,2.138,.259,.033,.151,'2e3535')
   for l in [-.07,0,.07]:box(x+l,-.449,2.147,.038,.012,.059,'a2a08e')
   for z0 in [1.1,1.74,3.96,5.31]:box(x,-.322,z0,.145,.092,.034,'262929')
   # Flowering foliage at the edge of the shop window, inside the sill.
   cyl(x,.323,.992,.239,.123,'a14e32',10,.159)
   for b0 in range(22):
    a=b0*2.3999;l=rand(.12,.35);z=rand(1.31,1.69)
    tip=(x+cos(a)*l,.281+sin(a)*l*.61,z)
    A=(x,.322,1.207);B=(x+cos(a)*l*.57,.322+sin(a)*l*.28,z-.06)
    face([A,(B[0]-.061,B[1]-.043,B[2]),tip,(B[0]+.062,B[1]+.041,B[2])],pick(['426231','4c7739','516436','777e22']),15)
    if b0%4==0:cyl(tip[0],tip[1],tip[2],.04,.034,pick(['ee7a2b','f896a9','fbd14b']),6,.019)
  # Cornice over the fascia, down-facing warm tubes and cable clips.
  box(0,-.524,3.69,8.69,.23,.054,'615c54')
  for k in range(-3,4):
   box(k*1.2,-.541,3.642,.43,.158,.048,'302c24')
   box(k*1.2,-.593,3.614,.379,.053,.021,'ffd08b',f=5)
origin()
R.setstate(st)
