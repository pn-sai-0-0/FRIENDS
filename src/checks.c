static void steps(int n){for(int i=0;i<n;i++)tick(.01f);}
static void reset(void){memset(key,0,sizeof(key));fresh();pauseGame=0;talk=-1;clockT=0;silence=0;storm=0;ground=0;memset(memory,0,sizeof(memory));memset(gaze,0,sizeof(gaze));citizens(0);}
static void simtest(void){
 reset();Person*p=player();
 g.wet=1;p->x=5;p->y=-18;footContact(p,1);assert(p->mud==0);p->x=6.9f;footContact(p,1);assert(p->stains[1]>0&&p->stains[3]==0&&p->stains[6]==0&&p->stains[0]==0);clearStains(p);reset();p=player();
 key['W']=1;steps(70);assert(p->speed>1.9&&p->swing>.9&&p->y> -9);
 key['W']=0;key[39]=1;float old=p->a;steps(100);assert(ab(p->a-old)<.01f);assert(ab(g.yaw-old)>1.5f);
 key[39]=0;g.yaw=0;p->a=0;key['S']=1;steps(100);assert(cs(p->a)<-.95f);
 key['S']=0;steps(40);press('B');g.yaw=0;p->a=0;key['S']=1;steps(70);assert(cs(p->a)>.95f);press('B');key['S']=0;
 reset();p=player();g.weather=2;storm=1;p->mud=.8f;p->x=0;p->y=-10;climate(.2f,-1,0);assert(p->mud<.4f&&p->soaked>.5f);
 p->x=-10;p->y=0;p->mud=.8f;climate(.2f,-1,0);assert(p->mud>.79f);
 puts("PASS independent orbit, turn-to-walk, backpedal mode, outdoor rain cleaning and indoor shelter");
 press('M');float ft=g.time;steps(25);assert(mapOpen&&g.time==ft);press('M');assert(!mapOpen);
 puts("PASS Full map pause");
 puts("PASS Acceleration, walk swing, gradual 180-degree reversal");
 reset();
 for(int k=0;k<14;k++){
  int side=k>=7?1:-1;float y=(k%7)*9-27;
  for(int j=0;j<=95;j++){
   float x=side*(5.75f+.061f*j);
   assert(!inRect(x,y,.17f,.273f));
  }
  assert(shop(side*9.8f,y)==k);
  assert(inRect(side*7.6f,y+2.5f,.177f,.25f));
 }
 puts("PASS Centre path into 14 rooms and collision at each window");
 for(int j=0;j<4;j++){
  goal(&p->x,&p->y);assert(targetNear());use();assert(talk==j);
  for(int i=0;i<3;i++)use();
  assert(g.stage==j+1);for(int i=0;i<3;i++)assert(g.p[i].money==(j>=2?750:2250));
 }
 assert(valid(&g));Save broken=g;broken.index=8;assert(!valid(&broken));
 puts("PASS 4 mission beats, one-time ticket deductions, save validation");
 reset();float a=traffic[1].path,b=walkers[1].y;steps(100);assert(traffic[1].path>a+1&&walkers[1].y>b+.6f);
 steps(4400);
 for(int i=0;i<8;i++)printf("Car %d: %.2f m, %.2f m/s\n",i,traffic[i].path,traffic[i].vel);
 for(int i=0;i<8;i++)assert(traffic[i].vel>.8f);
 for(int i=0;i<12;i++)assert(ab(walkers[i].y)<32);
 puts("PASS 45 s of autonomous walking and two-way traffic");
 reset();p->x=-2;p->y=-6.1f;vehicle();assert(g.drive);key['W']=1;steps(74);key['W']=0;steps(130);
 assert(g.auto3.y> -5.5f&&ab(g.auto3.vel)<.5f);vehicle();assert(!g.drive);
 puts("PASS Get into auto, drive, decelerate and exit");
 reset();Person*q=&walkers[1];q->x=-5.79f;q->y=0;p->x=-5.79f;p->y=.55f;g.yaw=PI;p->a=PI;key['W']=1;steps(4);assert(reactions[1]==1);steps(60);assert(reactions[1]==1);
 reset();q->x=-5.79f;q->y=0;p->x=-5.79f;p->y=-1.12f;g.yaw=0;steps(198);assert(speaker==1&&memory[1]>0);
 puts("PASS Bump, repeat suppression and sustained stare");
 reset();g.weather=2;g.p[1].x=1.5f;g.p[1].coat=1;later(7,0);
 assert(p->stress>60&&p->health<100&&g.p[1].health==100);
 p->x=-10;p->y=-9;use();assert(p->rx);p->y=9;use();assert(!p->rx&&p->health==100);
 p->x=10;p->y=0;use();assert(p->clean==100);
 p->x=0;p->y=-10;press('V');steps(60);assert(viewBlend>.97f);
 puts("PASS Raincoat, exposure, clinic, pharmacy, lodge, view transition");
 reset();Car car0={0};car0.x=-1.55f;car0.vel=5;p->x=-4.35f;p->y=0;
 g.wet=0;spray(0,&car0,.01f);assert(!p->soaked&&!p->mud);
 g.wet=1;spray(0,&car0,.01f);assert(p->soaked>.6f&&p->mud==0&&p->clean<96);
 car0.x=-3.25f;car0.y=-14; p->x=-5.4f;p->y=-14; spray(1,&car0,.01f);assert(p->mud>0&&p->stains[6]==0);assert((p->stains[0]>0)!=(p->stains[1]>0));
 walkers[0].x=-5;walkers[0].y=-14;silence=-1;spray(8,&car0,.01f);
 assert(complaints>0&&walkers[0].mud>0);
 later(8,1);assert(p->mud==0&&p->soaked==0&&p->clean==100);
 puts("PASS wet road splashes on player and NPC, dry road suppression, lodge cleanup");
}
