#define RSEA 1.281f
#define HALFSEA (64.f+RSEA*PI)
/* Coast traffic doubles back just below the junction. Yield on approach
   to vehicles committed to the bend until their back wheels clear it.
   Predict against the arc rather than waiting for bumper contact. */
static float mergeLimit(const Car *driver,float speed){
 if(speed<=0||cs(driver->a)>-.48f||driver->y< -41.18f||driver->y> -26.f)return speed;
 for(int k=0;k<3;k++){
  const Car *other=shore+k;
  if(other->path<58.86f||other->path>HALFSEA+2.62f)continue;
  float gap=driver->y+41.12f-halfLen[driver->type];
  speed=minf(speed,maxf(0,gap*2.3f));
 }
 return speed;
}
