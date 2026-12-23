from PIL import Image, ImageChops
# Poses and lighting are fixed between the two captures.
a,b=[Image.open(name+'.ppm').convert('RGB') for name in ('rollLight','stopLight')]
diff=ImageChops.difference(a,b)
red=diff.getchannel('R')
box=red.point(lambda x: 255 if x>=40 else 0).getbbox()
assert box and box[2]-box[0]>60,box
assert sum(red.histogram()[40:])>=20
print('PASS visible brake lamp response',box)
