/* Record a fresh save with the same renderer and input handlers as the game.
   Inspector pauses gameplay. Repeat its held frames in the video stream. */
#define main setup_offscreen
#include "test.c"
#undef main
static void holdView(int frames){
 render(.05f);hud();assert(!GetError());ReadPixels(0,0,scrW,scrH,6407,5121,pix);
 for(int f=0;f<frames;f++)for(int y=scrH-1;y>=0;y--)fwrite(pix+y*scrW*3,1,scrW*3,stdout);
 captureFrames+=frames;
}
int main(void){
 scrW=1088;scrH=612;
 E d=eglGetDisplay(NULL),cfg;int n;
 assert(eglInitialize(d,0,0)&&eglBindAPI(0x30A2));
 int attr[]={0x3033,1,0x3040,8,0x3025,24,0x3024,8,0x3023,8,0x3022,8,0x3038};
 assert(eglChooseConfig(d,attr,&cfg,1,&n)&&n);
 E surf=eglCreatePbufferSurface(d,cfg,(int[]){0x3057,scrW,0x3056,scrH,0x3038});
 E ctx=eglCreateContext(d,cfg,0,(int[]){0x3038});assert(eglMakeCurrent(d,surf,surf,ctx));
 FILE *f=fopen("../Beach.dat","rb");assert(f&&fread(data,1,sizeof(data),f)==FILESIZE);fclose(f);initGL(data);
 fresh();climate(0,-1,0);citizens(0);press(13);press('H');
 holdView(12);key['W']=1;playClip(33);key['W']=0;playClip(5);
 assert(canDrive());
 press('I');assert(inspectCar==1);
 for(int i=0;i<4;i++){
  if(i)press('V');
  assert(inspectView==i);
  holdView(i==2?24:i==3?46:34);
 }
 press('I');press('F');assert(g.drive);
 press(117);press('V');key[40]=1;playClip(2);key[40]=0;playClip(6);
 key['W']=1;
 for(int i=0;i<55;i++){
  key['D']=i>=7&&i<10;key['A']=i>=12&&i<15;
  playClip(1);
 }
 assert(g.drive&&g.auto3.y>10&&g.auto3.vel>7);
 fprintf(stderr,"PASS %d frames, final Y %.1f, speed %.1f km/h\n",captureFrames,g.auto3.y,g.auto3.vel*3.6f);
}
