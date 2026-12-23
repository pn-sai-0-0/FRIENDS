static void strideTest(void){
 for(int face=0;face<16;face++){
  Gait q=solveLegs(face,modelScale(face),0,0,0,0,0,0);
  float top=(crowns[face]-.014f+q.bob)*modelScale(face);
  assert(ab(top-heights[face])<.00002f);
 }
 puts("PASS 16 neutral standing heights at the crown without headwear");
 int sampled=0,held=0;
 float slip=0,lowest=0,worstZ=0;
 for(int face=0;face<16;face++)for(int pace=0;pace<4;pace++){
  int id=face==15?51:face;
  float sc=modelScale(face),speed=((float[]){1.18f,2.14f,3.56f,5.28f})[pace];
  float angular=cadence(id,speed);
  float last[2]={0};int planted[2]={0};
  for(int i=0;i<=720;i++){
   float p=i*TAU/720.f;
   Gait q=solveLegs(id,sc,p,speed,1,0,0,0);
   for(int j=0;j<2;j++){
    sampled++;
    StepPose f=q.foot[j];
    M hip=joint(pose(0,p/angular,q.bob*sc,0,sc),q.thigh[j],.886f);
    M shin=joint(hip,q.knee[j],.475f);
    M shoe=joint(shin,f.pitch-q.thigh[j]-q.knee[j],.115f);
    V ankle=point(shoe,xyz(.09f,0,.115f));
    assert(ab(ankle.z-sc*(.11f+f.lift))<.00003f);
    assert(ab(ankle.y-(p/angular+sc*f.forward))<.00003f);
    V heel=point(shoe,xyz(.09f,-.081f,.005f)),toe=point(shoe,xyz(.09f,.203f,.005f));
    lowest=minf(lowest,minf(toe.z,heel.z));
    if(f.contact){
     worstZ=maxf(worstZ,maxf(ab(toe.z),ab(heel.z)));
     if(planted[j]){held++;slip=maxf(slip,ab(toe.y-last[j]));}
    }
    last[j]=toe.y;planted[j]=f.contact;
   }
  }
 }
 printf("Gait: %d ankle poses, %d held pairs, max slip %.7f m, planted height error %.7f m, minimum sole %.7f m\n",sampled,held,slip,worstZ,lowest);
 assert(held>30000&&slip<.00001f&&worstZ<.00001f&&lowest>-.0001f);
 puts("PASS steady forward step support on level ground with all 16 body proportions");
 fresh();
 // Straddle the real kerb and the first two treads by the sea.
 for(int i=0;i<2;i++){
  float x=i?-1.65f:4.28f,y=i?35.31f:3.5f,sc=modelScale(0);
  float a=i?PI:0,z=support(x,y),L=stepSupport(x,y,z,a,sc,0,1,0),R=stepSupport(x,y,z,a,sc,0,0,0);
  assert(ab(ab(L-R)-(i?.182f:.137f))<.0001f);
  Gait q=solveLegs(0,sc,0,0,0,.08f,L,R);
  for(int j=0;j<2;j++){
   M hip=joint(pose(x,y,z+q.bob*sc,a,sc),q.thigh[j],.886f);
   M shin=joint(hip,q.knee[j],.475f);
   M shoe=joint(shin,-q.thigh[j]-q.knee[j],.115f);
   V toe=point(shoe,xyz(j?-.09f:.09f,.185f,.005f));
   assert(ab(toe.z-support(toe.x,toe.y))<.00003f);
  }
 }
 puts("PASS feet at two different heights on the 137 mm kerb and 182 mm stairs");
 g.wet=1;Person *p=player();
 p->x=6.91f;p->y=-18;p->speed=5.26f;p->swing=1;
 int air=0,hit[2]={0};
 for(int n=0;n<720;n++){
  clearStains(p);p->gait=n*TAU/720.f;footContact(p,.03f);
  int both=1;
  for(int j=0;j<2;j++){
   int down=shoeStep(0,j,modelScale(0),p->gait,p->speed,1).contact;
   assert((p->stains[1-j]>0)==down&&(p->wetPart[1-j]>0)==down);
   assert((p->stains[3-j]>0)==down);
   if(down){hit[j]++;both=0;}
  }
  assert(p->stains[4]==0&&p->stains[5]==0&&p->stains[6]==0);
  air+=both;
 }
 assert(air>115&&hit[0]>155&&hit[1]>155);
 p->vz=1;clearStains(p);footContact(p,.1f);assert(!p->mud);
 p->vz=0;p->climb=.24f;footContact(p,.1f);assert(!p->mud);
 printf("PASS %d airborne phases without mud, %d right and %d left contacts, jumps and climbing\n",air,hit[0],hit[1]);
}
