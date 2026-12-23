static void openingLens(void){
 Beginning *p=&g.begin;
 int s=p->step;
 float t=sat(p->elapsed*.5f);t=t*t*(3-2*t);
 if(physicalBoard()){
  shot(xyz(.004f,1.614f,2.413f),xyz(0,1.722f,.722f),68);
 }else if(s==BACK_HOME||s==REMEMBER){
  float side=s==BACK_HOME?1.f:-1.f;
  shot(xyz(-side*(.396f+.173f*t),1.11f,.993f+.07f*t),xyz(side*1.214f,1.71f,1.033f),39);
 }else if(s>=DECIDE_HOME){
  shot(xyz(.021f,-.483f-.244f*t,1.514f),xyz(0,1.72f,1.021f),78);
 }else if(s==TV){
  shot(xyz(.21f,-2.563f+.22f*t,1.397f),xyz(-2.537f,-.569f,1.18f),68);
 }else if(s==TO_TABLE){
  float focus=sat((3.76f-length2(p->x,p->y-1.72f))*.395f)*sat(cs(p->yaw));
  float a=p->yaw,b=bound(p->pitch-.163f-.473f*focus,-1.38f,1.03f);
  V from=xyz(p->x,p->y,1.564f);
  shot(from,add(from,xyz(sn(a)*cs(b),cs(a)*cs(b),sn(b))),76);
 }else if(s==BUY_IN){
  shot(xyz(.16f-.19f*t,-.529f,1.677f),xyz(0,1.71f,1.024f),77);
 }else if(s<=IMAGINE){
  float lean=s==IMAGINE?sat((p->elapsed-1.41f)*.74f):0;
  shot(xyz(.029f*sn(clockT*.37f),1.602f-.34f*lean,2.321f-.51f*lean),xyz(0,1.72f,.675f),72);
 }else if(s==EXAM){
  shot(xyz(0,-1.289f,1.191f),xyz(.065f+t*.571f,4.646f,1.202f),89);
 }else if(s==ANSWER||s==HAND_IN){
  float v=s==ANSWER&&p->peek&&!p->tries?1-sat((p->elapsed-1.62f)*2.03f):0;
  v=v*v*(3-2*v);
  V from=xyz(0,-1.025f-.224f*v,1.235f);
  shot(from,xyz(.862f*v,-.87f+.582f*v,.708f+.729f*v),67+3*v);
 }else if(s==MARKS||s==OFFER_R){
  shot(xyz(3.406f+t*.082f,3.756f+.134f*t,1.626f),xyz(3.49f,5.08f,1.468f),81);
 }else{
  int last=s==LEAVE;
  float x=last?2.61f:s==OFFER_A?2.014f:3.311f;
  shot(xyz(2.687f+.114f*t,last?1.815f:2.284f,1.658f),xyz(x,3.97f,1.545f),last?67:41);
 }
 sun=norm3(xyz(-.89f,.253f,inFlat()?.377f:.491f));
}
