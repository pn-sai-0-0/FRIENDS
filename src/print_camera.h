/* Read the actual scene after tone mapping, before the viewfinder or HUD.
   Store one native 16:9 proof with the slot. No dependency on desktop capture. */
static U albumTexture,albumVersion;
static B captureBuffer[3840*2160*4];
static void developPrint(void){
 if(!exposePrint)return;
 if(scrW>3840||scrH>2160||scrW<1||scrH<1||jobAim()!=1){
  exposePrint=0;notify("Hold the camera steady and try again.");return;
 }
 ReadPixels(screenX,screenY,scrW,scrH,6408,5121,captureBuffer);
 if(GetError()){exposePrint=0;notify("Camera could not read this frame. Try again.");return;}
 for(int y=0;y<PHOTO_H;y++){
  int v=y*scrH/PHOTO_H,endV=(y+1)*scrH/PHOTO_H;
  if(endV<=v)endV=v+1;
  for(int x=0;x<PHOTO_W;x++){
   int u=x*scrW/PHOTO_W,endU=(x+1)*scrW/PHOTO_W;
   if(endU<=u)endU=u+1;
   int out=(y*PHOTO_W+x)*3,r=0,g0=0,b=0,n=0;
   for(int i=v;i<endV;i++)for(int k=u;k<endU;k++){
    B *px=captureBuffer+(i*scrW+k)*4;
    r+=px[0];g0+=px[1];b+=px[2];n++;
   }
   exposedPrint[out]=(B)(r/n);exposedPrint[out+1]=(B)(g0/n);exposedPrint[out+2]=(B)(b/n);
  }
 }
 finishPrint(proofSum());sound(2);
}
static void bindProof(void){
 if(!albumTexture)albumTexture=tex(5,1,1,6407,0);
 bind(5,albumTexture);
 if(g.press.proof&&g.press.proof!=albumVersion){
  TexImage2D(3553,0,6407,PHOTO_W,PHOTO_H,0,6407,5121,exposedPrint);
  albumVersion=g.press.proof;
 }
}
