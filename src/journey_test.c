#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "sim.c"
static void sound(int k){(void)k;}
static Save disk;
static void saveGame(void){disk=g;}
static void steps(int n){for(int i=0;i<n;i++)tick(.01f);}
#include "walk.h"
static void startTest(void){
 memset(key,0,sizeof key);fresh();climate(0,-1,0);citizens(0);press(13);
}
static void oldTraps(void){
 for(int i=0;i<2;i++){
  startTest();player()->x=0;player()->z=ground=0;if(i)steps(190);
  int side=i?'A':'D';
  key[16]=key[side]=1;steps(600);key[16]=key[side]=0;
  Person*p=player();float x=p->x,y=p->y,maxD=0;
  for(int j=0;j<4;j++){
   int k="WASD"[j];key[k]=1;steps(200);key[k]=0;maxD=maxf(maxD,dist(p,x,y));
  }
  steps(800);assert(maxD>.75f&&dist(p,x,y)>.3f);
  printf("PASS V0.4 %s overlap sequence, max movement %.2f m, final displacement %.2f m\n",i?"traffic":"walker",maxD,dist(p,x,y));
 }
}
static void transport(void){
 Person*p;
 for(int lane=0;lane<2;lane++){
  startTest();p=player();
  if(lane==0){p->x=0;p->z=ground=0;}
  float initial=support(p->x,p->y);assert(initial==(lane?.137f:0));
  press(32);steps(36);assert(p->z-initial>.60f&&p->z-initial<.72f);
  steps(57);assert(p->z==initial&&p->vz==0);
 }
 puts("PASS jump apex, gravity and landing at road level and on raised pavement");
 startTest();p=player();p->x=4.74f;p->y=8.25f;
 press('F');assert(g.drive&&g.auto3.type==2);key['W']=1;steps(75);key['W']=0;key[32]=1;steps(66);key[32]=0;assert(g.auto3.y<7&&ab(g.auto3.vel)<.06f);press('F');assert(!g.drive);assert(valid(&g));
 puts("PASS hatchback entry, travel, braking, exit and save fields");
 startTest();p=player();p->x=-4.6f;p->y=-6.2f;
 g.wet=1;g.weather=2;g.p[1].x=-5.52f;g.p[1].y=-14;
 press('F');assert(g.drive);key['S']=1;
 int found=0;
 for(int j=0;j<310;j++){
  steps(1);
  if(g.p[1].mud>.15f){found=1;break;}
 }
 key['S']=0;
 assert(found&&ab(g.auto3.x)<3.42f&&g.p[1].stains[6]==0);
 assert((g.p[1].stains[0]>.1f)!=(g.p[1].stains[1]>.1f));
 printf("PASS reachable dirty spray by reversing auto with S, x=%.2f y=%.2f. Only struck side muddy.\n",g.auto3.x,g.auto3.y);
 startTest();p=player();p->x=6.67f;p->y=-18;g.wet=1;p->gait=0;
 footContact(p,.12f);assert(p->stains[1]>0&&p->stains[0]==0&&p->stains[3]==0);
 float right=p->stains[1];p->gait=1;footContact(p,.12f);
 assert(p->stains[0]==0&&p->stains[1]==right);
 p->coat=1;stain(p,6,right);g.weather=2;storm=1;climate(.11f,-1,0);
 assert(p->stains[1]==0&&p->stains[6]>right*.9f);
 puts("PASS slow single shoe contact at soil edge, rain rinsing and covered torso");
}
static void tableTest(void){
 int rents=0,purchases=0;
 for(int t=0;t<36;t++){
  startTest();press('O');Board*b=&g.board;b->seed=1+t*142;
  assert(boardOpen);
  for(int j=0;j<36;j++){
   int who=b->turn%3;int was[3];memcpy(was,b->cash,sizeof was);
   press('E');int owner=b->owner[b->at[who]]-1;
   if(b->rent){
    assert(owner>=0&&owner!=who&&b->cash[owner]==was[owner]+b->rent&&b->cash[who]==was[who]+b->bonus-b->rent);rents++;
   }
   assert(disk.board.decision>0&&valid(&disk));Save saved=disk;
   press('O');g=saved;press('O');assert(memcmp(b,&saved.board,sizeof(Board))==0);
   if(b->decision==2&&j%4!=1){purchases++;press('Y');assert(b->owner[b->at[who]]==who+1);}
   else press('N');
   assert(b->turn==j+1&&valid(&g));
  }
  assert(champion()>=0&&champion()<3);press('N');assert(!g.board.turn);press('O');
 }
 assert(rents>0&&purchases>0);
 printf("PASS 36 full board sessions, %d purchases, %d rent transfers, midturn state restore, no duplicate debit\n",purchases,rents);
}
int main(){
 setbuf(stdout,NULL);mode=0;
 for(int i=0;i<3;i++){
  allStops(i,i!=1,i!=2,i==1);
  press('O');press('E');press('O');Board pending=g.board;
  followFriend((i+1)%3,i!=2);
  assert(valid(&disk));Save restored=disk;fresh();g=restored;
  followFriend((i+2)%3,i==0);
  assert(g.trust==(i==2?-3:3-i*2)&&g.wages[0]==450&&g.wages[1]==450&&g.wages[2]==450);
  assert(g.p[0].money==850&&g.p[1].money==620&&g.p[2].money==850);
  assert(!memcmp(&pending,&g.board,sizeof pending));
  visitMani();assert(strstr(dialogue(19,0),i==1?"ink":"wall"));
  press('E');assert(strstr(dialogue(19,1),i==0?"every":i==1?"seat":"missed"));
  press('E');press('E');assert(valid(&disk)&&g.stage==20&&!hasTarget());
  press('1');press('2');assert(g.index==1&&g.stage==20);
  puts("PASS linked campaign, alternate route after street revisit, save reload, board retained, three paychecks and reunion");
  for(int t=0;t<17;t++)for(int l=0;l<3;l++)assert(dialogue(t,l)&&strlen(dialogue(t,l))>2&&strlen(dialogue(t,l))<100);
 }
 puts("PASS all three employment scenarios, case notes, decisions, pay and dialogue lookup");
 startTest();g.zone=WORK;g.stage=17;decision=1;int prior=player()->money;
 press('1');assert(g.stage==18&&!g.success&&player()->money==prior+200);
 press('1');assert(player()->money==prior+200);
 puts("PASS alternate work outcome cannot pay twice");
 oldTraps();transport();tableTest();
 for(int i=0;i<3;i++){
  memset(key,0,sizeof key);clockT=0;
  allStops(i,i!=1,1,0);followFriend((i+2)%3,0);followFriend((i+1)%3,1);
  visitMani();press('E');press('E');press('E');assert(g.stage==20&&valid(&g));
 }
 puts("PASS all six orders of the three friends reach the reunion");
 for(int i=0;i<72;i++){
  memset(key,0,sizeof key);clockT=0;assert(routewalk(i*30));assert(g.stage==4);
 }
 puts("PASS 72 start timings from pavement to seafront, including shop exits and traffic crossings");
 return 0;
}
