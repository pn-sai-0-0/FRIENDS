/* Signed speed, metres and seconds. Use the same oriented footprint for
   the forward and reversing sweeps. Never count the current driver. */
static float brakeLamp;
static int hazardPoint(int j,float *x,float *y){
 if(j<3&&j==g.index)return 0;
 if(j==4+WALKERS)return pressSubject(x,y);
 if(j==3+WALKERS){*x=2.85f;*y=32;return 1;}
 Person*p=j<3?g.p+j:walkers+j-3;
 *x=p->x;*y=p->y;return 1;
}
static float pedestrianSpeed(const Car *c,float requested){
 float s=sn(c->a),b=cs(c->a),dir=requested<0?-1:1;
 float allowed=ab(requested),grip=mix(7.47f,4.78f,g.wet);
 for(int j=0;j<5+WALKERS;j++){
  float x,y;if(!hazardPoint(j,&x,&y))continue;
  float dx=x-c->x,dy=y-c->y;
  float ahead=dir*(dx*s+dy*b),side=ab(dx*b-dy*s);
  if(ahead<=0||side>halfWid[c->type]+.318f)continue;
  float gap=maxf(0,ahead-halfLen[c->type]-.68f);
  float limit=minf((float)sqrt(2*grip*gap),gap*1.89f);
  allowed=minf(allowed,limit);
 }
 return dir*allowed;
}
static int sweptSafe(const Car *c,float x,float y,float prior){
 Car next=*c;next.x=x;next.y=y;
 for(int n=0;n<5+WALKERS;n++){
  float u,v;if(!hazardPoint(n,&u,&v))continue;
  if(!carAt(u,v,&next,.265f))continue;
  Car original=*c;original.a=prior;
  // An old save may already be intersecting. Allow motion away.
  if(!carAt(u,v,&original,.265f)||length2(u-x,v-y)<=length2(u-c->x,v-c->y))return 0;
 }
 return 1;
}
static void stopBeforeFoot(Car *c,float dt){
 float before=c->vel,after=pedestrianSpeed(c,before);
 if(ab(after)<ab(before)){
  if(brakeLamp<=0&&ab(before)>1.15f){notify(before>0?"Pedestrian ahead. Braking.":"Pedestrian behind. Braking.");sound(3);}
  brakeLamp=.47f;c->vel=after;
 }else brakeLamp=maxf(0,brakeLamp-dt);
}
