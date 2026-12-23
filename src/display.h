/* Keep the film frame and UI at the same 16:9 aspect, with pixels 1:1.
   Unused edges belong to the window, never to the scene or the HUD. */
typedef struct {int w,h,x,y;} Screen;
static Screen fitScreen(int w,int h){
 int a=w,b=h;
 if((Q)w*9>(Q)h*16)a=h*16/9;
 else b=w*9/16;
 if(a>3840){a=3840;b=2160;}
 return (Screen){a,b,(w-a)/2,(h-b)/2};
}
static int screenX,screenY,borderless=1;
static void applyScreen(int w,int h){
 Screen r=fitScreen(w,h);scrW=r.w;scrH=r.h;screenX=r.x;screenY=r.y;
}
static void growSurface(U t,int index,int w,int h){
 int z=index==8;
 bind(index,t);
 TexImage2D(3553,0,z?33190:index==6?34842:6408,w,h,0,z?6402:6408,z?5125:5121,0);
}
static void sizeSurface(Target *t,U glass,int w,int h){
 if(t->w==w&&t->h==h)return;
 t->w=w;t->h=h;
 growSurface(t->col,6,w,h);growSurface(t->depthID,8,w,h);growSurface(glass,5,w,h);
 BindFramebuffer(36160,t->fb);
 if(CheckFramebufferStatus(36160)!=36053||GetError())fail("Cannot resize the game surface.");
 BindFramebuffer(36160,0);
}
