/* Story states persist in the same save as the balances and locations. */
static const char* tasks[]={
 "Meet at Mani's tea stall","Collect your college photo","Buy the three plane tickets","Meet the driver near the sea",
 "Rescue the photo on the deck","Check bags at counter 01","Show the boarding passes","Meet under the gate sign",
 "Board your flight at gate 08","Pick up your suitcase","Find the taxi exit","Choose a room and sign","Answer the Sunday call","Leave for work at the front door",
 "Meet your team lead","Check records at desk 01","Ask dispatch at desk 02","Give your answer at desk 03","First shift complete","Return to Mani's for tea","Same table. Sunday. Eight."};
static const char* story[][3]={
 {"Mani: Three passes. Three jobs. Three teas on the house.","Gopal: Uncle, keep this table for us on Sundays.","Amal: You owe him a pen and now you want the table?"},
 {"I printed an extra copy. Look at the back.","Rohit: Someone wrote 'Same table. Sunday. Eight.'","Gopal: That one's for Mani. Don't fold it."},
 {"Three cities. The companies cover everything except Rs 1,500 each.","Amal: Same as the entry fee on our old board.","Rohit: Last time we could just put the pieces back."},
 {"Driver: Bags in the back. We'll make it before the rain.","Gopal: Who left the photo on the roof?","Amal: There! On the deck, by the railing!"},
 {"Rohit: Still got all three of us in the frame.","Driver: I'll leave it with Mani on the way back.","Gopal: Take a picture of it there. So we know."},
 {"Counter 01: One suitcase each. Put them on the belt.","Rohit: Yours is heavier than mine. What did you pack?","Gopal: The board. Don't tell my mother."},
 {"Officer: All three of you together?","Amal: Only up to the gates.","Officer: Take your bags. Gate eight is straight ahead."},
 {"Amal: Don't say we'll call every day. We won't.","Rohit: Then once a week. Even if there's nothing to say.","Gopal: Sunday at eight. If you're late, you pay rent."},
 {"Final call for boarding. Have your pass ready.","Rohit: I was going to say something clever.","Gopal: Just look back once. I'll still be here."},
 {"The last suitcase on the belt. One wheel sticks.","A picture arrives in the group chat.","Mani has put three cups beside the photo."},
 {"Driver: First time here? The company sent me.","Two rooms are open. Shared on the left. Private on the right.","Pay only after you see the place. I'll wait outside."},
 {"Landlord: That's one night. Tomorrow we talk about the deposit.","The key sticks. Lift the handle a little.","Your phone lights up on the table. Sunday, eight o'clock."},
 {"Gopal: You're late. Pay up.","Amal: He was looking for a table big enough for three.","Rohit: Put the phone by the board. Let me hear the dice."}
};
static const char *cities[]={"Bengaluru","Pune","Hyderabad"};
static const char *morningPlan[]={"Tomorrow: 09:00  /  Meet Vikram at the software office","Tomorrow: 09:00  /  Report to the shift supervisor","Tomorrow: 09:00  /  A missed delivery at the depot"};
enum {STREET,DEPARTURES,ARRIVALS,ROOM,WORK};
static const float heights[]={1.75f,1.75f,1.80f,1.58f,1.71f,1.78f,1.66f,1.74f,1.82f,1.61f,1.73f,1.68f,1.71f,1.83f,1.57f,1.59f};
static const float breadth[]={.943f,.903f,1.08f,.838f,1.02f,1.045f,.91f,1.185f,.936f,.88f,.944f,1.094f,.87f,1.051f,.99f,.953f};
static const float roof[]={2.04f,1.465f,1.535f,1.743f,2.03f,1.348f};
static const float halfLen[]={1.405f,2.235f,1.865f,2.27f,2.395f,2.155f};
static const float halfWid[]={.773f,.89f,.84f,.933f,.925f,.925f};
static const float axle[]={.85f,1.325f,1.205f,1.365f,1.465f,1.31f};
static const float radiusWheel[]={.316f,.317f,.295f,.355f,.333f,.322f};
static float deck(float x,float y){
 if(y<34.19f||y>36.65f||x< -6.5f||x>-.6f)return 0;
 if(x< -2)return 1.01f;
 return .09f+.182f*(4-(int)((x+2)/.35f))+.048f;
}
static float support(float x,float y){
 if(g.zone)return 0;
 float z=floorZ(x,y);
 for(int i=0;i<5;i++)if(ab(x-benches[i][0])<.39f&&ab(y-benches[i][1])<.96f)z=.613f;
 return maxf(z,deck(x,y));
}
static int interiorSolid(float x,float y,float pad){
 float a=ab(x);
 if(g.zone==WORK){
  if(a>7.17f-pad||ab(y)>8.54f-pad)return 1;
  if(a>4.71f-pad&&y< -1.26f+pad)return 1;
  if(a<1.59f+pad&&ab(y-6.37f)<.63f+pad)return 1;
  if(ab(a-4)<1.59f+pad&&ab(y-1.55f)<.63f+pad)return 1;
  if(length2(a-4,y-2.87f)<.29f+pad||length2(a,y-7.7f)<.32f+pad)return 1;
  return 0;
 }
 if(g.zone==ROOM){
  if(a>7.21f-pad||ab(y)>8.73f-pad)return 1;
  if(a<.09f+pad&&y>2.24f-pad)return 1;
  if(ab(a-4.55f)<1.5f+pad&&ab(y-6.88f)<.76f+pad)return 1;
  if(ab(a-4.55f)<1.15f+pad&&ab(y+3)<1.62f+pad)return 1;
  if(a>6.72f-pad&&ab(y+4.2f)<2.17f+pad)return 1;
  return a<.97f+pad&&ab(y-.12f)<.62f+pad;
 }
 if(a>10.02f-pad||y< -19.92f+pad||y>20.68f-pad)return 1;
 if(g.zone==ARRIVALS)return a<6.55f+pad&&ab(y-1)<1.56f+pad;
 if(ab(a-6)<2.89f+pad&&ab(y+9)<.58f+pad)return 1;
 if(a>4.98f-pad&&ab(y+5)<.28f+pad)return 1;
 if(a>.99f-pad&&ab(y+2)<.49f+pad)return 1;
 for(int k=0;k<3;k++)if(ab(a-6)<2.55f+pad&&ab(y-(k==0?4:k==1?9:13))<.424f+pad)return 1;
 return 0;
}
static const char *dialogue(int stage,int line){
 if(stage==21){
  if(line==0)return "Bookseller: Mani left this old account book for you. It's his last shift tonight.";
  if(line==1)return "Bookseller: Three teas every Sunday, paid in advance. Look who signed for them.";
  return "Bookseller: He did. Take it to Madras Press before the power goes. They'll bind it for you.";
 }
 if(stage==22){
  if(line==0)return g.last.late?"Printer: Power's out. Give me the thread. My father taught me to bind by hand.":"Printer: Just in time. That's the last book through the machine tonight.";
  if(line==1)return g.photoLost?"Printer: Even with the rain stains, his handwriting is clear. Keep the original?":"Printer: That's the photo I printed six months ago. There's space for a dedication.";
  return "Printer: What do you want him to read when he opens it?";
 }
 if(stage==0&&line==2&&g.begin.peek)return "Amal: You tried to borrow his answer. Now you want his table?";
 if(stage==2&&line==1&&g.board.turn>=3)return "Amal: Fifteen hundred each. Anyone else remember that exam question?";
 if(stage==19){
  if(line==0&&g.last.dedication==1)return g.photoLost?"Mani: Even the ink stains are here. You kept the pages I was going to throw away.":"Mani: This belongs on my wall. My first customers to pay a bill with a thank-you.";
  if(line==0&&g.last.dedication==2)return g.photoLost?"Mani: Four cups next Sunday? Write my name in ink. I want the chair by the window.":"Mani: Take the photo off the wall. Four cups next Sunday. This time I'm sitting down.";
  if(line==0)return g.photoLost?"Mani: The rain took the ink. I kept the handwriting on the back.":"Mani: Six months on my wall. Today the three of you finally match the photo.";
  if(line==1)return g.trust==3?"Amal: We made every call. I still forgot how loud you two are.":g.trust>0?"Amal: I kept a seat for the one who missed the call.":"Amal: We stopped calling. I missed you. I should have said so.";
  if(g.last.dedication)return g.last.dedication==1?"Gopal: The last page is blank, Uncle. Write your first day off. We'll come with you.":"Gopal: Three players and a banker. Uncle, you're the only one we trust with the money.";
  return excellent()==3?"Gopal: All three got paid in full. So why am I buying tea again?":"Gopal: We can talk about work later. Rohit, your turn. Roll.";
 }
 if(stage==13)return line==0?morningPlan[g.index]:line==1?(g.missed?"No new messages. You owe the others a call.":"Amal sent three alarms. One for each of you."):"Monday morning. The staff bus pulls up outside.";
 if(stage==14)return line==0?briefing[g.index]:line==1?"Start with the record on the left, then check with dispatch.":"Come back here when you have both sides.";
 if(stage==15)return line==0?"A handwritten note is clipped to a printout.":line==1?records[g.index]:"You save the note on your phone.";
 if(stage==16)return line==0?"Dispatch: I was on duty. Here's what happened.":line==1?dispatch[g.index]:"Both notes are on your phone. Return to the team lead.";

 if(stage==4&&g.photoLost)return ((const char*[]){"The ink has run down the middle. The faces are still there.","Amal: I'll ring the print shop when we land.","Driver: Leave it with me. Mani has a hair dryer."})[line];
 if(stage==9&&line==2&&g.photoLost)return "Mani hung the damaged print up anyway. Three cups below.";
 if(stage==11&&line==0)return g.rent==350?"Shared room. Rs 350 paid. Your flatmate works nights.":g.rent==580?"Private room. Rs 580 paid. It's quiet in here.":"Mani has arranged tonight on credit. Rs 350 due tomorrow.";
 if(stage==12&&g.missed)return ((const char*[]){"You let it ring. The room falls quiet.","Amal: At least tell us you got there.","Gopal: I'll leave the board open. Call when you're ready."})[line];
 if(stage==12&&line==0&&g.rent==0)return "Gopal: Mani says you're short. We'll work it out tomorrow.";
 return stage>=0&&stage<COUNT(story)&&line>=0&&line<3?story[stage][line]:"";
}
static const char *districtName(void){
 if(g.zone==WORK)return jobs[g.index];
 return g.zone==DEPARTURES?"CHENNAI   /   DEPARTURES":g.zone==ARRIVALS?"ARRIVALS    /    BAGGAGE":g.zone==ROOM?(g.stage==11?"SATURDAY    /    FIRST NIGHT":"SUNDAY    /    20:00"):"CHENNAI   /   BEACH ROAD";
}
static float cutTime;
static int phone,hideHUD;
static void stepMotionOff(void){
 vx=vy=viewTurn=viewLift=0;carLook=0;sitting=-1;
 Person*p=player();p->speed=p->swing=p->vz=p->climb=0;p->z=support(p->x,p->y);ground=p->z;
}
static void arrive(int zone,float x,float y,float hours){
 pin=mapCursor=-1;closeLens=tracking=0;g.zone=zone;g.drive=0;g.yaw=0;g.pitch=-.105f;phone=0;mapOpen=0;
 for(int i=0;i<3;i++){
  Person*p=&g.p[i];p->x=x+(i==g.index?0:((i+3-g.index)%3==1?-2.1f:2.1f));
  p->y=y-(i==g.index?0:1.26f);p->z=p->vz=p->speed=p->climb=p->swing=0;p->a=0;
 }
 stepMotionOff();g.time+=hours;g.hours+=hours;cutTime=2.45f;
 if(zone==STREET)district();
}
static void nextScene(void){
 pin=-1;g.stage++;
 if(g.stage==20&&g.playedOpening){
  hideHUD=0;g.begin.step=BACK_HOME;g.begin.elapsed=0;
  viewTurn=viewLift=0;stepMotionOff();
 }
 if(g.stage==3)for(int i=0;i<3;i++)g.p[i].money-=1500;
 if(g.stage==4){g.timer=23;g.weather=1;g.wet=1;notify("The wind took our photograph! Get up onto the deck.");}
 if(g.stage==5){arrive(DEPARTURES,0,-17,1.15f);g.weather=0;}
 if(g.stage==7){
  for(int j=0;j<3;j++)if(j!=g.index){
   g.p[j].x=(j+3-g.index)%3==1?-1.44f:1.44f;g.p[j].y=14.5f;g.p[j].a=g.p[j].x>0?-2.25f:2.25f;
  }
 }
 if(g.stage==8){g.gateTime=g.time;g.gateHours=g.hours;}
 if(g.stage==9){arrive(ARRIVALS,0,-15,1.42f);g.flight=20;cutTime=0;}
 if(g.stage==11)arrive(ROOM,0,-6.75f,.39f);
 if(g.stage==12){
  float delay=44.f-wrap(g.time,24);if(delay>24&&wrap(g.time,24)<12)delay-=24;
  for(int i=0;i<3;i++){g.p[i].energy=90;g.p[i].soaked=0;for(int j=0;j<7;j++)g.p[i].wetPart[j]=0;}
  g.time+=delay;g.hours+=delay;cutTime=1.8f;
 }
 if(g.stage==13){g.trust+=g.missed?-1:1;cutTime=1.65f;}
 if(g.stage==14){
  float hours=9-wrap(g.time,24);if(hours<=0)hours+=24;
  arrive(WORK,0,-6.8f,hours);player()->energy=90;player()->food=82;player()->water=89;
 }
 noticeTime=0;dirty=1;sound(2);saveGame();
}
/* Each remaining friend starts on the same Saturday. Keep the other
   routes' balances and choices, as well as the shared board state. */
static void otherFlight(int friendIndex){
 if(g.wages[friendIndex]){notify("That first shift is complete. Open P for the group record.");return;}
 g.index=friendIndex;g.time=g.gateTime;g.hours=g.gateHours;
 g.stage=8;g.missed=g.rent=g.success=g.bonus=0;g.weather=0;
 g.view=0;viewBlend=0;noticeTime=0;g.p[friendIndex].energy=83;
 nextScene();
}
static void homecoming(void){
 if(completed()==3){
  g.stage=19;g.last=(Reunion){.part=1};
  arrive(STREET,-5.15f,0,24+17.82f-wrap(g.time,24));
  g.time=17.82f;
  g.weather=1;
  for(int i=0;i<3;i++){
   Person* f=&g.p[i];f->water=f->food=f->energy=92;
   if(i!=g.index){f->x=-9.4f;f->y=((i-g.index+3)%3==1?1.18f:-1.18f);f->z=.137f;f->a=PI*.5f;}
  }
  g.yaw=PI*.5f;player()->a=g.yaw;
 }else arrive(STREET,0,-10,13);
 dirty=1;saveGame();
}
#include "assignment.h"
static int hasTarget(void){return runningJob()||g.stage<18||g.stage==19;}
static void goal(float*x,float*y){
 if(runningJob()){jobGoal(x,y);return;}
 static const float coords[][2]={{-10.35f,0},{-10.35f,27},{10.35f,27},{2.85f,32},{-4.3f,35.31f},{-5.23f,-10.36f},{0,-3.14f},{0,13.65f},{4,19.67f},{0,-1.43f},{0,19.5f},{-4.55f,5.37f},{0,-1.1f},{0,-7.72f},{0,5.02f},{-4,.11f},{4,.11f},{0,5.02f},{0,0}};
 if(g.stage==19&&g.last.part==1){*x=10.35f;*y=-27;return;}
 if(g.stage==19&&g.last.part==2){*x=-10.35f;*y=27;return;}
 if(g.stage>=19){*x=-10.35f;*y=0;return;}
 *x=coords[g.stage][0];*y=coords[g.stage][1];
 if(g.stage==11&&player()->x>0)*x=4.55f;
}
