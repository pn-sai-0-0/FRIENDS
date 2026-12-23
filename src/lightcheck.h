static void showroom(void){
 fresh();press(13);clockT=12.26f;hideHUD=1;
 g.weather=1;g.wet=0;g.time=10.3f;climate(.1f,-1,0);
 g.view=1;viewBlend=1;
 player()->x=-3.69f;player()->y=-53.3f;ground=0;
 g.yaw=PI-.34f;g.pitch=-.171f;g.fov=71;
 shore[1].path=47.f;seasidePlace(&shore[1]);
 screenshot("southApproach.ppm");
 player()->x=-3.34f;player()->y=-55.57f;g.pitch=-.202f;g.yaw=PI-.226f;g.fov=62;
 screenshot("headlamps.ppm");
 player()->x=-1.f;player()->y=-56.52f;g.pitch=.42f;g.yaw=-1.36f;g.fov=85;
 screenshot("stoneDay.ppm");
 g.time=18.42f;climate(.18f,-1,0);
 screenshot("stoneNight.ppm");
}
static void screensTest(void){
 int sizes[][2]={{1280,720},{1366,768},{1600,900},{1920,1080},{2560,1440},{3840,2160},{3440,1440},{1920,1200},{1280,1024},{1024,600}};
 for(int i=0;i<COUNT(sizes);i++){
  int w=sizes[i][0],h=sizes[i][1];applyScreen(w,h);
  assert(ab(scrH*16-scrW*9)<16);
  assert(screenX>=0&&screenY>=0&&w-2*screenX-scrW<=1&&h-2*screenY-scrH<=1);
  if(i<=5&&i!=1)assert(w==scrW&&h==scrH);
 }
 sun=norm3(xyz(.53f,.585f,1.f));
 for(int i=0;i<160;i++){
  V p=xyz(-1.3f,.019f*i,1.2f);
  M near=sunMatrix(p,8,2048);V v=point(near,p);
  assert(ab(v.x)<.00051f&&ab(v.y)<.00051f);
  for(int k=12;k<14;k++)assert(ab(near.v[k]*1024.f-floor(near.v[k]*1024.f+.5f))<.001f);
 }
 applyScreen(1280,720);
 puts("PASS ten aspect and resolution layouts, 160 subpixel near-shadow camera positions");
}
/* Exercise real render targets, including letterbox regions, rather than
   relying on layout arithmetic alone. Never emit a frame from this test. */
static void checkOutputs(void){
 press(13);g.weather=1;g.time=10.9f;g.wet=.15f;climate(.1f,-1,0);
 g.view=1;viewBlend=1;player()->x=-3.07f;player()->y=-51.07f;ground=0;
 g.yaw=PI-.225f;g.pitch=-.088f;g.fov=75;
 int layout[][3]={{1920,1200,1},{3840,2160,0},{1280,720,1}};
 for(int j=0;j<3;j++){
  int *v=layout[j];applyScreen(v[0],v[1]);superSample=v[2];
  render(.01f);hud();
  Target *frame=superSample?&highT:&mainT;
  assert(frame->w==(superSample+1)*scrW&&frame->h==(superSample+1)*scrH);
  assert(GetError()==0);
  ReadPixels(0,0,v[0],v[1],6408,5121,captureBuffer);assert(GetError()==0);
  int lo=766,hi=-1;
  for(int y=0;y<v[1];y+=7)for(int x=0;x<v[0];x+=7){
   B*z=captureBuffer+4*(y*v[0]+x);int c=z[0]+z[1]+z[2];
   if(y<screenY||y>=screenY+scrH){assert(c==0);continue;}
   if(c<lo)lo=c;
   if(c>hi)hi=c;
  }
  assert(hi-lo>320);
  printf("PASS pixel readback %dx%d, viewport %dx%d, scene %dx%d, range %d to %d\n",v[0],v[1],scrW,scrH,frame->w,frame->h,lo,hi);fflush(stdout);
 }
}
