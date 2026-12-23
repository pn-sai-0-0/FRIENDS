/* Road-space coordinates. South of the market the centre line bends west. */
static void seasidePlace(Car *c){
 float t=wrap(c->path,2*HALFSEA);int south=t>=HALFSEA;
 if(south)t-=HALFSEA;
 float a=maxf(0,(t-64)/RSEA), x=-RSEA*cs(a),y=-108+minf(64,t)+RSEA*sn(a);
 if(south){x=-x;y=-152-y;a+=PI;}
 c->y=y;c->x=x+coast(y);c->a=(float)atan2(sn(a)+coastSlope(y)*cs(a),cs(a));
}
static void coastalTraffic(float dt){
 for(int i=0;i<3;i++){
  Car*c=shore+i;seasidePlace(c);
  float gap=wrap(shore[(i+1)%3].path-c->path,2*HALFSEA);
  float target=minf(ab(c->y+76)>29?2.77f:6.31f,maxf(0,(gap-6.43f)*1.43f));
  for(int j=1;j<=12;j++){
   Car p=*c;p.path+=.62f*j;seasidePlace(&p);int hazard=0;
   for(int k=8;k<=10;k++)hazard|=carAt(p.x,p.y,streetCar(k),.95f);
   for(int k=0;k<3;k++)if(dist(g.p+k,p.x,p.y)<halfWid[c->type]+.41f)hazard=1;
   if(hazard)target=minf(target,maxf(0,(j-5)*.84f));
  }
  c->vel=mix(c->vel,target,sat(dt*(target<c->vel?10:1.87f)));
  float ds=c->vel*dt,s=coastSlope(c->y);
  c->path=wrap(c->path+ds/(float)sqrt(1+s*s),2*HALFSEA);c->spin+=ds/radiusWheel[c->type];seasidePlace(c);
 }
}
