// Animation state is a response to current exposure, independent of the save.
static float guardPose[3+WALKERS];
static void rainResponse(float dt){
 for(int j=0;j<3+WALKERS;j++){
  Person *p=j<3?g.p+j:walkers+j-3;
  int freeHand=!p->coat&&!g.zone&&!g.begin.step&&talk<0&&shop(p->x,p->y)<0
                &&p->vz==0&&p->climb<=0&&!(j==g.index&&(g.drive||viewfinder||sitting>=0));
  if(j>=3&&cooldown[j-3]>0)freeHand=0;
  // A few walkers tuck their chins, some shield their eyes briefly.
  // Other pedestrians carry an umbrella. Offset the gestures in time.
  if(j>=3&&j%3!=0){
   float period=6.6f+.42f*(j%5);
   float t=wrap(clockT+1.713f*j,period);
   if(j%3==1||t>2.21f)freeHand=0;
  }
  float onset=.43f+.127f*(j%3);
  float wants=freeHand?sat((storm-onset)*3.35f):0;
  float d=dt*(wants>guardPose[j]?1.78f+.14f*(j%4):2.43f);
  guardPose[j]+=bound(wants-guardPose[j],-d,d);
 }
}
