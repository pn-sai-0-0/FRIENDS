/* Dynamic traffic is not stored on disk. Rejoin the existing driving lanes
   around the player's saved position, preserving the order of each queue. */
static int spaceAlong(Car a,Car b){
 float dx=b.x-a.x,dy=b.y-a.y;
 float xx=ab(cs(a.a-b.a)),xy=ab(sn(a.a-b.a));
 float side=ab(dx*cs(a.a)-dy*sn(a.a)),ahead=ab(dx*sn(a.a)+dy*cs(a.a));
 return side>halfWid[a.type]+xx*halfWid[b.type]+xy*halfLen[b.type]+.088f||
  ahead>halfLen[a.type]+xx*halfLen[b.type]+xy*halfWid[b.type]+.41f;
}
static int trafficSpace(Car c){
 for(int j=0;j<3;j++){
  if(carAt(g.p[j].x,g.p[j].y,&c,.39f))return 0;
  Car p=*streetCar(8+j);
  if(!spaceAlong(c,p)&&!spaceAlong(p,c))return 0;
 }
 return 1;
}
static inline void rejoinStreet(void){
 if(g.zone)return;
 promenadeCrowd(0,1);
 for(int j=0;j<12;j++){
  Person*q=walkers+j;
  for(int t=0;t<12;t++){
   int blocked=inRect(q->x,q->y,.17f,.204f);
   for(int n=0;n<3;n++)if(dist(g.p+n,q->x,q->y)<.74f)blocked=1;
   if(!blocked)break;
   q->y+=q->y<0?.75f:-.75f;
  }
 }
 for(int m=0;m<2;m++){
  Car* queue=m?shore:traffic;
  int count=m?3:8;
  float loop=m?2*HALFSEA:TRACK;
  for(int j=0;j<count;j++){
   Car* c=queue+j;float start=c->path;
   float next=wrap(queue[(j+1)%count].path-start,loop)-5.55f;
   float prev=wrap(start-queue[(j+count-1)%count].path,loop)-5.55f;
   for(int k=0;k<200;k++){
    float delta=(k%2?-1:1)*((k+1)/2)*.32f;
    if(delta>next||-delta>prev)continue;
    Car candidate=*c;candidate.path=wrap(start+delta,loop);
    if(m)seasidePlace(&candidate);else route(&candidate);
    if(trafficSpace(candidate)){*c=candidate;break;}
   }
  }
 }
}
