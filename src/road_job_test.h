static void rideStart(int shots){
 fresh();climate(0,-1,0);citizens(0);press(13);
 press('P');press('J');assert(jobCard&&phone);
 if(shots)screenshot("brief.ppm");
 press('E');assert(g.press.step==PICKUP&&!phone&&valid(&g));
 mode=0;
 assert(move('S',-33.8f));assert(move('D',4.72f));assert(move('S',-39.1f));assert(canDrive());
 press('F');assert(inRoadster()&&parkedForJob());
 press('E');assert(g.press.step==IN_CAR&&valid(&g));steps(67);
 press('F');assert(g.drive);
 if(shots)screenshot("fareStart.ppm");
}
static int quietTrip;
static void rideSouth(void){
 key['W']=1;
 for(int i=0;i<2900&&g.auto3.y> -89.65f;i++){
  float y=g.auto3.y,offset=g.auto3.x-coast(y);
  float desired=PI+(float)atan2(.011f*maxf(.0f,-y-45.65f)+.162f*(offset-1.71f),1.f);
  float delta=turn(g.auto3.a,desired,4)-g.auto3.a;
  key['A']=delta<-.012f;key['D']=delta>.012f;steps(1);
 }
 key['W']=key['D']=key['A']=0;key[32]=1;steps(70);key[32]=0;
 if(!quietTrip)printf("arrival %.3f %.3f across %.3f left %.2f\n",g.auto3.x,g.auto3.y,g.auto3.x-coast(g.auto3.y),g.press.seconds);
 fflush(stdout);
 if(!parkedForJob()){for(int kk=0;kk<3;kk++)fprintf(stderr,"traffic %d  x%.3f y%.3f  angle %.3f vel %.3f path %.2f gap %.3f\n",kk,shore[kk].x,shore[kk].y,shore[kk].a,shore[kk].vel,shore[kk].path,dist(player(),shore[kk].x,shore[kk].y));}
 assert(parkedForJob()&&valid(&g));
 press('E');steps(58);
 assert(g.press.step==AT_SEA&&valid(&g));press('F');assert(!g.drive);
}
static void aimMotion(float a,float b){
 for(int i=0;i<60;i++){
  float da=turn(g.yaw,a,4)-g.yaw;
  viewTurn=.39f*da;viewLift=.39f*(b-g.pitch);steps(1);
 }
}
static void findSubject(int shots){
 Person*p=player();
 press('E');assert(viewfinder);press('E');assert(!exposePrint);
 press(27);assert(!viewfinder);
 aimMotion(0,-.081f);
 if(!quietTrip)printf("exit %.3f %.3f\n",p->x,p->y);
 int n=0;
 while((ab(p->y+90.2f)>.15f||ab(p->x-(portraitX()-2.665f))>.15f)&&n++<950){
  float u=portraitX()-2.665f-p->x,v=-90.2f-p->y;
  key['W']=v>.10f;key['S']=v<-.1f;key['D']=u>.1f;key['A']=u<-.1f;steps(1);
 }
 key['W']=key['A']=key['S']=key['D']=0;steps(50);
 if(!quietTrip)printf("framing %.3f %.3f across %.3f (%d steps)\n",p->x,p->y,p->x-coast(p->y),n);
 fflush(stdout);
 if(shots)screenshot("beforeCamera.ppm");
 aimMotion((float)atan2(portraitX()-p->x,-90.2f-p->y),-.123f);
 press('E');assert(viewfinder&&jobAim()==1);
 steps(78);assert(jobAim()==1&&guestPose>.99f);
 if(shots)screenshot("framing.ppm");
 press(32);steps(86);assert(guestWave>.99f&&jobAim()==1&&!player()->vz);
 if(shots)screenshot("wave.ppm");
 press('E');assert(exposePrint);
 if(shots)screenshot("shutter.ppm");else finishPrint(938);
 assert(g.press.step==SIGNED&&!exposePrint&&!viewfinder&&valid(&g));
 assert(nearGuest()&&!clear(portraitX(),-90.2f,p));
 int pay=player()->money;press('E');assert(player()->money==pay&&guestThanks>0&&!viewfinder);
}
static void checkJob(int shots){
 rideStart(shots);
 int money=player()->money;
 Save a=g;fresh();g=a;rejoinStreet();assert(valid(&g));ground=0;
 rideSouth();assert(g.press.onTime);findSubject(shots);
 int payout=money+240;
 assert(player()->money==payout&&g.stage==0);
 finishPrint(1);assert(player()->money==payout);
 press('P');press('J');assert(jobCard&&phone);
 if(shots){
  assert(g.press.proof&&g.press.proof==proofSum());
  screenshot("pressGallery.ppm");
  return;
 }
 press('E');assert(g.press.step==SIGNED&&player()->money==payout);
 rideStart(0);steps(2500);assert(g.press.seconds==0);
 rideSouth();assert(!g.press.onTime);findSubject(0);assert(player()->money==money+160);
 rideStart(0);press('P');press('J');press('G');assert(g.drive&&!runningJob()&&g.stage==0&&player()->money==money&&valid(&g));
 quietTrip=1;
 rideStart(0);
 Save trigger=g;
 Car lineup[3];memcpy(lineup,shore,sizeof lineup);
 for(int i=0;i<56;i++){
  fresh();g=trigger;memcpy(shore,lineup,sizeof lineup);mode=0;ground=0;
  steps(49*i);rideSouth();findSubject(0);
  assert(player()->money==money+(g.press.onTime?240:160));
 }
 quietTrip=0;
 puts("PASS 56 departure timings through the coastal bend, brake, drop off and take portrait");
 puts("PASS press job with movement and driving inputs, resumed fare, two payments, early shutter and no repeated award, cancellation");
}
