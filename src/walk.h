static int mode=1;
static int move(int k,float end){
 Person*p=player();int ax=(k=='A'||k=='D');int sign=k=='A'||k=='S'?-1:1;
 int count=0;key[k]=1;
 while(count<3000&&sign*(end-(ax?p->x:p->y))>.26f){steps(1);count++;}
 key[k]=0;steps(50);
 if(mode)printf("%c %.2f sec -> (%.2f,%.2f) stage=%d t=%.2f near=%d\n",k,.01f*count,p->x,p->y,g.stage,clockT,targetNear());
 return count<3000;
}
static int interact(int number){
 if(!targetNear())return 0;
 for(int i=0;i<4;i++){press('E');steps(30);}
 return g.stage==number;
}
static int streetWalk(int delay){
 steps(delay);
 if(!move('W',0)||!move('A',-10)||!interact(1))return 0;
 if(!move('D',-3.60f)||!move('W',26.27f)||!move('A',-10)||!interact(2))return 0;
 if(!move('D',10)||!interact(3))return 0;
 if(!move('A',3.38f)||!move('W',31)||!interact(4))return 0;
 if(mode)printf("Success, wait ticks=%d. money=%d,%d,%d. %s\n",delay,g.p[0].money,g.p[1].money,g.p[2].money,tasks[g.stage]);
 return 1;
}

static int routewalk(int delay){
 fresh();climate(0,-1,0);citizens(0);press(13);
 return streetWalk(delay);
}
static void landAndWork(int index,int cheap,int answer){
 int trustBefore=g.trust;assert(valid(&g)&&g.flight>0);
 if(!cheap)press('E');else steps(2150);
 assert(!g.flight&&g.zone==ARRIVALS);
 assert(move('W',-1.55f));assert(interact(10));
 assert(move('D',7.69f));assert(move('W',18.84f));assert(move('A',.36f));assert(interact(11));
 assert(g.zone==ROOM);
 assert(move(cheap?'A':'D',cheap?-2.37f:2.37f));assert(move('W',5.25f));
 assert(move(cheap?'A':'D',cheap?-4.55f:4.55f));assert(interact(12));
 assert(g.rent==(cheap?350:580));assert(player()->money==750-g.rent);
 assert(move(cheap?'D':'A',cheap?-2.4f:2.4f));assert(move('S',-1.62f));assert(move(cheap?'D':'A',0));
 if(answer)assert(interact(13));else{assert(targetNear());press('G');for(int i=0;i<3;i++)press('E');}
 press('J');assert(g.zone==ROOM);assert(g.stage==13&&g.trust==trustBefore+(answer?1:-1)&&valid(&g));
 assert(move('S',-7.36f));assert(interact(14));assert(g.zone==WORK);
 assert(move('W',4.92f));assert(interact(15));assert(move('S',.11f));assert(move('A',-4.11f));assert(interact(16));
 assert(move('D',4.05f));assert(interact(17));assert(move('A',0));assert(move('W',5));assert(targetNear());
 press('E');assert(decision);press(27);assert(!decision);press('E');press('0'+solutions[index]);
 assert(g.stage==18&&g.success&&g.bonus==450&&player()->money==1200-g.rent&&valid(&g));
 }
static void followFriend(int i,int answer){
 assert(g.stage==18&&g.wages[i]==0);
 int n=completed();
 press('1'+g.index);assert(g.stage==18&&completed()==n);
 press('1'+i);assert(g.index==i&&g.stage==9&&g.flight>0);
 landAndWork(i,i!=1,answer);assert(completed()==n+1);
}
static void (*sceneShot)(const char*);
static void followPath(void){
 Person *p=player();
 key['W']=1;
 for(int i=0;i<850&&!targetNear();i++){
  guide();assert(navPlan.ok);
  Waypoint a=lookAhead(.84f);
  float wanted=(float)atan2(a.x-p->x,a.y-p->y);
  viewTurn=turn(g.yaw,wanted,PI)-g.yaw;
  steps(6);
 }
 key['W']=0;viewTurn=0;steps(44);
 if(!targetNear())fprintf(stderr,"missed part %d at %.3f %.3f goal %.2f %.2f next %.2f %.2f\n",g.last.part,p->x,p->y,navPlan.x,navPlan.y,lookAhead(.84f).x,lookAhead(.84f).y);
 assert(targetNear()&&valid(&g));
}
static void visitMani(void){
 assert(g.stage==18&&completed()==3&&g.zone==WORK);
 press('J');assert(g.zone==STREET&&g.stage==19&&valid(&g));
 steps(260);
 if(sceneShot){press(113);sceneShot("journal.ppm");press(113);press('M');sceneShot("storyMap.ppm");press('M');}
 assert(g.last.part==1);followPath();press('E');assert(talk==21);
 steps(90);if(sceneShot)sceneShot("ledger.ppm");
 press('E');if(sceneShot){steps(84);sceneShot("account.ppm");}
 press('E');press('E');assert(talk==-1&&g.last.part==2&&valid(&g));
 float budget=g.last.remaining;
 press(113);steps(30);assert(g.last.remaining==budget);press(27);
 if(g.photoLost)steps(4300);
 followPath();press('E');assert(talk==22);
 assert(g.last.late==(g.last.remaining<=0));
 press('E');press('E');assert(choosingGift());press('E');assert(choosingGift());
 steps(98);if(sceneShot)sceneShot("pressChoice.ppm");
 press(g.index?'2':'1');assert(g.last.part==3&&g.last.dedication==(g.index?2:1)&&valid(&g));
 followPath();press('E');assert(talk==19);
 if(sceneShot){steps(97);sceneShot("reunionFinal.ppm");steps(179);sceneShot("maniClose.ppm");}
}
static __attribute__((unused)) void allStops(int index,int cheap,int answer,int slow){
 assert(routewalk(0));assert(valid(&g));assert(g.stage==4);
 press('P');assert(phone);press('P');
 if(slow)steps(2500);
 assert(move('D',3.84f));assert(move('W',33.85f));assert(move('A',-4.46f));
 assert(move('W',33.85f));
 press(32);assert(player()->climb>0);steps(78);
 assert(interact(5));assert(g.zone==DEPARTURES&&g.photoLost==slow&&valid(&g));
 assert(move('A',-5.49f));assert(move('W',-10.44f));assert(interact(6));
 assert(move('D',0));assert(move('W',-3.24f));assert(interact(7));
 assert(move('W',13.72f));assert(interact(8));
 if(index)press('1'+index);
 assert(g.index==index);assert(valid(&g));
 if(index){while(ab(g.yaw)>.02f){key[g.yaw<0?39:37]=1;steps(1);key[39]=key[37]=0;}}
 assert(move('W',17));assert(move('D',3.79f));assert(move('W',19.37f));assert(interact(9));
 landAndWork(index,cheap,answer);
 press('J');assert(g.zone==STREET&&g.stage==18&&valid(&g));
 printf("PASS no teleport inputs, %s landing, Rs %d room, call %s, photo %s, street revisit\n",cities[index],g.rent,answer?"answered":"missed",slow?"damaged":"rescued");
}
