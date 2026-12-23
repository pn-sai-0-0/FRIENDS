def room(idx,col,accent,h,w):
 # Walls are real sections. The 2.34 m centre entrance has no invisible blocker.
 base='a05333';timber='68402d';metal='394246'
 box(0,4.6,(3.1+h)*.5,w,9,h-3.1,col)
 box(0,3.63,3.09,w,7.54,.18,'efe0be')
 def solid(x,y,z,w,d,h,col):
  box(x,y,z,w,d,h,col);wall(x,y,w,d,z+h/2)
 solid(0,7.39,1.6,8.91,.2,3.18,col)
 box(0,7.25,.62,8.91,.05,1,accent)
 for a in [-1,1]:
  solid(a*4.4,3.7,1.57,.18,7.5,3.12,'ddc498')
  solid(a*2.78,0,.51,3.19,.34,.96,accent)
  walls[-1][-1]=3.2
  box(a*2.78,0,2.76,3.2,.34,.52,accent)
  for x in [1.19,2.68,4.27]:box(a*x,0,1.61,.135,.34,3,base)
  box(a*2.78,-.059,1.738,3.02,.016,1.50,'abd5d9',f=10)
  for j in range(5):box(a*(1.39+.65*j),0,1.76,.031,.042,1.58,metal)
  box(a*1.1,-.15,1.52,.06,.08,2.91,'ffcf7c',f=5)
  box(a*4.28,3.7,.62,.08,7.26,1,accent)
  for y in [1.5,4.9]:
   cyl(a*1.86,y,2.64,.36,.017,ink,5)
   cyl(a*1.86,y,2.53,.16,.24,accent,10,.064)
   cyl(a*1.86,y,2.48,.057,.17,'fff7be',10,f=5)
 for x in range(-4,5):
  box(x*.95,3.57,.132,.016,7.34,.008,'725452')
 for j in range(9): box(0,j*.86,.132,8.68,.016,.008,'725452')
 box(0,3.68,.125,8.77,7.27,.012,pick(['dcbd94','a37b5c','c09a84']))
 box(0,-.01,.14,2.1,.87,.025,'623f36')
 box(0,.03,2.74,2.23,.34,.48,accent)
 sign(0,-.16,2.73,1.6,.37,'OPEN','194644')
 # Serving counter, clerk access and displays
 solid(-.37,4.7,.589,4.75,.86,.91,base)
 box(-.37,4.7,1.07,4.91,.99,.085,'382a2a')
 for i in range(14):box(i*.34-2.57,4.248,.6,.035,.05,.8,'c38353')
 box(1.2,4.65,1.18,.35,.31,.14,iron)
 box(1.2,4.56,1.38,.48,.08,.31,ink);box(1.2,4.514,1.38,.42,.012,.25,'77b6b6')
 sign(-.61,4.20,.71,2.85,.51,['GROCERIES','BOX OFFICE','CLINIC','FILTER COFFEE','MEDICINES','FLOWERS','PRINTS','BOOKS','TAILOR','TIFFIN','RECEPTION','RENTALS','FRESH FRUIT','TICKETS'][idx],accent)
 if idx==1:
  box(0,7.21,1.89,5.5,.08,2.09,ink)
  sign(0,7.14,1.9,5.25,1.83,'CINEMA    7 PM','632136','ffcc68')
 else:
  for x in [-2.28,.05,2.38]:
   solid(x,6.89,.69,2.22,.54,1.12,timber)
   for z in [1.25,1.81,2.34]:
    box(x,6.89,z,2.26,.58,.05,base)
    for i in range(7):
     X=x-.9+.29*i; C=pick([accent,white,red,'d2b173',green,'98939c','31364c'])
     if idx==4:C=pick(['f6e9d2','e5d3bc','6dc4c4'])
     if idx in [7,4,6,0,13,10,2,11,1]:
      ht=rand(.18,.435)
      box(X,6.78,z+ht/2+.03,.236,.28,ht,C)
      box(X,6.636,z+ht*.65,.236,.02,.04,white)
     else:
      cyl(X,6.78,z+.024,rand(.18,.38),.104,C,8,.08)
      cyl(X,6.78,z+.086,.07,.109,white,8)
 if idx in (3,9,0,12):
  cyl(-1.68,4.7,1.11,.6,.24,'c09c75',12)
  cyl(-1.68,4.7,1.69,.07,.251,iron)
  for j in range(5):cyl(-1+j*.27,4.52,1.11,.168,.057,'e6d7bf',8,.082)
  for a in [-1,1]:
   x=a*2.84;wall(x,2.13,1.53,2,1.1)
   cyl(x,2.13,.14,.77,.09,ink)
   cyl(x,2.13,.88,.086,.71,'794536',22)
   for j in [-1,1]:
    cyl(x,2.13+j*.85,.125,.45,.135,iron)
    cyl(x,2.13+j*.85,.54,.082,.27,red)
 if idx in [10,2]:
  solid(-2.94,2.05,.39,1.76,2.35,.49,timber)
  box(-2.94,2.05,.72,1.74,2.34,.2,white)
  box(-2.94,1.65,.86,1.78,1.42,.084,'378982')
  box(-2.94,2.8,.9,1.42,.57,.16,'f4e6d2')
 if idx in [5,12,3,10,4]:
  for a in [-1,1]:
   x=3.81*a;wall(x,-.57,.59,.6,1)
   cyl(x,-.57,.13,.53,.19,'ab543a',10,.31)
   for i in range(9):
    tube((x,-.57,.64),(x+rand(-.35,.35),rand(-.82,-.32),rand(.82,1.5)),.1,pick(['457640','25593c','5e8d37']),4,.02)
