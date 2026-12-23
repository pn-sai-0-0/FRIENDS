# Recessed shop displays. Local -Y faces the promenade. Materials include painted
# timber, lamp glass, metal frames and stacked stock behind the grille.
def displayBay(i,b,x,r,top,style):
 if style==3:return
 rng=R.Random(1123+i*5+b)
 mat=['563329','314139','3e3935','385059','704830'][i%5]
 box(x,-.228,(top+.29)/2,2*r,.071,top-.29,'211f1c')
 box(x,-.309,.52,2*r,.225,.48,mat)
 for t in (-1,1):
  box(x+t*.952*r,-.334,(top+.26)/2,.066,.257,top-.26,'3b3431')
  box(x+t*.968*r,-.473,(top+.26)/2,.011,.031,top-.26,'bda37d')
 if b or i%2:
  # Stepped displays, book spines, cloth bolts, tea tins and jars.
  for row in range(3):
   z=.803+.354*row
   box(x,-.356,z,1.85*r,.277,.045,mat)
   box(x,-.496,z,1.85*r,.019,.021,'c49c64')
   for m in range(10):
    X=x+(m-4.5)*r*.174
    h=rng.uniform(.152,.282)
    color=rng.choice(['365461','a26339','876031','903926','978578','806137','41553e','493f2d','b09658'])
    if i%3==0:
     cyl(X,-.376,z+.02,h,.065,color,7)
     cyl(X,-.376,z+.02+h,.023,.055,'b19d73',8)
     cyl(X,-.376,z+.068,.066,.066,'cec09d',7)
    elif i%3==1:
     for k in range(3):
      box(X,-.366,z+.066+.081*k,.148,.179,.069,color if k%2 else mat)
    else:
     box(X,-.368,z+.022+h*.5,.134,.189,h,color)
     box(X,-.461,z+.026+h*.688,.098,.009,.024,'ac975f')
  for u in (-1,0,1):
   box(x+u*r*.567,-.518,1.297,.026,.039,1.138,'342c20')
  box(x,-.35,1.91,r*1.91,.298,.082,mat)
  box(x,-.444,1.856,r*1.46,.06,.026,'d49756',f=5)
 else:
  for t in (-1,1):
   X=x+t*r*.458
   box(X,-.327,1.174,.88*r,.13,1.85,mat)
   box(X,-.405,1.436,.695*r,.064,1.146,'203039',f=2)
   box(X,-.41,.534,.69*r,.058,.433,'42372c')
   for h in [.936,1.35,1.79]:box(X,-.452,h,.72*r,.049,.039,'685039')
   for h in [.911,1.146]:tube((x+t*.131,-.406,h),(x+t*.131,-.512,h),.019,'9c8355')
   tube((x+t*.131,-.51,.911),(x+t*.131,-.51,1.146),.018,'a4895b',8)
 if style!=1 and (i+b)%2 and top>2.6:
  for j in range(9):
   X=x+(j-4)*.24*r
   paint=['2b4942','77332e','26393a','64402a'][i%4] if j%2 else 'd6b986'
   face([(X-.12*r,-.33,2.67),(X+.12*r,-.33,2.67),(X+.12*r,-1.244,2.39),(X-.12*r,-1.244,2.39)],paint)
   box(X,-1.23,2.304,.24*r,.042,.18,paint)
  for t in (-1,1):
   tube((x+t*r,-.235,2.086),(x+t*r,-1.24,2.38),.017,'362a2a')
