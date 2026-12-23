// World-space diffuse sky visibility. Street distance is the long axis.
// Pack the 36 cross sections beside the sky radiance without a new sampler.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <omp.h>
using namespace std;
constexpr int W=1024,D=128,H=36,L=W*D;
constexpr float unit=0.171875f,dz=0.25f;
struct Point {float x,y,z;};
struct Vertex {Point p;int8_t n[4];uint8_t rgbf[4];uint16_t t[2];};
static_assert(sizeof(Vertex)==24);
static float coverage[H*L],light[H*L];
static float road(float y){float b=max(0.f,-y-46);return -.0055f*b*b;}
static float saturate(float x){return min(1.f,max(0.f,x));}
static void deposit(Point a,float a0){
 int x=int(floor((a.x-road(a.y))/unit+64)),y=int(floor((a.y+122)/.15625f)),z=int(floor((a.z-.152f)/dz));
 if(unsigned(x)<D && unsigned(y)<W && unsigned(z)<H){
  auto &oc=coverage[z*L+x*W+y];
  oc=max(oc,a0);
 }
}
static Point diff(Point a,Point b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
static float length(Point a){return sqrt(a.x*a.x+a.y*a.y+a.z*a.z);}
static void triangle(Vertex *v){
 Point a=v[0].p,b=v[1].p,c=v[2].p;
 if(max({a.z,b.z,c.z})<.153f||min({a.z,b.z,c.z})>9.16f||
  min({a.y,b.y,c.y})>38||max({a.y,b.y,c.y})< -122)return;
 int f=v->rgbf[3];
 Point u=diff(b,a),w=diff(c,a);
 float area=length({u.y*w.z-u.z*w.y,u.z*w.x-u.x*w.z,u.x*w.y-u.y*w.x});
 float longest=max({length(u),length(w),length(diff(b,c))});
 int steps=max(1,int(ceil(longest*11.7f)));
 float opacity=(f==15?.235f:f==10||f==2?.32f:1.f)*max(.112f,saturate(area/(longest*.110f+.00001f)));
 for(int j=0;j<=steps;j++)for(int k=0;k<=steps-j;k++)
  deposit({a.x+(u.x*j+w.x*k)/steps,a.y+(u.y*j+w.y*k)/steps,a.z+(u.z*j+w.z*k)/steps},opacity);
}
static float sample(const float *layer,float x,float y){
 if(x<0||x>=D-1||y<0||y>=W-1)return 1;
 int i=(int)x,j=(int)y;const float *p=layer+i*W+j;
 float dx=x-i,dy=y-j;
 return (p[0]*(1-dy)+p[1]*dy)*(1-dx)+(p[W]*(1-dy)+p[W+1]*dy)*dx;
}
int main(int argc,char**argv){
 if(argc!=4)return 1;
 FILE*source=fopen(argv[1],"rb");if(!source)return 2;
 Vertex v[3];while(fread(v,sizeof(Vertex),3,source)==3)triangle(v);fclose(source);
 // Propagate visibility down from the sky. The bend is folded back into
 // the lookup address at each sample, keeping rays straight in world space.
 constexpr int N=40;
 #pragma omp parallel for schedule(static) num_threads(6)
 for(int y=0;y<W;y++){
  for(int x=0;x<D;x++)for(int z=0;z<H;z++){
   unsigned i=L*z+W*x+y;
   float ambient=0;
   float wy=-122+(y+.5f)*.15625f;
   float center=road(wy);
   for(int n=0;n<N;n++){
    float a=2.39996323f*n,c=sqrtf((n+.5f)/N),s=sqrtf(1-c*c);
    float sx=cosf(a)*dz*s/(c*unit),sy=sinf(a)*dz*s/(c*.15625f);
    float march=1,shade=0;
    for(int k=1;k<min(27,H-z)&&march>.029f;k++){
     float dy=k*sy;
     float xx=x+k*sx+(center-road(wy+dy*.15625f))/unit,yy=y+dy;
     if(xx<0||xx>=D-1||yy<0||yy>=W-1)break;
     float hit=sample(coverage+(z+k)*L,xx,yy);
     float range=k*dz/c;
     shade+=hit*march/(1+.286f*range);
     march*=1-hit;
    }
    ambient+=1-shade;
   }
   light[i]=saturate(ambient/N);
  }
 }
 vector<unsigned char> rgba(L*H*4);
 FILE *sky=fopen(argv[2],"rb");if(!sky)return 3;
 for(int i=0;i<L*H;i++)if(fread(&rgba[i*4],1,3,sky)!=3)return 4;
 fclose(sky);
 for(int z=0;z<H;z++)for(int x=0;x<D;x++)for(int y=0;y<W;y++){
  int addr=((z/4*D+x)*4096+(z%4)*W+y)*4+3;
  rgba[addr]=lroundf(light[z*L+x*W+y]*255.f);
 }
 FILE *o=fopen(argv[3],"wb");if(!o)return 5;
 if(fwrite(rgba.data(),1,rgba.size(),o)!=rgba.size())return 6;
 return fclose(o);
}
