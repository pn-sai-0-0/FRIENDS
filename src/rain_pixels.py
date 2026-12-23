"""Compare the same parked cockpit in rain, without advancing world time."""
from PIL import Image, ImageChops
for vehicle in ['rainAuto','rainHatch','rainOpen']:
 a,b=[Image.open(vehicle+str(i)+'.ppm').convert('L') for i in range(2)]
 w,h=a.size
 assert b.size==a.size
 # Even on a dark sky, the black blade must be visible and localised.
 diff=ImageChops.subtract(a,b)
 mask=diff.point(lambda x: 255 if x>=36 else 0)
 n=mask.histogram()[255]
 x,y,X,Y=mask.getbbox()
 assert n>w*h*.001 and n<w*h*.07 and Y-y>h*.23,(vehicle,n,(x,y,X,Y))
 # No camera-wide rain clearing on dashboard and instrument panel.
 assert not ImageChops.difference(a,b).crop((0,int(h*.84),w,h)).getbbox()
 print('PASS moving wiper and unchanged dashboard',vehicle,n)
