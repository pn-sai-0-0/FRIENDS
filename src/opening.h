/* Play on the board is separate from spending the first pay advance.
   Every choice is persistent. The live die generator is shared with O. */

static int inFlat(void){return physicalBoard()||(g.begin.step>0&&g.begin.step<=IMAGINE)||g.begin.step>=BACK_HOME;}
static int atTable(void){return length2(g.begin.x,g.begin.y-1.72f)<1.71f;}
static const char* chapter(void){
 if(g.begin.step>=BACK_HOME)return "CHENNAI    /    BACK AT THE TABLE";
 return inFlat()?"CHENNAI    /    AGE 16":g.begin.step<=HAND_IN?"FINAL SEMESTER    /    LAST EXAM":g.begin.step==MARKS?"12 DAYS LATER    /    RESULTS":"FRIDAY    /    THREE OFFERS";
}
static const char* cue(void){
 Beginning*p=&g.begin;
 switch(p->step){
 case TV:return "Amma    You've been at that screen all afternoon. Off. All three of you.";
 case TO_TABLE:return "Gopal    She said no video games. She didn't say anything about this one.";
 case BUY_IN:return "Amal    Fifteen hundred each to start. Rohit, keep your own accounts this time.";
 case ROLL_ONE:return "Rohit    What if the pieces were us? Where do we go after college?";
 case ROLL_TWO:return "Amal    First we have to pass. You've seen Gopal's attendance.";
 case ROLL_THREE:return "Gopal    Then imagine I actually studied. Here, my turn.";
 case IMAGINE:return "Rohit    It's our last exam. Five minutes left. One answer missing.";
 case EXAM:return "Gopal whispers    Psst. Rohit. Last one. What did you get?";
 case ANSWER:return p->tries?"Three equal shares. Multiply your answer by three and check the total.":p->peek?"Invigilator    Eyes on your own paper. Both of you.":"Rohit    I haven't finished either. Work it out.";
 case HAND_IN:return p->peek?"Rohit    Didn't even see his paper. Got there in the end.":"Rohit    One answer each. We can compare outside.";
 case MARKS:return "Amal    Stop looking at my number. Check yours. All three of us passed!";
 case OFFER_R:return "Rohit    Bengaluru. The AI team. I'll save up for my master's.";
 case OFFER_A:return "Amal    Pune. I'll take the shift job and keep training for the Army.";
 case OFFER_G:return "Gopal    Hyderabad. Wait. Who's going to tell Mani we won't be at tea tomorrow?";
 case LEAVE:return "Rohit    We will. Saturday at five. One more evening before our flights.";
 case BACK_HOME:return g.photoLost?"Gopal    Wait. You let our photo get soaked? Give it here. I'll draw us back in.":"Gopal    You made us wait six months for tea? We live two doors apart.";
 case REMEMBER:
  if(g.last.dedication==2)return "Amal    We forgot something. Anyone who waits for you that long is already a friend.";
  return g.trust<1?"Amal    When the calls stopped, I kept waiting for one of you to ring first.":"Amal    We made time for each other. Even when all we did was listen to the dice.";
 case DECIDE_HOME:return "Amma    Dinner!    Gopal    If we pack up now, who remembers where we were?";
 case ANSWER_HOME:return g.promise==1?"Rohit    One last turn. You two set the plates. I'll bring the board.":"Rohit    Leave the pieces. We can start right here next Sunday. Eight sharp.";
 default:return "";
 }
}
static void startOpening(void){
 fresh();g.begin=(Beginning){.step=TV,.x=0,.y=-2.56f};
}
static void nextBeat(int s){
 Beginning *p=&g.begin;p->step=s;p->elapsed=0;viewTurn=viewLift=0;
 if(!s){stepMotionOff();cutTime=1.36f;noticeTime=0;}
 dirty=1;saveGame();
}
static void openingKey(int k){
 Beginning *p=&g.begin;int s=p->step;
 if(k=='K'&&s<BACK_HOME){hideHUD=0;g.playedOpening=1;nextBeat(0);return;}
 if(s==DECIDE_HOME){
  if(k!='1'&&k!='2')return;
  g.promise=k-'0';nextBeat(ANSWER_HOME);return;
 }
 if(s==ANSWER_HOME&&(k=='E'||k==13)){
  nextBeat(0);
  if(g.promise==1)prepareTable();
  return;
 }
 if(k=='L'){muted=!muted;return;}
 if(k==117){hideHUD^=1;return;}
 int go=k=='E'||k==13;
 if(s==TO_TABLE&&(!go||!atTable()))return;
 if(s==EXAM){
  if(k!='1'&&k!='2')return;
  p->peek=k=='1';
 }else if(s==ANSWER){
  if((p->peek&&!p->tries&&p->elapsed<2.1f)||k<'1'||k>'3')return;
  if(k!='2'){p->tries=1;p->elapsed=0;dirty=1;saveGame();return;}
 }else if(!go&&!(k==32&&s>=ROLL_ONE&&s<=ROLL_THREE))return;
 if(s==BUY_IN){
  prepareTable();boardOpen=0;
  for(int j=0;j<3;j++)g.board.cash[j]-=1500;
 }else if(s>=ROLL_ONE&&s<=ROLL_THREE){
  if(s>ROLL_ONE&&p->elapsed<1.53f)return;
  /* Commit the roll and the story transition atomically. Purchases stay
     optional when the friends resume the board on the Sunday call. */
  Board *b=&g.board;int who=s-ROLL_ONE;
  b->d1=die(b);b->d2=die(b);b->at[who]=b->d1+b->d2;
  b->income=0;
  if(b->at[who]==5)b->income=-450;
  if(b->at[who]==7)b->income=1250;
  if(b->at[who]==9)b->income=-250;
  b->cash[who]+=b->income;b->turn++;
 }else if(s==IMAGINE&&p->elapsed<1.53f)return;
 if(s==LEAVE)g.playedOpening=1;
 sound(2);nextBeat(s==LEAVE?0:s+1);
}
static int flatFree(float x,float y){
 if(ab(x)>2.55f||y< -2.86f||y>2.79f)return 0;
 if(ab(x)<1.11f&&y>.84f&&y<2.61f)return 0;
 if(ab(x)>1.81f&&y<.05f)return 0;
 if(ab(ab(x)-1.21f)<.58f&&ab(y-1.72f)<.68f)return 0;
 return 1;
}
static void openingTick(float dt){
 Beginning *p=&g.begin;p->elapsed=minf(120,p->elapsed+dt);
 clockT+=dt;dirty=1;
 if(p->step!=TO_TABLE){viewTurn=viewLift=0;return;}
 float dx=viewTurn*sat(dt*29),dz=viewLift*sat(dt*29);
 viewTurn-=dx;viewLift-=dz;
 p->yaw=turn(0,p->yaw+dx+dt*1.94f*(key[39]-key[37]),4);
 p->pitch=bound(p->pitch+dz+dt*1.45f*(key[38]-key[40]),-1.23f,.92f);
 float f=key['W']-key['S'],r=key['D']-key['A'];
 float pace=1.83f*dt/maxf(1,length2(f,r)),a=p->yaw;
 float x=p->x+pace*(f*sn(a)+r*cs(a)),y=p->y+pace*(f*cs(a)-r*sn(a));
 if(flatFree(x,p->y))p->x=x;
 if(flatFree(p->x,y))p->y=y;
}
