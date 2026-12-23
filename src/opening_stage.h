/* A clockwise, 36-space path. Printed artwork uses the same corner order. */
static V tokenLocation(int k,int actor){
 int a=k%9,j=k/9;
 float x=((int[]){a,9,9-a,0})[j],y=((int[]){0,a,9,9-a})[j];
 return xyz((x-4.5f)*.094921875f+.028f*(actor-1),1.72f+(y-4.5f)*.094921875f,.783f);
}
static M dicePose(int dieNo,int result,float seconds){
 float u=sat(seconds/.78f),fall=1-u,s=dieNo==0?-1.f:1.f;
 float phase=sat(u*1.6f);
 float bounce=phase*(1-phase)*.572f+.064f*ab(sn(sat((u-.625f)*2.667f)*TAU))*fall;
 float x=s*(.061f+.064f*fall),y=1.813f+s*.028f-.302f*fall*fall;
 float h=.804f+bounce+.012f*sat(23.f*fall);
 M m=pose(x,y,h,s*(.28f+fall*2.4f),1);
 float pitch=result==2?PI*.5f:result==5?-PI*.5f:result==6?PI:0;
 float roll=result==3?PI*.5f:result==4?-PI*.5f:0;
 m=joint(m,pitch+fall*TAU*1.6f*s,0);
 return bend(m,0,2,roll+fall*TAU*1.3f,0,0);
}
static void openingStage(void){
 Beginning *p=&g.begin;int s=p->step;
 M id=pose(0,0,0,0,1);
 if(inFlat()){
  draw(FLAT,id);draw(FAN,pose(0,-.81f,2.78f,clockT*7,1));
  if(s==TV)draw(SPORTTV,id);
  draw(PAD,pose(-2.346f,-1.376f,.687f,-PI*.5f,1));
  for(int k=1;k<=2;k++){
   float side=k==1?-1:1;
   body(side*1.239f,1.72f,.006f,-side*PI*.5f,1,k,0,0,0,0,0,1,0,0,0);
  }
  int playing=physicalBoard();
  float seconds=playing?boardSeconds:s>=BACK_HOME?5:p->elapsed;
  int recent=playing&&g.board.decision?g.board.turn%3:s>=BACK_HOME||playing?-1:g.board.turn-1;
  for(int k=0;k<3;k++){
   int square=g.board.at[k];V pt=tokenLocation(square,k);
   if(k==recent&&seconds<1.53f){
    int count=g.board.d1+g.board.d2;
    float progress=sat((seconds-.78f)/.75f)*count;
    int cell=(square+36-count+(int)progress)%36;
    float amount=progress-(int)progress;
    V a=tokenLocation(cell,k),b=tokenLocation((cell+1)%36,k);
    pt=add(a,mul(minus(b,a),amount));pt.z+=sn(PI*amount)*.024f;
   }
   draw(PAWN0+k,pose(pt.x,pt.y,pt.z,0,1));
  }
  float time=recent>=0?seconds:2;
  draw(DICE,dicePose(0,g.board.d1?g.board.d1:3,time));draw(DICE,dicePose(1,g.board.d2?g.board.d2:5,time));
 }else{
  draw(HALL08,id);draw(FAN,pose(0,.686f,3.21f,clockT*6.1f,1));
  if(s<=HAND_IN){
   draw(EXAMFORM,pose(0,-.868f,.776f,.022f,1));
   if(s==HAND_IN)draw(WRITTEN,pose(0,-.868f,.776f,.022f,1));
   for(int j=0;j<4;j++)for(int k=0;k<5;k++){
    if((j==2&&k==2)||(j==3&&k==0)||(j==1&&k==4))continue;
    int id=j==2&&k==1?1:j==2&&k==3?2:60+j*5+k;
    float angle=id==2&&s==EXAM?-.34f:0;
    body((k-2)*1.716f,2.12f-1.724f*j,.001f,angle,1,id,0,0,0,0,0,1,0,0,(j+k)%3);
   }
   float crossing=s==ANSWER&&p->peek&&!p->tries?sat(p->elapsed*.749f):1;
   float x=.857f;
   float y=1.296f-((s!=EXAM&&p->peek)?1.608f:0)*crossing;
   float pace=crossing<1?1.204f:0;
   body(x,y,0,PI+.76f*crossing,1,30,crossing*7.8f,sat(pace),pace,0,0,0,0,p->peek&&s==ANSWER&&!p->tries,1);
  }else{
   draw(PASSLIST,pose(3.49f,5.076f,1.569f,0,1));
   for(int i=0;i<5;i++)body(-3.59f+i*1.144f,4.43f,.006f,0,1,5+i,0,0,0,0,1,0,0,0,i%3);
   body(2.014f,4.051f,.006f,2.48f,1,1,0,0,0,0,1,0,0,0,0);
   body(s==MARKS||s==OFFER_R?4.263f:3.311f,3.86f,.006f,-2.424f,1,2,0,0,0,0,1,0,0,0,0);
  }
 }
}
