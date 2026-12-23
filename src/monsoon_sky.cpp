// Precompute an upper hemisphere light transport lookup. Columns carry optical
// depth, open-sky contribution and sunlight visibility through the density field.
#include <cmath>
#include <cstdio>
#include <algorithm>
#include <cstdint>
using namespace std;
const int N=512,H=96,W=4096,R=1152;
float deck[H][N][N],light[H][N][N];
unsigned char data[R][W][3];
static float sat(float a){return min(1.f,max(a,0.f));}
static float rnd(int x,int y,int z,int s){
 uint32_t u=(x&(s-1))*735991u+(y&(s-1))*9193u+z*53917u;
 u^=u>>16;u*=0x7feb352dU;u^=u>>15;u*=0x846ca68bU;u^=u>>16;
 return float(u)/float(4294967296.);
}
static float blend(float a,float b,float t){return a+(b-a)*t;}
static float herm(float x){return x*x*(3-2*x);}
float noise(int s,float x,float y,float z){
 float f=s*(1.f/N);
 x*=f;y*=f;z*=f;int i=floor(x),j=floor(y),k=floor(z);
 x=herm(x-i);y=herm(y-j);z=herm(z-k);
 auto v=[&](int k){return blend(blend(rnd(i,j,k,s),rnd(i+1,j,k,s),x),blend(rnd(i,j+1,k,s),rnd(i+1,j+1,k,s),x),y);};
 return blend(v(k),v(k+1),z);
}
float sampleXY(float a[H][N][N],float x,float y,int k){
 int ix=floorf(x),iy=floorf(y);float u=x-ix,v=y-iy;
 int l=ix&511,r=(ix+1)&511,t=iy&511,b=(iy+1)&511;
 return blend(blend(a[k][t][l],a[k][t][r],u),blend(a[k][b][l],a[k][b][r],u),v);
}
int main(int narg,char **args){
 if(narg!=2)return 1;
 #pragma omp parallel for schedule(dynamic,2)
 for(int k=0;k<H;k++)for(int j=0;j<N;j++)for(int i=0;i<N;i++){
  // A flattened condensation level below a sheared, eroded cumulus cap.
  float z=k, x=i+.21f*k,y=j+.05f*k;
  float base=.52f*noise(4,x,y,19)+.48f*noise(8,x,y,3);
  float height=(k-2.f)/89.f;
  x+=7.f*noise(16,x,y,z);y-=6.f*noise(16,y,x,z);
  float crest=noise(8,x,y,z*.72f)*.34f+noise(16,x,y,z*.88f)*.23f+
   noise(32,x,y,z)*.15f+noise(64,x,y,z)*.082f+
   noise(128,x,y,z)*.054f+noise(256,x,y,z)*.034f;
  float shape=.29f*base+crest-.688f-.166f*height*height;
  float edge=(.5f-noise(4,x,y,7))*13.f;
  deck[k][j][i]=sat(shape*16.5f)*sat((k-3+edge)*.41f)*sat((H-1-k)*.16f);
 }
 for(int k=H-2;k>=0;k--)for(int j=0;j<N;j++)for(int i=0;i<N;i++){
  light[k][j][i]=sampleXY(light,i+.74f,j+1.12f,k+1)+deck[k][j][i]*.154f;
 }
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<R;j++)for(int i=0;i<W;i++){
  float a=(i+.5f)*6.2831853f/W;
  float alt=(j+.5f)/R;alt=alt*alt*1.5707963f;
  float t=1.f/max(.047f,tanf(alt)),sx=cosf(a)*t,sy=sinf(a)*t;
  float rad=0,sun=0,trans=1;
  for(int k=0;k<H&&trans>.004f;k++){
   float x=42+(k+102.f)*sx,y=264+(k+102.f)*sy;
   float d=sampleXY(deck,x,y,k);
   if(d<.001f)continue;
   float e=1-expf(-d*.186f*(1+.35f*t));
   float l=sampleXY(light,x,y,k);
   float v=expf(-l*.86f);
   rad+=trans*e*(.37f+.27f*k/H+v*.25f+.22f*expf(-l*.192f));
   sun+=trans*e*v;
   trans*=1-e;
  }
  data[j][i][0]=roundf(255*sat(1-trans));data[j][i][1]=roundf(255*sat(rad));data[j][i][2]=roundf(255*sat(sun));
 }
 FILE*f=fopen(args[1],"wb");if(!f)return 2;
 int ok=fwrite(data,1,sizeof(data),f)==sizeof(data);return fclose(f)||!ok;
}
