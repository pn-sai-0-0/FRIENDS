/* A voluntary phone assignment on the street. The game's main objective,
   board money and the press account use separate state. */
enum {OFFERED, PICKUP, IN_CAR, AT_SEA, SIGNED};
enum {PHOTO_W=960,PHOTO_H=540};
static B exposedPrint[PHOTO_W*PHOTO_H*3];
static int jobCard,viewfinder,exposePrint;
static float boardingCut,guestFacing,guestPose,guestWave,guestThanks;
static int waveRequest;
static void resetGuest(void){
 guestFacing=-PI/2;guestPose=guestWave=guestThanks=0;waveRequest=0;
}
static int runningJob(void){return g.press.step>=PICKUP&&g.press.step<=AT_SEA;}
static int jobAvailable(void){return !g.zone&&!g.begin.step&&(g.stage<4||g.stage==20);}
static float portraitX(void){return coast(-90.2f)+7.48f;}
static int pressSubject(float*x,float*y){
 if(g.press.step==PICKUP){*x=5.24f;*y=-39.9f;return 1;}
 if(g.press.step==AT_SEA||(g.press.step==SIGNED&&jobAvailable())){*x=portraitX();*y=-90.2f;return 1;}
 return 0;
}
static int nearGuest(void){
 return !g.drive&&g.press.step==SIGNED&&jobAvailable()&&dist(player(),portraitX(),-90.2f)<3.18f;
}
static void updateGuest(float dt){
 float x,y;
 if(!pressSubject(&x,&y))return;
 float range=dist(player(),x,y);
 float angle=(float)atan2(player()->x-x,player()->y-y);
 float target=range<5.8f||viewfinder?angle:g.press.step==PICKUP?-PI/2:PI/2-.35f;
 if(range>7.5f&&g.press.step==AT_SEA)target=-PI/2;
 guestFacing=turn(guestFacing,target,dt*3.38f);
 guestFacing=(float)atan2(sn(guestFacing),cs(guestFacing));
 guestThanks=maxf(0,guestThanks-dt);
 guestPose=mix(guestPose,viewfinder||guestThanks>0?1:0,1-(float)exp(-dt*9));
 guestWave=mix(guestWave,viewfinder&&waveRequest?1:0,1-(float)exp(-dt*7));
}
static Car* assignmentCar(void){
 for(int i=8;i<=10;i++)if(streetCar(i)->type==5)return streetCar(i);
 return &g.auto3;
}
static int inRoadster(void){return g.drive&&g.auto3.type==5;}
static void jobGoal(float*x,float*y){
 if(g.press.step==AT_SEA){pressSubject(x,y);return;}
 if(!inRoadster()){Car *car=assignmentCar();*x=car->x;*y=car->y;return;}
 *y=g.press.step==PICKUP?-39.f:-90.2f;
 *x=coast(*y)+(g.press.step==PICKUP?3.1f:2.25f);
}
static int parkedForJob(void){
 Car*c=&g.auto3;
 if(!inRoadster()||ab(c->vel)>.32f)return 0;
 float lane=c->x-coast(c->y);
 if(g.press.step==PICKUP)return lane>1.18f&&ab(c->y+39)<3.3f;
 return g.press.step==IN_CAR&&lane>1.16f&&ab(c->y+90.2f)<3.4f;
}
static const char *objective(void){
 if(g.stage==19&&g.last.part==1)return "Find Mani's book at The Book Club";
 if(g.stage==19&&g.last.part==2)return "Bring the ledger to Madras Press";
 if(g.stage==19&&g.last.part==3)return "Give Mani the book at his tea stall";
 if(g.stage==18)return completed()==3?"J    Reunite on Beach Road":"Choose another friend's flight";
 if(!runningJob())return tasks[g.stage];
 if(g.press.step==AT_SEA)return g.drive?"Stop and step out":"Photograph Meera by the sea";
 if(!inRoadster())return g.drive?"Switch to the blue roadster":"Get in the blue roadster";
 if(g.press.step==PICKUP)return parkedForJob()?"Pick up Meera":"Stop by the north sea wall";
 return parkedForJob()?"Let Meera out":"Drive to the south lookout";
}
static int jobAim(void){
 if(g.drive||g.press.step!=AT_SEA)return 0;
 Person*p=player();
 float dx=portraitX()-p->x,dy=-90.2f-p->y;
 float metres=length2(dx,dy);
 if(p->x-coast(p->y)<4.36f||ab(dy)>2.5f||dx<1.1f||metres<1.87f||metres>4.7f||p->climb>0||p->vz!=0)return 0;
 for(int i=1;i<16;i++)if(inRect(p->x+dx*i/16,p->y+dy*i/16,1.22f,.035f))return 0;
 for(int i=0;i<WALKERS;i++){
  Person*q=walkers+i;
  float u=((q->x-p->x)*dx+(q->y-p->y)*dy)/(metres*metres);
  if(u>.01f&&u<.99f&&length2(q->x-p->x-dx*u,q->y-p->y-dy*u)<.28f)return -1;
 }
 float cross=dx*cs(g.yaw)-dy*sn(g.yaw),forward=dx*sn(g.yaw)+dy*cs(g.yaw);
 float head=1.626f-(ground+heights[g.index]-.117f);
 float vertical=head*cs(g.pitch)-forward*sn(g.pitch);
 float z=forward*cs(g.pitch)+head*sn(g.pitch);
 if(z<1.f||ab(cross)>.23f*z||vertical>z*.22f||vertical<-.075f*z)return -1;
 return 1;
}
static void acceptJob(void){
 if(g.press.step==SIGNED||!jobAvailable())return;
 if(runningJob()){
  if(g.press.step==IN_CAR&&ab(g.auto3.vel)>.32f){notify("Stop the car before ending a ride.");return;}
  g.press=(PressJob){0};notify("Assignment closed. Your original route is back.");
 }else{
  resetGuest();g.press=(PressJob){PICKUP,g.index,0,0,0};
  notify("Meera: My camera's packed. Meet me by the blue roadster.");
 }
 pin=-1;jobCard=phone=0;dirty=1;saveGame();
}
static int pressStop(void){
 if(nearGuest()){
  guestThanks=2.2f;notify(g.press.onTime?"Meera: Appa will see this before he gets home. Thank you!":"Meera: I'll take this print home for Appa. Thank you!");
  return 1;
 }
 if(!runningJob())return 0;
 if(g.press.step==AT_SEA){
  if(g.drive)notify("Stop and press F to get out.");
  else if(player()->climb>0||player()->vz!=0)notify("Land before taking a picture.");
  else {waveRequest=0;viewfinder=1;noticeTime=0;viewTurn=viewLift=0;}
  return 1;
 }
 if(!g.drive)return 0;
 if(!parkedForJob()){notify("Pull up on the sea side of the road at the gold pin. Stop first.");return 1;}
 boardingCut=.49f;
 if(g.press.step==PICKUP){
  g.press.step=IN_CAR;g.press.seconds=24.f;g.press.owner=g.index;
  notify("Meera: That's my father's boat. Catch the light before it turns!");
 }else{
  resetGuest();g.press.step=AT_SEA;g.press.onTime=g.press.seconds>0;
  notify(g.press.onTime?"Meera: We made it! Take one of me with the harbour.":"Meera: The boat's passed. Let's still get one by the water.");
 }
 dirty=1;saveGame();return 1;
}
static void advanceJob(float dt){
 boardingCut=maxf(0,boardingCut-dt);updateGuest(dt);
 if(g.press.step!=IN_CAR)return;
 float old=g.press.seconds;
 g.press.seconds=maxf(0,g.press.seconds-dt);
 if(old>18&&g.press.seconds<=18)notify("Meera: He always took the pictures. I was never in one with him.");
 if(old>0&&g.press.seconds<=0)notify("Evening edition closed. Finish the portrait for the regular fee.");
}
static void finishPrint(U checksum){
 if(!exposePrint||g.press.step!=AT_SEA)return;
 exposePrint=viewfinder=0;
 guestThanks=2.8f;g.press.step=SIGNED;g.press.proof=checksum;
 int pay=g.press.onTime?240:160;
 g.p[g.press.owner].money+=pay;
 notify(g.press.onTime?"Madras Press paid Rs 240. Open P then J to see your photograph.":"Madras Press paid Rs 160. Open P then J to see your photograph.");
 dirty=1;saveGame();
}
static U proofSum(void){
 U a=1381;
 for(int j=0;j<(int)sizeof(exposedPrint);j++)a=a*33u+exposedPrint[j];
 return a?a:1;
}
