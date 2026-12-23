/* Tangent-relative routes leave room for planters, benches and the kerb. */
static void promenadeCrowd(float dt,int reset){
 static const float routes[10][3]={
  {-6.11f,-51.3f,-36.12f},{-5.86f,-65.7f,-52.4f},{-6.07f,-76.6f,-66.61f},
  {-5.79f,-91.1f,-77.9f},{-6.08f,-102.2f,-92.2f},{-5.92f,-116.1f,-103.42f},
  {6.78f,-46.4f,-36.1f},{6.71f,-58.7f,-51.2f},{6.76f,-72.4f,-64.1f},{6.89f,-83.1f,-73.64f}};
 for(int k=0;k<10;k++){
  int i=k+12;
  Person*q=walkers+i;
  float lane=routes[k][0],lo=routes[k][1],hi=routes[k][2];
  if(reset){
   Person a={0};*q=a;
   dir[i]=k%2?1:-1;q->y=mix(lo,hi,.19f+.16f*(k%5));q->x=coast(q->y)+lane;
   q->z=.137f;q->a=(dir[i]>0?0:PI)+(float)atan2(coastSlope(q->y),1.f);
   for(int n=0;n<3;n++)if(dist(g.p+n,q->x,q->y)<.68f){
    q->y=q->y+1.4f>hi?q->y-1.4f:q->y+1.4f;q->x=coast(q->y)+lane;
   }
   q->outfit=(i+1)%4;cooldown[i]=0;
   continue;
  }
  float dy=dir[i],s=coastSlope(q->y);
  float target=(dy>0?0:PI)+(float)atan2(s,1);
  float speed=(1.06f+.098f*(k%5))*(1+storm*.24f);
  if(cooldown[i]>0){
   cooldown[i]-=dt;speed=0;
   if(cooldown[i]>1)target=(float)atan2(player()->x-q->x,player()->y-q->y);
  }
  q->a=turn(q->a,target,dt*3.95f);
  if(cs(q->a-target)<.78f)speed=0;
  speed=mix(q->speed,speed,sat(dt*5.88f));
  float y=q->y+dy*dt*speed/(float)sqrt(1+s*s),x=coast(y)+lane;
  int reverse=y>hi||y<lo||inRect(x,y,.17f,.237f);
  for(int n=0;n<3;n++){
   Person*who=g.p+n;
   if(dist(who,x,y)<.77f&&dist(who,x,y)<dist(who,q->x,q->y))reverse=1;
  }
  if(reverse){dir[i]*=-1;cooldown[i]=maxf(.41f,cooldown[i]);speed=0;}
  else{q->y=y;q->x=x;}
  q->speed=speed;q->swing=mix(q->swing,sat(speed),sat(dt*6.8f));q->gait=wrap(q->gait+speed*dt*cadence(50+k,speed),TAU);
 }
}
