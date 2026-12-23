static void openingUI(void){
 if(hideHUD)return;
 Beginning *p=&g.begin;char msg[180];int s=p->step;
 rect(27,25,433,51,K,.92f);rect(27,25,4,51,O,1);label(48,41,16,W,1,chapter());
 rect(1020,25,234,51,K,.87f);label(1040,41,15,T,1,s>=BACK_HOME?"F2    Your story":"K   Skip to Beach Road");
 const char *act="E    Continue";
 switch(s){
 case DECIDE_HOME:act="1    One more turn together          2    Keep our places for Sunday";break;
 case ANSWER_HOME:act=g.promise==1?"E    Back to the board":"E    Return to Beach Road";break;
 case TV:act="E    Switch off the television";break;
 case TO_TABLE:act=atTable()?"E    Join Amal and Gopal":"W A S D    Walk to the table        Mouse    Look around";break;
 case BUY_IN:act="E    Pay Rs 1,500 each in play money";break;
 case ROLL_ONE:act="SPACE    Roll for Rohit";break;
 case ROLL_TWO:act="SPACE    Roll for Amal";break;
 case ROLL_THREE:act="SPACE    Roll for Gopal";break;
 case IMAGINE:act="E    Imagine the last exam";break;
 case EXAM:act="1    Try to read Gopal's answer        2    Solve it yourself";break;
 case ANSWER:act="1    Rs 500                  2    Rs 1,500                  3    Rs 4,500";break;
 case HAND_IN:act="E    Hand in your paper";break;
 case MARKS:act="E    Read the job offers";break;
 case LEAVE:act="E    Meet at Mani's";break;
 }
 if(s==ANSWER_HOME){
  rect(346,387,588,156,K,.95f);rect(346,387,4,156,O,1);
  center(404,14,T,1,"STORY COMPLETE     /     SUNDAY AT EIGHT");
  center(432,22,W,1,g.last.dedication==2?"A fourth chair at the table":"The last page is yours");
  sprintf(msg,"%d calls answered    /    %d full-pay shifts    /    %s",(g.trust+3)/2,excellent(),g.photoLost?"Rain-stained photo":"Photo saved");
  center(472,14,W,0,msg);center(503,14,O,1,"F2    Revisit your choices");
 }
 if(s==TO_TABLE){
  float a=(float)atan2(-p->x,1.72f-p->y),d=turn(p->yaw,a,PI)-p->yaw;
  sprintf(msg,"Table    %d m     %s",(int)(length2(p->x,p->y-1.72f)+.5f),ab(d)<.32f?"Ahead":d>0?"Turn right":"Turn left");
  block(105,14,T,msg);
 }
 if(s>=ROLL_ONE&&s<=IMAGINE){
  rect(30,145,262,258,K,.92f);
  label(49,166,14,T,1,"PLAY MONEY    /    Rs");
  for(int j=0;j<3;j++){
   int y=205+55*j;
   label(49,y,18,W,1,names[j]);
   sprintf(msg,"%d",g.board.cash[j]);label(182,y,18,O,1,msg);
   label(49,y+23,13,T,0,square[g.board.at[j]]);
  }
  if(s>ROLL_ONE){
   sprintf(msg,"%d + %d    /    %s",g.board.d1,g.board.d2,square[g.board.at[g.board.turn-1]]);
   label(49,372,14,W,1,p->elapsed<.79f?"Rolling...":msg);
   if(p->elapsed<1.53f)act="Moving the piece";
   if(g.board.income&&p->elapsed>=1.53f){
    sprintf(msg,"%s   Rs %d",g.board.income>0?"Collected":"Paid",g.board.income>0?g.board.income:-g.board.income);
    label(46,411,15,O,1,msg);
   }
  }
 }
 if(s==ANSWER&&p->peek&&!p->tries&&p->elapsed<2.1f)act="";
 if(s>=OFFER_R&&s<=OFFER_G){
  int j=s-OFFER_R;
  rect(36,390,356,179,K,.95f);rect(36,390,4,179,T,1);
  label(58,407,14,T,1,"GROUP CHAT    /    PLACEMENTS");
  for(int i=0;i<=j;i++){
   label(58,444+39*i,18,W,1,names[i]);label(191,444+39*i,18,O,1,cities[i]);
  }
 }
 rect(0,588,1280,132,0x081821,.95f);
 center(609,19,W,0,cue());center(661,18,T,1,act);
 float fade=sat(1-p->elapsed*3.96f);
 if(s==BACK_HOME||s==MARKS||s==EXAM||s==OFFER_R||s==TO_TABLE)rect(0,0,1280,720,K,fade);
}
