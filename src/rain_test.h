static void shelterTests(void){
 fresh();press(13);storm=1;
 for(int k=0;k<90;k++)rainResponse(.01f);
 assert(guardPose[0]>.99f);
 press('C');for(int k=0;k<62;k++)rainResponse(.01f);
 assert(guardPose[0]==0);press('C');
 for(int k=0;k<90;k++)rainResponse(.01f);
 assert(guardPose[0]>.99f);
 player()->x=-9.4f;player()->y=0;
 for(int k=0;k<62;k++)rainResponse(.01f);
 assert(guardPose[0]==0);
 player()->x=0;g.drive=1;
 for(int k=0;k<90;k++)rainResponse(.01f);
 assert(guardPose[0]==0);
 puts("PASS animated rain response, coat, indoor and driving exclusions");
 for(int i=0;i<3;i++){
  fresh();press(13);g.drive=1;g.auto3.type=((int[]){0,2,5})[i];g.weather=2;
  Person *p=player();p->x=0;p->y=-60;p->coat=0;p->stress=34.f;p->soaked=0;
  for(int j=0;j<7;j++){p->stains[j]=.93f;p->wetPart[j]=0;}
  climate(.138f,-1,0);
  for(int j=0;j<4;j++)assert(p->wetPart[j]==0&&p->stains[j]==.93f);
  if(i==2){
   assert(p->wetPart[6]>.38f&&p->wetPart[4]<p->wetPart[6]&&p->wetPart[4]>.07f);
   assert(p->stains[6]<p->stains[4]&&p->stains[4]<p->stains[0]);
   assert(p->stress>34&&p->soaked>0);
  }else assert(p->wetPart[6]==0&&p->stains[6]==.93f&&p->stress<34&&p->soaked==0);
  sweep(.2f);float slow=bladeHz;
  assert(stroke>0&&slow>.9f);
  press('Y');sweep(.07f);assert(bladeSetting==RAPID&&bladeHz>slow);
  press('Y');assert(bladeSetting==PARK);sweep(.01f);assert(stroke>.1f);
  for(int n=0;n<120;n++)sweep(.01f);
  assert(bladeHz==0&&stroke==0);
  press('Y');sweep(.12f);
  assert(bladeSetting==SENSE_RAIN&&stroke>0);
  storm=0;for(int n=0;n<120;n++)sweep(.01f);
  assert(bladeHz==0&&stroke==0);
 }
 puts("PASS 3 vehicle rain exposure, sheltered shoes, wet fabric, stress, automatic sweep, rapid mode, parking");
}
static void glassCapture(void){
 static const char *keys[]={"rainAuto","rainHatch","rainOpen"};
 for(int i=0;i<3;i++){
  fresh();press(13);hideHUD=1;g.weather=2;g.time=15.f;g.drive=g.view=1;viewBlend=1;
  // Use the unobstructed merge after the traffic turn. Keep the other two cars parked.
  Car *pick=streetCar(8+i),old=*pick;*pick=g.auto3;g.auto3=old;
  g.auto3.x=coast(-54)+1.54f;g.auto3.y=-54;g.auto3.a=PI+.089f;
  for(int n=0;n<14;n++)if(n!=8)assert(!carAt(g.auto3.x,g.auto3.y,streetCar(n),2.4f));
  g.yaw=g.auto3.a;g.pitch=.003f;player()->x=g.auto3.x;player()->y=g.auto3.y;
  climate(.4f,-1,0);
  for(int j=0;j<2;j++){
   char fn[80];sprintf(fn,"%s%d.ppm",keys[i],j);
   stroke=j?.354f:0;bladeHz=j?.95f:0;
   screenshot(fn);
  }
 }
}
