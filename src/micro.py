"""Offline, tileable surfaces. Channel R is reflectance, GB are tangent
normal slopes. A carries height, coating wear or persistent local roughness.
All lengths are in metres in the shader."""
from pathlib import Path
import numpy as np
from scipy.ndimage import gaussian_filter,zoom,map_coordinates
from scipy.spatial import cKDTree
from scipy.special import expit
N=1024
rng=np.random.default_rng(93168)
y,x=np.indices((N,N),dtype='f')/N
def noise(n,m=None):
 m=m or n
 return zoom(rng.standard_normal((m,n)).astype('f'),(N/m,N/n),order=3,mode='grid-wrap',grid_mode=True,prefilter=True)
def blur(f,r):return gaussian_filter(f,r,mode='wrap')
def raw():return rng.standard_normal((N,N)).astype('f')
def layer(l,h,a,strength):
 u,v=[(np.roll(h,1,i)-np.roll(h,-1,i))*strength for i in (1,0)]
 sc=.5/np.sqrt(1+u*u+v*v)
 return np.clip(np.stack((l,.5+sc*u,.5+sc*v,a),axis=-1)*255+.5,0,255).astype('u1')
def warp(f,amount):
 return map_coordinates(f,((y+noise(7)*amount)*N,(x+noise(6)*amount)*N),order=1,mode='grid-wrap')
def aggregate(k,j):
 coords=np.c_[((x+.0014*noise(88))%1).ravel(),((y+.0015*noise(110))%1).ravel()]
 d,q=cKDTree(rng.random((k,2)),boxsize=1.).query(coords,k=2,workers=4)
 frac=((d[:,1]-d[:,0])*j).reshape(x.shape)
 return frac.astype('f'),rng.standard_normal(k)[q[:,0]].reshape(x.shape).astype('f')
arr=[]
fine,stones=aggregate(56000,340)
coarse,colour=aggregate(11500,318)
breaks,cell=aggregate(31,132)
breaks=warp(breaks,.012)
crack=np.exp(-breaks*3.3)*expit(noise(6)*4+.42*noise(64)-.92)
pebble=np.tanh(fine*2.8)*.21+np.tanh(coarse)*.34+.11*stones+.08*colour
grain=blur(pebble,.55)*.84+.082*raw()
low=noise(2)*.22+noise(5)*.13+noise(12)*.092+noise(34)*.055+noise(98)*.04
dim=expit((noise(7)+.36*noise(52)-1.05)*5)
l=.502+.29*low+.41*(grain-.34)+.061*stones+.035*raw()-.23*crack-.06*dim
arr.append(layer(l,grain+low*2-.75*crack, .56+low*.5+.28*(grain-.37)-crack*.24,1.25))
# Lime render, exposed base coat, chipped edges, vertical staining
broad=noise(2)*.102+noise(6)*.119+noise(14)*.052+noise(23)*.036
coarse=blur(raw(),1.48)
chips=expit((broad+noise(42)*.046+.125*coarse+.031*raw()-.286)*49)
stain=expit((noise(46,3)*.27+noise(115,5)*.089+broad-.25)*8)
rough=.12*raw()+.08*noise(200)+.16*coarse+broad
arr.append(layer(.538-.23*chips-.117*stain-.22*broad+.27*rough,rough-.36*chips,.9-.7*chips-.13*stain,.73))
# Weathered paving, broken corners, grit and individual sunken pavers
u=x*6;v=y*6
u+=.007*noise(64)+.0027*raw();v+=.007*noise(48)+.0029*raw()
q=abs((u%1)-.5)-.412;r=abs((v%1)-.5)-.412
edge=.083-np.sqrt(np.maximum(q,0)**2+np.maximum(r,0)**2)-np.minimum(np.maximum(q,r),0)
joint=np.clip(edge/.025,0,1)
level=rng.standard_normal((6,6))[np.floor(v).astype('i')%6,np.floor(u).astype('i')%6]
sub=.127*raw()+.067*noise(156)+.051*noise(59)+.079*noise(19)+.095*noise(6)
arr.append(layer(.214+joint*.306+level*.041+.29*sub-.29*crack,
  sub*.52+.96*blur(joint,1.2)+.172*level-.45*crack,.46+sub*.29+joint*.26,.94))
# Woven canvas, two intersecting thread sets, soft tension folds
S=x*213+noise(15)*.22;T=y*209+noise(16)*.2
warp1=np.abs(np.sin(S*np.pi));warp2=np.abs(np.sin(T*np.pi))
cotton=(warp1**1.67+warp2**1.67)*.24+.097*raw()
pleat=noise(7,4)*.55+noise(23,15)*.16+noise(56)*.054
arr.append(layer(.5+cotton*.367-.095+.053*pleat,cotton+.62*pleat,.76-.44*cotton,.39))
tex=np.vstack([np.hstack(arr[:2]),np.hstack(arr[2:])])
Path('detail.bin').write_bytes(tex.tobytes())
