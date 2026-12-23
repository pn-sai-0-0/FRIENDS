/* Verify the actual mesh submissions and transformed attachment points. */
#define main captureMain
#include "test.c"
#undef main
static M transform,seen[COUNT(meshes)][4];
static int sent[COUNT(meshes)];
static void useTransform(int loc,int size,B tr,const float*a){
 (void)loc;assert(size==1&&!tr);memcpy(transform.v,a,sizeof transform.v);
}
static void recordMesh(U type,int first,int count){
 assert(type==4);
 for(int j=0;j<COUNT(meshes);j++)if(meshes[j][0]==first&&meshes[j][1]==count){
  if(sent[j]<4)seen[j][sent[j]]=transform;
  sent[j]++;return;
 }
 assert(0);
}
static float separation(V a,V b){V r=minus(a,b);return (float)sqrt(dot(r,r));}
static void geometryCheck(void){
 FILE*f=fopen("../Beach.dat","rb");assert(f&&fread(data,1,FILESIZE,f)==FILESIZE);fclose(f);
 for(int t=0;t<COUNT(meshes);t++){
  assert(meshes[t][0]+meshes[t][1]<=VERTS&&meshes[t][1]%3==0);
  for(int i=0;i<meshes[t][1];i++){
   float v[3];memcpy(v,data+24*(meshes[t][0]+i),sizeof v);
   if(t==BICEPR||t==ARMR||t==BICEPL||t==ARML){
    assert(ab(v[1])<.1f);
    assert(ab(v[0]-(t==BICEPR||t==ARMR?.218f:-.218f))<.1f);
   }
   if(t>=INSIDERICK&&t<=INSIDECOUPE){assert(ab(v[0])<halfWid[t-INSIDERICK]);}
  }
 }
 puts("PASS all mesh index ranges, left and right arm geometry and interior widths");
}
static void checkCar(int i,Car c,int n){
 int t=c.type;memset(sent,0,sizeof sent);car(c,i,0);
 assert(sent[TOP]==n&&sent[INSIDERICK+t]==1&&sent[STEER]==(t!=0));
 assert(sent[HANDLEBAR]==(t==0)&&sent[SPEEDARM]==(t==0?1:2));
 {
  int shown=(int)(minf(99.f,ab(c.vel)*3.6f)+.5f);
  for(int j=0;j<10;j++)assert(sent[DIAL0+j]==(shown/10==j)+(shown%10==j));
 }
 assert(sent[HARDTOP]==(i==3&&t==5));
 assert(sent[AEROFOIL]==(i==12&&t==5));
 assert(sent[TYRE]==(t?4:3)&&sent[FORK]==(!t));
 assert(sent[BLADE]+sent[UTILITY]+sent[WHEEL]==4);
 for(int w=0;w<sent[TYRE];w++){
  M a=seen[TYRE][w];float side=a.v[0]*sn(c.a+PI)+a.v[1]*cs(c.a+PI);
  assert(ab(a.v[14]-radiusWheel[t])<.0001f);
  if(w>=(t?2:1))assert(ab(side)<.0001f);
  else if(i==8&&g.drive&&ab(handTurn)>.02f)assert(side*handTurn>.0001f);
 }
 assert(sent[RESTRAINT]==(t==0?0:7*n));
 assert(sent[HANDSET]==(n==2&&t==3));
 for(int h=-1;h<=1;h+=2){
  int rest=h>0?HANDR:HANDL,autoGrip=h>0?BARR:BARL,grip=h>0?GRIPR:GRIPL;
  assert(sent[rest]==(n>0?n-1:0)&&sent[autoGrip]==(n>0&&!t)&&sent[grip]==(n>0&&t));
  assert(sent[rest]+sent[autoGrip]+sent[grip]==n);
 }
 if(!n)return;
 assert(sent[GRIPL]==(t!=0)&&sent[GRIPR]==(t!=0));
 for(int k=-1;k<=1;k+=2){
  int upper=k<0?BICEPL:BICEPR,fore=k<0?ARML:ARMR,thigh=k<0?THIGHL:THIGHR,shin=k<0?SHINL:SHINR,shoe=k<0?SHOEL:SHOER;
  assert(sent[fore]==n&&sent[upper]==n&&sent[thigh]==n&&sent[shin]==n&&sent[shoe]==n);
  V goal=t?point(seen[STEER][0],xyz(k*.144424f,0,.09156f)):point(seen[HANDLEBAR][0],xyz(k*.211f,0,.308f));
  assert(separation(point(seen[t?(k>0?GRIPR:GRIPL):(k>0?BARR:BARL)][0],xyz(0,0,0)),goal)<.0001f);
  for(int person=0;person<n;person++){
   V hand=point(seen[fore][person],xyz(.218f*k,0,.783f));
   V shoulder=point(seen[upper][person],xyz(.218f*k,0,1.365f));
   V collar=point(seen[TOP][person],xyz(.212f*k,0,1.365f));
   assert(separation(shoulder,collar)<.024f);
   assert(separation(point(seen[upper][person],xyz(.218f*k,0,1.063f)),point(seen[fore][person],xyz(.218f*k,0,1.063f)))<.0001f);
   assert(separation(point(seen[thigh][person],xyz(.09f*k,0,.475f)),point(seen[shin][person],xyz(.09f*k,0,.475f)))<.0001f);
   assert(separation(point(seen[shin][person],xyz(.09f*k,0,.115f)),point(seen[shoe][person],xyz(.09f*k,0,.115f)))<.0001f);
   if(person==0){
    V wrist=t?point(seen[k>0?GRIPR:GRIPL][0],handRoot(k)):goal;
    assert(separation(hand,wrist)<.0001f);
    if(t)assert(separation(hand,goal)>.060f&&separation(hand,goal)<.064f);
   }
   else assert(separation(hand,goal)>.48f);
  }
 }
}
int main(void){
 fresh();active=3;scene=4;UniformMatrix4fv=useTransform;DrawArrays=recordMesh;
 geometryCheck();
 for(int variant=0;variant<3;variant++){
  int taken[14]={0};
  for(int j=0;j<14;j++){
   int number=plateID(j,streetCar(j)->type);assert(number>=0&&number<14);
   assert(taken[number]++==0);
  }
  Car temp=g.auto3;
  g.auto3=g.parked;g.parked=g.roadster;g.roadster=temp;
 }
 for(int i=0;i<=1000;i++){
  V joint=xyz(.201f,0,1.365f),elbow,palm;
  portraitArm(i*.021f,i*.001f,joint,&elbow,&palm);
  assert(ab(separation(joint,elbow)-.302f)<.00003f&&ab(separation(elbow,palm)-.28f)<.00003f);
  assert(palm.y>.16f&&elbow.x>.133f);
 }
 for(int n=0;n<=1000;n++){
  V joint=xyz(.198f,0,1.365f),elbow;
  V palm=visorReach(n*.04f,n*.001f,&elbow);
  assert(ab(separation(joint,elbow)-.302f)<.00007f&&ab(separation(elbow,palm)-.28f)<.00007f);
  if(n>880)assert(palm.y>.15f);
  palm=handleReach(n*.001f,&elbow);
  assert(ab(separation(joint,elbow)-.302f)<.00007f&&ab(separation(elbow,palm)-.28f)<.00007f);
 }
 puts("PASS fixed link lengths through 1,001 rain shielding poses");
 puts("PASS fixed upper and lower arm lengths over 1,001 wave transition samples");
 puts("PASS 14 unique registrations across 3 changes of playable vehicle");
 int found[16]={0};
 for(int i=0;i<14;i++)if(i<8||i>=11){
  int d=roleFace(100+i),q=roleFace(200+i);
  assert(d>=3&&d<16&&q>=3&&q<16&&d!=q&&!found[d]++);
  Car c=*streetCar(i);c.x=0;c.y=0;
  checkCar(i,c,c.type==3||c.type==4?2:1);
  assert(sent[FACE0+d]==1);
  if(i==3&&c.type==5){
   int face=FACE0+d;float top=-1.f,underside=10.f;
   for(int j=0;j<meshes[face][1];j++){
    V v;memcpy(&v,data+24*(meshes[face][0]+j),sizeof(v));
    V pos=point(seen[face][0],v);top=maxf(top,pos.z);
   }
   for(int j=0;j<meshes[HARDTOP][1];j++){
    V v;memcpy(&v,data+24*(meshes[HARDTOP][0]+j),sizeof(v));
    if(ab(v.x)>.58f||ab(v.y)>.26f)continue;
    V pos=point(seen[HARDTOP][0],v);underside=minf(underside,pos.z);
   }
   assert(underside<1.47f&&underside-top>.04f);
   printf("PASS fastback roof, minimum central underside %.3f m, seated driver top %.3f m\n",underside,top);
  }
  if(c.type==3||c.type==4)assert(sent[FACE0+q]==1);
  for(int n=0;n<3;n++)assert(!sent[FACE0+n]&&!sent[LOFACE0+n]);
 }
 puts("PASS 11 distinct driver portraits, separate passengers, three reserved main faces");
 for(int i=3;i<80;i++)for(int j=i+1;j<80;j++){
  if(roleFace(i)==roleFace(j))assert(separation(faceShape(i),faceShape(j))>.03f);
 }
 puts("PASS distinct face shape parameters across walking, service and exam roles");
 for(int n=0;n<8;n++){
  Car c=traffic[n];c.x=-1.55;c.y=9;checkCar(n,c,c.type==3||c.type==4?2:1);
  c.a=1.56f;c.y=31;checkCar(n,c,c.type==3||c.type==4?2:1);
 }
 puts("PASS 8 traffic vehicles at 2 headings. One driver, passenger and driver rig connections, sole steering control and hand placement");
 int v[]={0,2,5};
 for(int k=0;k<3;k++){
  Car c=g.auto3;c.type=v[k];g.drive=0;checkCar(8,c,0);g.drive=1;
  for(int j=-6;j<=6;j++){handTurn=j*.09f;c.vel=j*1.29f;for(g.index=0;g.index<3;g.index++)checkCar(8,c,1);}
 }
 puts("PASS 3 empty vehicles, 3 playable drivers and 13 steering angles in each, handlebar grips and digital speed readings");
 fresh();active=3;scene=4;
 g.drive=1;Car old=g.auto3;g.auto3=g.roadster;g.roadster=old;
 for(int j=-6;j<=6;j++){
  handTurn=.09f*j;
  for(int who=0;who<3;who++){
   g.index=who;g.press=(PressJob){IN_CAR,who,0,10,0};
   float px,py;
   assert(!pressSubject(&px,&py));
   Car c=g.auto3;c.x=0;c.y=0;checkCar(8,c,2);
   assert(sent[TUNIC]==1&&sent[FACE0+roleFace(62)]==1&&sent[FACE0+who]==1);
   g.press.step=AT_SEA;assert(pressSubject(&px,&py));
   checkCar(8,c,1);assert(sent[TUNIC]==0&&!sent[FACE0+roleFace(62)]);
  }
 }
 puts("PASS passenger boarding, seated limbs, single steering grip pair and drop-off for three drivers over 13 steering angles");
 fresh();press(13);assert(!pauseGame);
 Save before=g;press('I');assert(inspectCar==1);
 for(int j=0;j<8;j++){
  for(int a=0;a<4;a++){assert(inspectView==a);press('V');steps(3);}
  press(9);
 }
 assert(inspectCar==1&&!memcmp(&g,&before,sizeof g));press(27);assert(!pauseGame&&inspectCar<0);
 int orig=superSample;press(119);assert(superSample!=orig);press(119);assert(superSample==orig);
 for(int i=0;i<3;i++){
  lineNo=i;talk=7;lineBegan=0;int a=performer(talk,i);
  assert(a==((int[]){1,0,2})[i]);
  float peak=0;
  for(int n=0;n<200;n++){clockT=.02f*n;peak=maxf(peak,lipMotion(a));}
  assert(peak>.57f);clockT=10;assert(lipMotion(a)==0);
 }
 puts("PASS airport dialogue speaker order, syllable motion and return to rest");
 puts("PASS tyre count, axle height, front steering direction and fixed rear axle");
 puts("PASS inspect all vehicles, 4 cameras, no movement or story drift, escape and F8 quality toggle");
}
