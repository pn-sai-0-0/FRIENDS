/* Match the reported angle on the road outside Fruit Market. freeze a pair
   of vehicles for repeatable renders, then use the in-game cameras. */
static void compareRides(int full){
 press(13); clockT=8.8f;g.weather=2;g.time=17.85f;climate(.1,-1,0);
 traffic[1]=(Car){-1.55f,18,0,0,0,0,3};
 for(int j=0;j<8;j++)if(j!=1&&ab(traffic[j].y-18)<5)traffic[j].y=-24;
 press('I');assert(inspectCar==1);press(117);
 screenshot("side.ppm");
 g.time=13;g.weather=1;climate(.10,-1,0);
 screenshot("clear.ppm");press('V');screenshot("front.ppm");press('V');screenshot("wheel.ppm");
 press('V');screenshot("cut.ppm");
 inspectCar=3;inspectView=0;Car old=traffic[3];
 traffic[3]=traffic[1];traffic[3].type=5;
 screenshot("tourer.ppm");traffic[3]=old;inspectCar=1;inspectView=3;
 if(full){
  press('V');
  for(int i=0;i<8;i++){
   if(i!=1){
    Car src=traffic[i];traffic[i]=traffic[1];traffic[i].type=src.type;
    Car suv=traffic[1];traffic[1].y=-22;inspectCar=i;
    char name[44];sprintf(name,"ride%d.ppm",i);screenshot(name);
    inspectView=3;sprintf(name,"inside%d.ppm",i);screenshot(name);
    inspectView=0;traffic[1]=suv;traffic[i]=src;
   }
  }
  inspectCar=1;press('I');fresh();climate(.01,-1,0);citizens(0);press(13);
  screenshot("district.ppm");press(117);g.pitch=.16;g.time=13;climate(.1,-1,0);
  screenshot("morning.ppm");
  fresh();citizens(0);climate(.01,-1,0);press(13);hideHUD=1;
  press('I');screenshot("inspect.ppm");press('I');
  player()->x=-4.6f;player()->y=-6.2f;press('F');assert(g.drive);
  press('V');steps(60);screenshot("autoCab.ppm");
  key['W']=1;steps(48);key['D']=1;steps(13);
  assert(g.auto3.vel>1.5f&&handTurn<-.22f);
  g.pitch=-.265f;screenshot("autoTurn.ppm");g.pitch=-.124f;
  key['W']=key['D']=0;key[32]=1;steps(80);key[32]=0;
  press('F');assert(!g.drive);
  player()->x=4.74f;player()->y=8.25f;press('F');assert(g.drive);steps(60);
  screenshot("hatchCab.ppm");press(119);screenshot("hatchNative.ppm");press(119);
 }
}

static void panorama(void){
 fresh();climate(.01,-1,0);citizens(0);press(13);
 hideHUD=1;g.time=12.4;g.pitch=.127;g.yaw=.193f;
 g.weather=1;g.wet=.14;climate(.1,-1,0);
 screenshot("streetDay.ppm");
 g.time=17.35f;g.wet=.8;g.pitch=.024f;climate(.1,-1,0);
 screenshot("streetGold.ppm");
 g.time=18.61f;g.weather=2;g.wet=1;g.pitch=.105f;g.yaw=-.12;
 climate(.1,-1,0);screenshot("streetRain.ppm");
 assert(routewalk(0));hideHUD=1;g.time=14.5f;g.pitch=.032;g.yaw=.247;climate(.1,-1,0);
 screenshot("sea.ppm");
}

/* Enter the street from the opening pavement using movement controls.
   For comparing light and reflections, keep the walking route fixed. */
static void crosswalk(void){
 press(13);press(117);
 assert(move('D',.04f));key['W']=1;steps(40);
 g.weather=1;g.time=13.24f;g.pitch=.102f;g.yaw=.137f;g.wet=.18f;climate(.08f,-1,0);
 screenshot("walkDay.ppm");
 g.time=17.26f;g.yaw=.051f;g.pitch=.005f;g.wet=.78f;climate(.08f,-1,0);
 screenshot("walkGold.ppm");
 steps(185);
 g.time=18.7f;g.weather=2;g.wet=1;g.pitch=.085f;g.yaw=-.17f;climate(.18f,-1,0);
 screenshot("walkRain.ppm");
 g.time=15.9f;g.weather=1;g.wet=.65f;g.pitch=.082f;g.yaw=-.256f;climate(.12f,-1,0);
 screenshot("walkMiddle.ppm");
}
