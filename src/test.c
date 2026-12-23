#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "sim.c"
static void sound(int k){(void)k;}
static void saveGame(void){}
static void fail(const char *s){fprintf(stderr,"ERROR %s\n",s);exit(1);}
extern void* eglGetProcAddress(const char*);
static void *proc(const char *k){return eglGetProcAddress(k);}
#include "render.c"
#include "ui.c"
typedef void* E;
extern E eglGetDisplay(void*);
extern int eglInitialize(E,void*,void*),eglBindAPI(int),eglChooseConfig(E,int*,E*,int,int*),eglMakeCurrent(E,E,E,E);
extern E eglCreatePbufferSurface(E,E,int*),eglCreateContext(E,E,E,int*);
static B data[FILESIZE],pix[1920*1080*3];
static void screenshot(const char* file){printf("%s\n",file);fflush(stdout);
 render(.1f);hud();U code=GetError();if(code){printf("GL Error %x\n",code);exit(2);}
 ReadPixels(0,0,scrW,scrH,6407,5121,pix);
 FILE* fp=fopen(file,"wb");fprintf(fp,"P6\n%d %d\n255\n",scrW,scrH);
 for(int j=scrH-1;j>=0;j--)fwrite(pix+j*scrW*3,3,scrW,fp);
 fclose(fp);
}
static void simtest(void);
static void steps(int);
#include "walk.h"
#include "record.h"
#include "comparison.h"
#include "coast_check.h"
#include "rehearsal.h"
#include "stride_test.h"
#include "water_test.h"
#include "brake_test.h"
#include "encore_test.h"
#include "rain_test.h"
#include "lightcheck.h"
#include "road_job_test.h"
#include "coast_play.h"
#include "cast_play.h"
#include "cast_checks.h"
int main(int argc,char **argv){
 if(argc>1&&argv[1][0]=='f'){castControls();return 0;}
 if(argc>1&&argv[1][0]=='i'){checkJob(0);return 0;}
 if(argc>1&&argv[1][0]=='j'){screensTest();shelterTests();strideTest();harbourTest();brakingTests();return 0;}
 if(argc>1&&argv[1][0]=='e'){encore(0);return 0;}
 if(argc>1&&argv[1][0]=='a'){openingTests();return 0;}
 if(argc>1&&argv[1][0]=='t'){simtest();return 0;}
 if(argc>1&&argv[1][0]=='v'){scrW=832;scrH=468;}
 if(argc>2&&argv[2][0]=='h'){scrW=1920;scrH=1080;}
 if(argc>2&&argv[2][0]=='l')superSample=0;
 if(argc>1&&argv[1][0]=='x'){scrW=3840;scrH=2160;superSample=0;}
 E d=eglGetDisplay(NULL),cfg;int n;
 assert(eglInitialize(d,0,0)&&eglBindAPI(0x30A2));
 int attr[]={0x3033,1,0x3040,8,0x3025,24,0x3024,8,0x3023,8,0x3022,8,0x3038};
 assert(eglChooseConfig(d,attr,&cfg,1,&n)&&n);
 E surf=eglCreatePbufferSurface(d,cfg,(int[]){0x3057,scrW,0x3056,scrH,0x3038});
 E ctx=eglCreateContext(d,cfg,0,(int[]){0x3038});assert(eglMakeCurrent(d,surf,surf,ctx));
 FILE *f=fopen("../Beach.dat","rb");assert(f&&fread(data,1,sizeof(data),f)==FILESIZE);fclose(f);initGL(data);
 fresh();climate(0,-1,0);citizens(0);
 if(argc>1&&argv[1][0]=='g'){
  startOpening();screenshot("title.ppm");
  openingRun(0,1);steps(245);screenshot("newhud.ppm");
  press('M');screenshot("directions.ppm");press('M');
  sceneShot=screenshot;encore(1);return 0;
 }
 if(argc>1&&argv[1][0]=='x'){checkOutputs();return 0;}
 if(argc>1&&argv[1][0]=='r'){castPass(argc>2&&argv[2][0]=='l');return 0;}
 if(argc>1&&argv[1][0]=='n'){marketShower();return 0;}
 if(argc>1&&argv[1][0]=='m'){travelShots();return 0;}
 if(argc>1&&argv[1][0]=='o'){checkJob(1);return 0;}
 if(argc>1&&argv[1][0]=='k'){showroom();return 0;}
 if(argc>1&&argv[1][0]=='y'){glassCapture();return 0;}
 if(argc>1&&argv[1][0]=='q'){encore(1);return 0;}
 if(argc>1&&argv[1][0]=='b'){openingRun(1,1);return 0;}
 if(argc>1&&argv[1][0]=='s'){inspectHarbour();return 0;}
 if(argc>1&&argv[1][0]=='l'){
  press(13);hideHUD=1;g.weather=1;g.time=10;climate(0,-1,0);
  Car tmp=g.roadster;g.roadster=g.auto3;g.auto3=tmp;
  player()->x=g.auto3.x;player()->y=g.auto3.y;g.drive=1;g.yaw=g.auto3.a;followDist=7;
  screenshot("rollLight.ppm");key[32]=1;screenshot("stopLight.ppm");return 0;
 }
 if(argc>1&&argv[1][0]=='v'){recordGame();return 0;}
 if(argc>1&&argv[1][0]=='z'){realDrive();return 0;}
 if(argc>1&&argv[1][0]=='d'){daylight();return 0;}
 if(argc>1&&argv[1][0]=='p'){panorama();return 0;}
 if(argc>1&&argv[1][0]=='w'){crosswalk();return 0;}
 if(argc>1&&argv[1][0]=='u'){compareRides(argc>2&&argv[2][0]=='a');return 0;}
 if(argc>1&&argv[1][0]=='r'){
  mode=0;allStops(0,1,1,0);followFriend(1,0);followFriend(2,1);
  visitMani();screenshot("mani.ppm");press('E');screenshot("sixmonths.ppm");press('E');steps(87);screenshot("reunion.ppm");
  return 0;
 }
 if(argc>1&&(argv[1][0]=='c'||argv[1][0]=='f')){
  mode=0;
  assert(routewalk(0));press('P');screenshot("phone.ppm");press('P');
  assert(move('D',3.84f));assert(move('W',33.85f));assert(move('A',-4.46f));
  press(32);steps(32);screenshot("climb.ppm");steps(46);assert(interact(5));steps(245);
  screenshot("terminal.ppm");assert(move('A',-5.49f));assert(move('W',-10.44f));
  press('E');screenshot("counter.ppm");press('E');press('E');press('E');
  assert(move('D',0));assert(move('W',-3.24f));assert(interact(7));
  assert(move('W',13.72f));press('E');screenshot("amal.ppm");press('E');screenshot("rohit.ppm");press('E');screenshot("gopal.ppm");press('E');if(argv[1][0]=='f')return 0;
  assert(move('W',17));assert(move('D',3.79f));assert(move('W',19.37f));assert(interact(9));
  steps(160);screenshot("takeoff.ppm");steps(628);screenshot("flight.ppm");steps(378);screenshot("sky.ppm");
  press('V');screenshot("wing.ppm");press('V');steps(1000);
  assert(move('W',-1.55f));screenshot("baggage.ppm");assert(interact(10));
  assert(move('D',7.69f));assert(move('W',18.84f));assert(move('A',.36f));assert(interact(11));
  steps(245);screenshot("room.ppm");
  assert(move('A',-2.37f));assert(move('W',5.25f));assert(move('A',-4.55f));assert(interact(12));
  assert(move('D',-2.4f));assert(move('S',-1.62f));assert(move('D',0));assert(interact(13));steps(265);
  screenshot("call.ppm");
  press('O');press('E');screenshot("board.ppm");press('O');
  assert(move('S',-7.36f));assert(interact(14));steps(260);screenshot("office.ppm");
  assert(move('W',4.92f));assert(interact(15));assert(move('S',.11f));assert(move('A',-4.11f));assert(interact(16));
  assert(move('D',4.05f));assert(interact(17));assert(move('A',0));assert(move('W',5));assert(targetNear());
  press('E');screenshot("case.ppm");press('2');screenshot("ending.ppm");
  followFriend(1,0);followFriend(2,1);
  press('P');screenshot("group.ppm");press('P');
  visitMani();screenshot("mani.ppm");press('E');screenshot("sixmonths.ppm");press('E');steps(87);screenshot("reunion.ppm");
  press('E');assert(g.stage==20&&valid(&g));steps(270);screenshot("free.ppm");
  puts("PASS 23 in-engine route captures with no direct positioning");return 0;
 }
 screenshot("menu.ppm");press(13);
 key['W']=1;for(int i=0;i<48;i++)tick(1.f/60);
 screenshot("street.ppm");press(77);screenshot("map.ppm");press(77);
 player()->x=-9.65f;player()->y=.15f;g.yaw=-PI/2;g.view=1;viewBlend=1;ground=.13f;
 screenshot("shop.ppm");
 player()->x=.1f;player()->y=1.66f;g.yaw=0;g.pitch=-.09f;g.weather=3;g.time=13;g.wet=0;climate(.05f,-1,0);
 screenshot("heat.ppm");
 g.weather=2;g.time=20;g.wet=1;climate(.05f,-1,0);g.view=0;viewBlend=0;
 stain(player(),0,.9f);stain(player(),2,.7f);player()->soaked=.94f;splash[0]=(Plume){-1.55f,3.45f,.31f,4.8f,1};
 screenshot("rain.ppm");splash[0].life=0;
 g.view=1;viewBlend=1;player()->x=-5.79f;player()->y=2.15;g.yaw=-1.38f;g.weather=1;g.time=15;climate(.05f,-1,0);screenshot("glass.ppm");
 puts("7 rendered scenes, no GL errors");return 0;
}
#include "checks.c"
