/* Native Win64 desktop host for the original standalone Beach Road prototype.
   Build with build.sh. Uses OpenGL, local file I/O and optional Windows speech. */
#include "sim.c"
typedef void* Handle;
typedef unsigned short S;
typedef long long I;
typedef struct {int x,y;} Point;
typedef struct {int x0,y0,x1,y1;} Rect;
typedef struct {Handle hwnd; U kind; Q wp; I lp; U time;Point pos;U priv;} Message;
typedef struct {U size,style;I (*fn)(Handle,U,Q,I);int cl,win;Handle app,icon,cursor,brush;const char *menu,*name;Handle mini;} WinClass;
typedef struct {S size,ver;U flags;B type,bits,extra[13],depth,stencil,aux,layer,reserved;U layerMask,visible,damage;} Format;
_Static_assert(sizeof(WinClass)==80&&sizeof(Message)==48&&sizeof(Format)==40,"Windows 64 ABI");
extern void ExitProcess(int),Sleep(U);
extern Handle GetModuleHandleA(const char*),GetProcAddress(Handle,const char*);
extern U GetModuleFileNameW(Handle,S*,U);
extern int SetCurrentDirectoryW(const S*),QueryPerformanceCounter(I*),QueryPerformanceFrequency(I*);
extern int MessageBoxA(Handle,const char*,const char*,U),ShowWindow(Handle,int),PeekMessageA(Message*,Handle,U,U,U),TranslateMessage(Message*),GetSystemMetrics(int),GetCursorPos(Point*),SetCursorPos(int,int),ClientToScreen(Handle,Point*),GetClientRect(Handle,Rect*),SetProcessDPIAware(void),AdjustWindowRect(Rect*,U,int);
extern I DefWindowProcA(Handle,U,Q,I),DispatchMessageA(Message*);
extern S RegisterClassExA(WinClass*);
extern Handle CreateWindowExA(U,const char*,const char*,U,int,int,int,int,Handle,Handle,Handle,void*),GetDC(Handle),GetForegroundWindow(void),SetCursor(Handle);
extern int ChoosePixelFormat(Handle,const Format*),SetPixelFormat(Handle,int,const Format*),SwapBuffers(Handle);
extern Handle wglCreateContext(Handle),wglGetProcAddress(const char*);
extern int wglMakeCurrent(Handle,Handle);
extern int CoInitializeEx(Handle,U),CoCreateInstance(const void*,Handle,U,const void*,void**);
extern void CoUninitialize(void);
extern int PlaySoundA(const char*,Handle,U);
extern Handle fopen(const char*,const char*);
extern int fclose(Handle),fflush(Handle);
extern Q fread(void*,Q,Q,Handle),fwrite(const void*,Q,Q,Handle);
extern int MoveFileExA(const char*,const char*,U);
static Handle window,dc,libGL;static B data[FILESIZE];static S path[32768];
static void fail(const char *s){MessageBoxA(window,s,"FRIENDS | Beach Road",16);ExitProcess(1);}
static void*proc(const char *n){
 Handle p=GetProcAddress(libGL,n);if(!p)p=wglGetProcAddress(n);
 return (I)p>3?p:0;
}
#include "render.c"
#include "ui.c"
static void saveGame(void){
 if(!dirty)return;
 Handle f=fopen("Eight.tmp","wb");
 int ok=0;
 if(f){ok=fwrite(&g,1,sizeof(g),f)==sizeof(g);if(ok&&g.press.proof)ok=fwrite(exposedPrint,1,sizeof(exposedPrint),f)==sizeof(exposedPrint);if(fclose(f))ok=0;}
 if(ok&&MoveFileExA("Eight.tmp","Eight.sav",9))dirty=0;
 else notify("Save failed. Extract the game into a writable folder.");
}
static void loadGame(void){
 startOpening();
 Handle f=fopen("Eight.sav","rb");if(!f)return;
 Save s={0};
 U before=sizeof(s)-sizeof(Reunion);
 U bytes=(U)fread(&s,1,before,f);
 if(bytes==before&&s.magic==g.magic)bytes+=(U)fread(&s.last,1,sizeof(s.last),f);
 else if(bytes==before&&s.magic==0x5150533){s.magic=g.magic;bytes=sizeof(s);}
 if(bytes==sizeof(s)&&s.magic==g.magic&&s.press.proof){
  if(fread(exposedPrint,1,sizeof(exposedPrint),f)!=sizeof(exposedPrint)||proofSum()!=s.press.proof)s.press.proof=0;
 }
 fclose(f);
 U previous=before-sizeof(PressJob);
 int full=bytes==sizeof(s)&&s.magic==g.magic;
 if(bytes==previous&&s.magic==0x5150532){s.magic=g.magic;full=1;}
 if(bytes==previous-8&&s.magic==0x5150531){s.magic=g.magic;full=1;}
 if(bytes==previous-8-sizeof(Beginning)&&s.magic==0x5150530){s.magic=g.magic;full=1;}
 if(bytes==previous-8-sizeof(Beginning)-sizeof(Car)&&s.magic==0x5150529){
  s.roadster=g.roadster;s.magic=g.magic;full=1;
 }
 int ok=full&&valid(&s);
 if(ok){g=s;rejoinStreet();ground=player()->z;viewBlend=(float)g.view;started=1;dirty=0;}
}
typedef struct {U a;S b,c;B tail[8];} Guid;
/* Standard ISpVoice interface. Text cues always work when speech is absent. */
typedef struct {void* unknown[2];U (*Release)(void*);void* inherited[17];int (*Speak)(void*,const S*,U,U*);} SpeechMethods;
typedef struct {SpeechMethods *methods;} Speech;
static Speech *sp;static int com;
static void voiceInit(void){
 static const Guid cls={0x96749377,0x3391,0x11d2,{0x9e,0xe3,0x00,0xc0,0x4f,0x79,0x73,0x96}};
 static const Guid iid={0x6c44df74,0x72b9,0x4992,{0xa1,0xec,0xef,0x99,0x6e,0x04,0x22,0xd4}};
 com=CoInitializeEx(0,2)>=0;
 if(com&&CoCreateInstance(&cls,0,1,&iid,(void**)&sp)<0)sp=0;
}
static void speak(const char* msg){
 if(!sp)return;
 S text[240];int i=0;
 if(!muted&&msg)while(msg[i]&&i<239){text[i]=(S)(B)msg[i];i++;}
 text[i]=0;
 sp->methods->Speak(sp,text,1|2|16,0);
}
static struct Tone {U riff,len,wave,fmt,sz;S pcm,ch;U rate,bytes;S align,bits;U dat,size;short samples[9600];} tonesFX[2];
static void sounds(void){
 for(int k=0;k<2;k++){
  struct Tone* t=tonesFX+k;int n=k?9000:2600;
  t->riff=0x46464952;t->len=36+n*2;t->wave=0x45564157;t->fmt=0x20746d66;t->sz=16;t->pcm=1;t->ch=1;t->rate=24000;t->bytes=48000;t->align=2;t->bits=16;t->dat=0x61746164;t->size=n*2;
  for(int i=0;i<n;i++){
   float a=(float)i/n,x=i*(TAU/24000);
   t->samples[i]=(short)((k?2200*(sn(x*587)+sn(x*880)):2048*sn(x*(140-a*62)))*(1-a)*(1-a));
  }
 }
}
static void sound(int k){
 if(muted)return;
 if(k==3){speak(notice);return;}
 PlaySoundA((const char*)(tonesFX+(k==2)),0,1|2|4|0x10);
}
extern I SetWindowLongPtrA(Handle,int,I);
extern int SetWindowPos(Handle,Handle,int,int,int,int,U);
static int focus,requestMode;
#define FULL_STYLE 0x80000000U
#define DESK_STYLE 0x00CA0000U
static void switchDisplay(void){
 int sw=GetSystemMetrics(0),sh=GetSystemMetrics(1),next=!borderless;
 Screen desk=fitScreen(sw*5/6,sh*5/6);
 U style=next?FULL_STYLE:DESK_STYLE;
 Rect box={0,0,next?sw:desk.w,next?sh:desk.h};
 if(!next&&!AdjustWindowRect(&box,style,0))return;
 int w=box.x1-box.x0,h=box.y1-box.y0;
 I before=SetWindowLongPtrA(window,-16,(I)(style|0x10000000U));
 if(!before)return;
 if(!SetWindowPos(window,0,(sw-w)/2,(sh-h)/2,w,h,0x0034)){
  SetWindowLongPtrA(window,-16,before);return;
 }
 borderless=next;
}
static Point anchor(void){Rect r={0};GetClientRect(window,&r);Point p={r.x1/2,r.y1/2};ClientToScreen(window,&p);return p;}
static void warp(void){Point p=anchor();SetCursorPos(p.x,p.y);}
static I events(Handle h,U m,Q w,I l){
 if(m==16||m==2){quitFlag=1;return 0;}
 if(m==7){focus=1;return 0;}
 if(m==8){focus=0;pauseGame=1;journal=confirmStory=0;decision=boardOpen=phone=mapOpen=jobCard=viewfinder=exposePrint=0;for(int i=0;i<256;i++)key[i]=0;return 0;}
 if(m==0x200||m==0x20){if(!pauseGame&&focus){SetCursor(0);return 1;}}
 if(m==0x20A){if(inspectCar>=0)return 0;g.zoom=bound(g.zoom-.36f*(short)(w>>16)/120,1.45f,6);return 0;}
 if(m==0x101&&w<256){key[w]=0;return 0;}
 if(m==0x100&&w<256){
  if(!key[w]&&!(l&(1LL<<30))){
   if(w==122){requestMode^=1;key[w]=1;return 0;}
   int previous=talk,j=lineNo;float oldCooldown=0;int who=npcNear();if(who>=0)oldCooldown=cooldown[who];
   int prior=pauseGame,beat=g.begin.step,tries=g.begin.tries;press((int)w);
   if(g.begin.step&&!pauseGame&&(beat!=g.begin.step||prior||tries!=g.begin.tries))speak(cue());
   if(!g.begin.step&&beat)speak(0);
   if(talk>=0&&(talk!=previous||lineNo!=j))speak(dialogue(talk,lineNo));
   if(w=='L'&&muted)speak(0);
   if(who>=0&&oldCooldown<cooldown[who]&&talk<0)speak(notice);
   if(prior&&!pauseGame)warp();
  }
  key[w]=1;return 0;
 }
 return DefWindowProcA(h,m,w,l);
}
static void frameMouse(void){
 if(!focus||pauseGame||GetForegroundWindow()!=window)return;
 if(journal||inspectCar>=0||decision||boardOpen||mapOpen||phone||talk>=0||g.flight>0){warp();return;}
 Point p,at=anchor();
 if(!GetCursorPos(&p))return;
 if(g.drive)carLook=bound(carLook+(p.x-at.x)*mouseGain,-1.15f,1.15f);
 else {viewTurn=bound(viewTurn+mouseGain*(p.x-at.x),-1.1f,1.1f);carLook=0;}
 viewLift=bound(viewLift-mouseGain*.82f*(p.y-at.y),-.5f,.5f);
 SetCursorPos(at.x,at.y);
}
static void host(void){
 U n=GetModuleFileNameW(0,path,32768);
 while(n&&path[n-1]!=92)n--;
 if(n){path[n]=0;SetCurrentDirectoryW(path);}
 Handle f=fopen("Beach.dat","rb");if(!f||fread(data,1,FILESIZE,f)!=FILESIZE)fail("Extract the full ZIP first. Beach.dat must be next to FRIENDS.exe.");
 fclose(f);
 SetProcessDPIAware();
 Handle app=GetModuleHandleA(0);WinClass wc={0};wc.size=sizeof(wc);wc.style=0x20;wc.fn=events;wc.app=app;wc.name="FriendsInternal";
 if(!RegisterClassExA(&wc))fail("Cannot register the game window.");
 int sw=GetSystemMetrics(0),sh=GetSystemMetrics(1);
 applyScreen(sw,sh);
 // At 1440p and above, start with one native-resolution sample. F8 still
 // enables four samples per output pixel on demand.
 if(scrH>1080)superSample=0;
 window=CreateWindowExA(0,wc.name,"FRIENDS  -  Sunday at Eight",FULL_STYLE,0,0,sw,sh,0,0,app,0);
 if(!window)fail("Cannot open the game window.");
 dc=GetDC(window);Format fmt={0};fmt.size=40;fmt.ver=1;fmt.flags=0x25;fmt.bits=32;fmt.depth=24;
 int pixel=ChoosePixelFormat(dc,&fmt);
 if(pixel<=0||!SetPixelFormat(dc,pixel,&fmt))fail("Cannot set up the display pixel format.");
 Handle gl=wglCreateContext(dc);if(!gl||!wglMakeCurrent(dc,gl))fail("An OpenGL 3.3 desktop graphics driver is required.");
 libGL=GetModuleHandleA("opengl32.dll");
 initGL(data);loadGame();climate(0,-1,0);citizens(0);sounds();voiceInit();
 ShowWindow(window,5);focus=1;
 int (*swapInterval)(int)=proc("wglSwapIntervalEXT");if(swapInterval)swapInterval(1);
 I freq,last,now;QueryPerformanceFrequency(&freq);QueryPerformanceCounter(&last);
 Message msg;float timer=0;
 while(!quitFlag){
  while(PeekMessageA(&msg,0,0,0,1)){TranslateMessage(&msg);DispatchMessageA(&msg);}
  if(quitFlag)break;
  QueryPerformanceCounter(&now);float dt=bound((float)((double)(now-last)/freq),.0002f,.10f);last=now;
  if(focus){
   if(requestMode){requestMode=0;switchDisplay();warp();}
   Rect client={0};
   if(!GetClientRect(window,&client)||client.x1<16||client.y1<9){Sleep(30);continue;}
   applyScreen(client.x1,client.y1);
   int prevScene=talk,prevLine=lineNo;frameMouse();float left=dt;
   while(left>0){float step=minf(left,1.f/100);tick(step);left-=step;}
   if(talk>=0&&(prevScene!=talk||prevLine!=lineNo))speak(dialogue(talk,lineNo));
   render(dt);hud();SwapBuffers(dc);
   if(pauseGame)Sleep(37);else{timer+=dt;if(timer>14){saveGame();timer=0;}}
  }else Sleep(60);
 }
 saveGame();
 if(sp)sp->methods->Release(sp);
 if(com)CoUninitialize();
 ExitProcess(0);
}
void start(void){host();}
