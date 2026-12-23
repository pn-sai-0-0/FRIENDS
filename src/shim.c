#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
typedef void* E;
typedef unsigned int U;
typedef unsigned char B;
typedef unsigned long long Q;
typedef long long I;
#define MS __attribute__((ms_abi))
extern void* eglGetProcAddress(const char*);
extern int eglMakeCurrent(E,E,E,E);
extern E eglGetDisplay(void*);
extern int eglInitialize(E,void*,void*),eglBindAPI(int),eglChooseConfig(E,int*,E*,int,int*);
extern E eglCreatePbufferSurface(E,E,int*),eglCreateContext(E,E,E,int*);
extern MS void start(void);
#include "shims.h"
MS double Mocksqrt(double x){return sqrt(x);}
MS double Mockfloor(double x){return floor(x);}
MS double Mocksin(double x){return sin(x);}
MS double Mockcos(double x){return cos(x);}
MS double Mocktan(double x){return tan(x);}
MS double Mockexp(double x){return exp(x);}
MS double Mockatan2(double y,double x){return atan2(y,x);}
MS int Mocksprintf(char *out,const char *s,...){
 __builtin_ms_va_list ap;__builtin_ms_va_start(ap,s);
 int count=0;
 for(const char*o=s;*o;o++)if(*o=='%'){if(o[1]=='%')o++;else count++;}
 assert(count<=4);
 Q a=count>0?__builtin_va_arg(ap,Q):0,b=count>1?__builtin_va_arg(ap,Q):0,
   c=count>2?__builtin_va_arg(ap,Q):0,d=count>3?__builtin_va_arg(ap,Q):0;
 __builtin_ms_va_end(ap);
 return sprintf(out,s,a,b,c,d);
}
static unsigned frame=0,commits=0;
static char *step;
static int resume;
static void filename(char dest[4096],const char*name){
 assert(!strcmp(name,"Eight.sav")||!strcmp(name,"Eight.tmp"));
 char *root=getenv("FRIENDS_TEST_SLOT");assert(root&&strlen(root)<4050);
 snprintf(dest,4096,"%s/%s",root,name);
}
MS int MockMoveFileExA(char*from,char*to,U flags){
 assert(flags==9);
 char src[4096],dst[4096];filename(src,from);filename(dst,to);
 if(!resume)assert(frame==(commits==0?4:5));
 commits++;return !rename(src,dst);
}
MS FILE* Mockfopen(char*n,char*mode){
 if(!strcmp(n,"Beach.dat"))return fopen("../Beach.dat",mode);
 char dest[4096];filename(dest,n);return fopen(dest,mode);
}
MS int Mockfclose(FILE* f){return fclose(f);}
MS Q Mockfread(void*a,Q b,Q c,FILE*d){return fread(a,b,c,d);}
MS Q Mockfwrite(void*a,Q b,Q c,FILE*d){return fwrite(a,b,c,d);}
MS int MockMessageBoxA(E a,const char*b,const char*c,U d){fprintf(stderr,"ERROR %s\n",b);return 0;}
MS void MockExitProcess(int n){
 assert(n==0&&frame==(resume?1:5));
 if(resume)assert(commits==(!strcmp(step,"broken")?1:0));else assert(commits==2);
 printf("PASS Win64 ABI object / mocked Windows with OpenGL / %s / %d frames / %d save commits\n",step,frame,commits);
 exit(0);
}
static int w,h,switches;
static U windowStyle;
MS int MockGetSystemMetrics(int n){return n?720:1280;}
MS E MockCreateWindowExA(U e,char*c,char*t,U style,int x,int y,int a,int b,E p,E m,E i,E d){
 assert(style==0x80000000U&&x==0&&y==0&&a==1280&&b==720);
 windowStyle=style|0x10000000U;w=a;h=b;return (E)1;
}
MS I MockSetWindowLongPtrA(E hwnd,int n,I s){
 assert(n==-16);U old=windowStyle;windowStyle=(U)s;return old;
}
MS int MockSetWindowPos(E hwnd,E after,int x,int y,int a,int b,U flags){
 assert(flags==0x34);
 if(switches==0)assert(a==1066&&b==599&&windowStyle==0x10CA0000U);
 else assert(a==1280&&b==720&&windowStyle==0x90000000U);
 w=a;h=b;switches++;return 1;
}
MS int MockCoInitializeEx(E a,U b){return -1;}
MS U MockGetModuleFileNameW(void*a,void*b,U n){return 0;}
MS E MockGetProcAddress(E a,const char*b){return NULL;}
MS int MockGetClientRect(E a,int*r){r[2]=w;r[3]=h;return 1;}
MS int MockGetCursorPos(int*r){r[0]=w/2;r[1]=h/2;return 1;}
MS int MockQueryPerformanceFrequency(I *i){*i=1000;return 1;}
MS int MockQueryPerformanceCounter(I*i){*i=40*frame;return 1;}
MS int MockSwapBuffers(E dc){assert(testGetError()==0);frame++;return 1;}
static MS I (*callback)(E,U,Q,I);
MS int MockRegisterClassExA(void **wc){callback=wc[1];return 1;}
MS int MockPeekMessageA(E a,E b,U c,U d,U e){
 if(resume){if(frame==1)callback(0,16,0,0);return 0;}
 if(frame==1||frame==3){callback(0,256,122,0);callback(0,256,122,1LL<<30);callback(0,257,122,0);}
 if(frame==5)assert(switches==2);
 if(frame==1)callback(0,256,13,0);
 if(frame==2)callback(0,256,'W',0);
 if(frame==3)callback(0,256,'W',1LL<<30);
 if(frame==4)callback(0,256,'E',0);
 if(frame==5)callback(0,16,0,0);
 return 0;
}
#define STUB(k) MS Q Mock##k(void){return 1;}
STUB(AdjustWindowRect) STUB(ChoosePixelFormat) STUB(ClientToScreen) STUB(CoCreateInstance) STUB(CoUninitialize)
STUB(DefWindowProcA) STUB(DispatchMessageA) STUB(GetDC) STUB(GetForegroundWindow)
STUB(GetModuleHandleA) STUB(PlaySoundA) STUB(SetCurrentDirectoryW) STUB(SetCursor)
STUB(SetCursorPos) STUB(SetPixelFormat) STUB(SetProcessDPIAware) STUB(ShowWindow) STUB(Sleep) STUB(TranslateMessage)
STUB(wglCreateContext) STUB(wglMakeCurrent)
int main(int argc,char**argv){
 assert(argc==2); step=argv[1];resume=strcmp(step,"play")!=0;
 E d=eglGetDisplay(NULL),cfg;int n;
 assert(eglInitialize(d,0,0)&&eglBindAPI(0x30A2));
 int attr[]={0x3033,1,0x3040,8,0x3025,24,0x3024,8,0x3023,8,0x3022,8,0x3038};
 assert(eglChooseConfig(d,attr,&cfg,1,&n)&&n);
 E surf=eglCreatePbufferSurface(d,cfg,(int[]){0x3057,1280,0x3056,720,0x3038});
 E ctx=eglCreateContext(d,cfg,0,(int[]){0x3038});assert(eglMakeCurrent(d,surf,surf,ctx));start();return 1;
}
