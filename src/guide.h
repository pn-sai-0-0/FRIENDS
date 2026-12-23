/* Reverse flood on a 35 cm grid. The moving crowd and traffic keep
   their own avoidance logic. Never offer a diagonal through a corner. */
enum { GW=162, GH=445, CELLS=GW*GH, PATH_MAX=960 };
typedef struct {float x,y;} Waypoint;
typedef struct {
 int active,ok,n,custom,close;
 float x,y,metres;
 Waypoint path[PATH_MAX];
} Navigation;
static Navigation navPlan;
static int towards[CELLS],queueGrid[CELLS];
static float terrain[CELLS];
static B allowed[CELLS];
static float gridX(int i){return (i%GW-115)*.35f;}
static float gridY(int i){return (i/GW-339)*.35f;}
static int gridCell(float x,float y){
 return (int)bound((float)floor(x/.35f+115.5f),1,GW-2)+GW*(int)bound((float)floor(y/.35f+339.5f),1,GH-2);
}
static int openSquare(float x,float y){
 if(g.zone)return !interiorSolid(x,y,.35f);
 if(ab(x-coast(y))>14.46f||y>36.24f||inRect(x,y,.17f,.36f))return 0;
 if(length2(x-2.85f,y-32)<.68f)return 0;
 for(int k=0;k<5;k++)if(ab(x-benches[k][0])<.59f&&ab(y-benches[k][1])<1.15f)return 0;
 for(int k=8;k<=10;k++)if(carAt(x,y,streetCar(k),.39f))return 0;
 return 1;
}
static int accessSquare(float x,float y,int reachable){
 int id=gridCell(x,y),best=-1;
 if(allowed[id]&&(!reachable||towards[id]>=0))return id;
 float score=9;
 for(int a=-9;a<=9;a++)for(int b=-9;b<=9;b++){
  int i=id+a+b*GW;
  if(i>=0&&i<CELLS&&allowed[i]&&(!reachable||towards[i]>=0)){
   float dx=gridX(i)-x,dy=gridY(i)-y,d=dx*dx+dy*dy;
   if(d<score){score=d;best=i;}
  }
 }
 return best;
}
static void makeField(float x,float y){
 static int zone=-1,was=-2;
 static Car car[3];
 int change=g.zone!=zone;
 if(!g.zone)for(int j=0;j<3;j++){
  Car c=*streetCar(j+8);
  if(c.x!=car[j].x||c.y!=car[j].y||c.a!=car[j].a||c.type!=car[j].type)change=1;
  car[j]=c;
 }
 if(change){
  zone=g.zone;
  for(int i=0;i<CELLS;i++){
   float u=gridX(i),v=gridY(i);
   allowed[i]=i>=GW&&i<CELLS-GW&&i%GW&&i%GW<GW-1&&openSquare(u,v);
   terrain[i]=allowed[i]?support(u,v):0;
  }
 }
 int root=accessSquare(x,y,0);
 if(!change&&root==was)return;
 was=root;
 for(int i=0;i<CELLS;i++)towards[i]=-1;
 if(root<0)return;
 int tail=1;queueGrid[0]=root;towards[root]=root;
 static const int step[]={1,-1,GW,-GW,GW+1,GW-1,1-GW,-GW-1};
 for(int head=0;head<tail;head++){
  int a=queueGrid[head];
  for(int j=0;j<8;j++){
   int b=a+step[j];
   if(!allowed[b]||towards[b]>=0||ab(terrain[b]-terrain[a])>.265f)continue;
   if(j>=4){
    int h=a+(j%2?-1:1),v=a+(j>=6?-GW:GW);
    if(!allowed[h]||!allowed[v]||ab(terrain[h]-terrain[a])>.265f||ab(terrain[v]-terrain[a])>.265f)continue;
   }
   towards[b]=a;queueGrid[tail++]=b;
  }
 }
}
static void via(float x,float y){
 if(navPlan.n==PATH_MAX)return;
 if(navPlan.n){
  Waypoint b=navPlan.path[navPlan.n-1];
  navPlan.metres+=length2(x-b.x,y-b.y);
 }
 navPlan.path[navPlan.n++]=(Waypoint){x,y};
}
static int routeSelection(void){return g.zone||runningJob()?-1:mapOpen?mapCursor:pin;}
static void guide(void){
 Person *p=player();
 int k=routeSelection();
 navPlan.n=navPlan.close=navPlan.ok=0;navPlan.metres=0;
 navPlan.custom=k>=0;navPlan.active=k>=0||hasTarget();
 if(!navPlan.active)return;
 float x=0,y=0;
 if(k<0){
  goal(&x,&y);
  if(g.press.step==AT_SEA)x-=2.72f;
 }else if(k<14){
  x=k<7?-10.35f:10.35f;y=(k%7)*9-27;
 }else for(int i=8;i<=10;i++){
  Car*c=streetCar(i);
  if(c->type==(k==14?0:k==15?2:5)){x=c->x;y=c->y;break;}
 }
 navPlan.x=x;navPlan.y=y;
 navPlan.close=k>=0?dist(p,x,y)<(k>=14?2.5f:1.76f):targetNear();
 if(!mapOpen&&navPlan.close&&k>=0&&!g.drive)pin=-1;
 via(p->x,p->y);
 if(g.drive){
  float end=bound(y,-114,30);
  if(runningJob()&&inRoadster()&&g.press.step!=AT_SEA)end=y;
  int n=(int)(ab(end-p->y)/.5f)+1;
  float offset=end<p->y?2.02f:-2.02f;
  for(int i=1;i<=n;i++){float v=mix(p->y,end,(float)i/n);via(coast(v)+mix(p->x-coast(p->y),offset,sat(i*.13f)),v);}
  navPlan.ok=1;navPlan.close=ab(end-p->y)<3.3f;return;
 }
 makeField(x,y);
 int i=accessSquare(p->x,p->y,1);
 if(i<0){navPlan.metres=dist(p,x,y);return;}
 while(i!=towards[i]&&navPlan.n<PATH_MAX-1){
  via(gridX(i),gridY(i));i=towards[i];
 }
 via(gridX(i),gridY(i));navPlan.ok=towards[i]==i;
}
static Waypoint lookAhead(float distance){
 Waypoint w=navPlan.path[0];
 for(int i=1;i<navPlan.n;i++){
  Waypoint b=navPlan.path[i];distance-=length2(b.x-w.x,b.y-w.y);w=b;
  if(distance<=0)break;
 }
 return w;
}
