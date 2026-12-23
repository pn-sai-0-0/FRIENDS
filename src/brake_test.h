static void brakingTests(void){
 int counts=0;
 for(int k=0;k<3;k++)for(int sign=-1;sign<2;sign+=2)for(int wet=0;wet<=1;wet++)for(int group=0;group<2;group++){
  fresh();g.drive=1;g.wet=wet;g.auto3=(Car){0,-16,0,0,0,0,((int[]){0,2,5})[k]};
  for(int n=0;n<8;n++)traffic[n].x=8;
  for(int n=0;n<3;n++)shore[n].x=8;
  Car*c=&g.auto3;Person *walker=group?g.p+1:walkers+10;
  walker->x=.4f;walker->y=-16+12*sign;
  float peak=0;
  for(int j=0;j<840;j++){
   drive(.01f,(float)sign);
   assert(!carAt(walker->x,walker->y,c,.25f));
   peak=maxf(peak,ab(c->vel));
  }
  float distance=sign*(walker->y-c->y)-halfLen[c->type];
  assert(peak>3&&distance>.67f&&distance<.701f&&ab(c->vel)<.001f);
  walker->x=5;
  for(int j=0;j<70;j++)drive(.01f,(float)sign);
  assert(sign*c->vel>2.f);counts++;
 }
 fresh();g.drive=1;
 Car c={0,0,0,8,0,0,5};walkers[0].x=.25f;walkers[0].y=6.74f;
 g.wet=0;float dry=pedestrianSpeed(&c,c.vel);g.wet=1;
 assert(pedestrianSpeed(&c,c.vel)<dry);
 walkers[0].x=1.55f;walkers[0].y=1.45f;
 assert(sweptSafe(&c,0,.10f,0));
 c.a=.47f;assert(!sweptSafe(&c,0,.10f,0));
 printf("PASS %d player vehicle stops and restarts for pedestrians, wet braking and turning clearance\n",counts);
}
