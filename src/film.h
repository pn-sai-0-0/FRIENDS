/* In-engine coverage. Does not modify camera settings or the player's transform. */
static void shot(V from,V at,float field){
 eye=from;V v=add(at,mul(from,-1));
 front=mul(v,1/maxf(.0001f,(float)sqrt(dot(v,v))));
 halfW=(float)tan(field*PI/360);halfH=halfW*.5625f;
}
static void direction(void){
 Person*p=player();
 if(g.flight>0){
  float t=timeFlight(),y=takeoffY(t),z=takeoffZ(t);
  if(g.view)shot(xyz(-1.94f,y+4,z+.45f),xyz(-12,y-1,z-2.7f),77);
  else if(t<4.3f)shot(xyz(-27,y+21-t*8,3.89f),xyz(0,y,z),71);
  else if(t<11)shot(xyz(-16+(t-5)*4,y-38,z+11),xyz(0,y,z),66);
  else if(t<16)shot(xyz(26,y+26,z+9),xyz(0,y,z),64);
  else shot(xyz(28,y-4-(t-17)*5,4.23f),xyz(0,y,z),74);
  return;
 }
 if(talk<0)return;
 float u=.055f*sn(clockT*.77f);
 if(((talk==21||talk==22)&&lineNo==1)||(talk==19&&lineNo==0&&g.last.dedication&&clockT-lineBegan<2.4f)){
  float d=talk==21?1:-1,y=talk==19?.72f:-27*d;
  float t=sat((clockT-lineBegan)*.38f);t=t*t*(3-2*t);
  shot(xyz(d*(11.93f+.085f*t),y+.037f*(1-t),1.735f-.086f*t),xyz(d*12.181f,y,1.145f),56);
  return;
 }
 if(talk==21||talk==22){
  float d=talk==21?1:-1,y=-27*d;
  float t=sat((clockT-lineBegan)*.24f);t=t*t*(3-2*t);
  if(lineNo==1)shot(xyz(d*(11.51f+.26f*t),y-.29f+.19f*t,1.68f),xyz(13.31f*d,y,1.61f),33);
  else shot(xyz(d*(10.73f+.27f*t),y+.51f-.37f*t,1.76f),xyz(13.31f*d,y,1.54f),lineNo?40:49);
  return;
 }
 if(talk==19){
  if(lineNo==0)shot(xyz(-10.82f,.31f,1.754f),xyz(-13.31f,0,1.61f),42);
  else if(lineNo==1)shot(xyz(-8.38f,.21f+u,1.725f),xyz(-10.28f,0,1.682f),43);
  else {
   float q=sat((clockT-lineBegan)*.26f);q=q*q*(3-2*q);
   shot(xyz(-7.44f+.356f*q,-.281f+.386f*q,1.686f+.052f*q),xyz(-10.16f,.093f,1.491f),57);
  }
  return;
 }
 if(talk==13){shot(xyz(.43f,-5.6f,1.5f),xyz(0,-8.55f,1.4f),56);return;}
 if(talk>=14){
  float x=talk==14?0:talk==15?-4:4,y=talk==14?7.7f:2.87f;
  shot(xyz(x-.39f+u,y-2.4f,1.6f),xyz(x,y,1.52f),36);return;
 }
 if(talk<=2){
  int k=talk==0?3:talk==1?6:13;float d=k>=7?1:-1,y=talk?27:0;
  shot(xyz(11.22f*d,y+(lineNo==1?-.68f:.47f)+u,1.76f),xyz(d*13.31f,y,1.631f),lineNo==2?29:36);
 }else if(talk==3)shot(xyz(3.39f+u,30.53f,1.64f),xyz(2.85f,32,1.53f),37);
 else if(talk==4)shot(xyz(-4.63f,34.85f,1.751f),xyz(-4.3f,35.31f,1.014f),41);
 else if(talk==5)shot(xyz(-4.68f,-10.03f,1.66f),xyz(-5.52f,-7.94f,1.54f),38);
 else if(talk==6)shot(xyz(0,-4.27f,1.5f),xyz(0,-1.31f,1.59f),66);
 else if(talk==7){
  int id=performer(talk,lineNo);Person*q=&g.p[id];
  float a=id==g.index?0:q->x>0?-2.25f:2.25f;
  float blend=sat((clockT-lineBegan)*.29f);blend*=blend*(3-2*blend);
  float side=id==0?-.27f:id==1?.47f:-.41f;
  float angle=a+side+.06f*blend;
  float reach=(id==0?1.59f:1.82f)-blend*.111f;
  V at=xyz(q->x-cs(a)*side*.26f,q->y+sn(a)*side*.26f,heights[id]-.254f);
  shot(xyz(q->x+reach*sn(angle),q->y+reach*cs(angle),heights[id]-.159f+.04f*blend),at,id==0?41:44);
 }else if(talk==8)shot(xyz(p->x+.57f,p->y+1.19f,1.58f),xyz(p->x,p->y,1.532f),43);
 else if(talk==9)shot(xyz(1.3f,-3.7f,1.46f),xyz(0,0,1.08f),51);
 else if(talk==10)shot(xyz(-4,14.56f,2.91f),xyz(0,20,1.3f),68);
 else if(talk==11)shot(xyz(p->x-.47f,4.82f,1.58f),xyz(p->x<0?-4.55f:4.55f,6.76f,1.055f),41);
 else if(talk==12)shot(xyz(.33f,-.54f,1.68f),xyz(0,.12f,.85f),43);
}
