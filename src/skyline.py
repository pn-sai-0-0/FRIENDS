# Only the distant perimeter lots. Keep the original block extents and
# continue the random sequence used for the rest of the market.
def surround(x,y,h,w,d,i):
 t=R.getstate()
 R.seed(6088+i)
 origin(x,y,0)
 slate=pick(['928974','9e9186','d0ba9d','c2bcad','b4af9c','b38c6c','787e7b','b7aa99'])
 box(0,0,h*.5,w,d,h,slate,f=39)
 box(0,0,h+.03,w+.35,d+.35,.28,'b4ab9a')
 box(0,0,h+.43,w+.01,d+.01,.58,slate)
 box(-.13*w,.15*d,h+1.49,w*.41,d*.43,2.4,'959181')
 box(-.13*w,.15*d,h+2.75,w*.45,d*.49,.22,'d7c9af')
 for a in [-1,1]:
  box(a*(w/2-.16),0,h/2,.426,d+.235,h,'c6b9ab')
  box(0,a*(d/2-.19),h/2,w+.14,.47,h,'c4baa9')
 for j in range(1,int(h//3.06)+1):
  z=3.06*j-.294
  if z>h-.37:break
  box(0,0,z,w+.443,d+.57,.196,'d0c3ab')
  if (i%3)!=1:
   n=w*.35
   for a in [-1,1]:
    box(a*.222*w,-d*.5-.32,z,n+.21,1.06,.197,'b9ad99')
    box(a*.222*w,-d*.5-.82,z+.515,n+.21,.117,.92,'746d61' if i%3 else '535963')
    box(a*.222*w,-d*.5-.833,z+1.016,n+.26,.16,.078,'aea68e')
  if i%2:
   for a in (-1,1):
    xx=a*(w/2+.18)
    box(xx,0,z,.86,d*.679,.168,'d0c4a8')
    box(xx+.40*a,0,z+.582,.093,d*.68,.813,'696967')
    for l in [-1,0,1]:box(xx+.44*a,d*.314*l,z+.6,.14,.145,.913,'c6bfaf')
 for a in (-1,1):
  cyl(w*.32,a*.25*d,h+.6,1.55,.78,'303135',12)
  for k in range(5):cyl(w*.32,a*.25*d,h+.62+.32*k,.087,.8,'514f4a',12)
 if i%3!=1:
  cyl(0,.11,h+2.69,4.42,.055,iron,7)
  for k in range(5):box(0,.11,h+5.58+.315*k,1.34-.146*k,.13,.084,'534645')
 R.setstate(t);origin()
