static void realDrive(void){
 press(13);
 assert(move('S',-33.8f));assert(move('D',4.72f));assert(move('S',-39.1f));assert(canDrive());
 press('F');assert(g.drive&&g.auto3.type==5&&valid(&g));steps(13);screenshot("departure.ppm");press('M');screenshot("newmap.ppm");press('M');press(117);key['W']=1;
 for(int i=0;i<2050&&g.auto3.y> -98;i++){
  float y=g.auto3.y,offset=g.auto3.x-coast(y);
  float angle=PI+(float)atan2(.011f*maxf(.0f,-y-45.65f)+.162f*(offset-1.64f),1.f);
  float a=turn(g.auto3.a,angle,4)-g.auto3.a;
  key['A']=a<-.01f;key['D']=a>.01f;steps(1);assert(valid(&g));
  if(i==140)screenshot("onroad.ppm");
  if(i==220||i==410)press('V');
  if(i==288)screenshot("atwheel.ppm");
 }
 key['W']=key['D']=key['A']=0;key[32]=1;steps(79);key[32]=0;
 assert(g.auto3.y< -97&&ab(g.auto3.vel)<.15f&&valid(&g));press('F');assert(!g.drive);
 puts("PASS coast drive and exit with gameplay captures");
}
static void daylight(void){
 press(13);hideHUD=1;g.view=1;viewBlend=1;g.weather=1;g.time=10.72f;g.wet=0;
 climate(.1,-1,0);g.pitch=-.061f;g.yaw=PI+.019f;g.fov=72;
 player()->x=-.42f;player()->y=-47.25f;ground=0;steps(46);screenshot("passing.ppm");
 // Standard pedestrian eye height, approaching traffic, no image compositing.
 g.time=10.91f;g.yaw=PI-.225f;g.pitch=-.088f;g.fov=75;
 player()->x=-3.07f;player()->y=-51.07f;
 shore[1].path=50.48f;seasidePlace(&shore[1]);
 shore[2].path=93.86f;seasidePlace(&shore[2]);shore[0].path=17;seasidePlace(&shore[0]);
 screenshot("nearby.ppm");
 g.yaw=PI-.346f;g.pitch=-.166f;
 for(int i=0;i<35;i++){steps(1);}
 screenshot("passingCar.ppm");
}
