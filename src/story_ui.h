static void journalUI(void){
 int part=g.begin.step&&g.begin.step<BACK_HOME?0:g.stage<5?1:g.stage<9?2:g.stage<19?3:4;
 const char*chapters[]={"A borrowed board","One last evening","Gate eight","Three first shifts","Four cups of tea"};
 const char *note[]={
 "Three friends at one table imagine where a throw of the dice could send them.",
 "Before the airport, there is one photograph and a promise to keep.",
 "Get all three to the gate. Choose whose plane to board first with 1, 2 or 3.",
 "See the first day of each new life. Your friends remember who called.",
 "Back in Chennai, someone has been saving your seats."};
 char text[200];
 rect(0,0,1280,720,K,.98f);
 rect(64,62,44,4,O,1);label(64,83,16,O,1,"FRIENDS    /    SUNDAY AT EIGHT");
 label(62,120,42,W,1,g.stage==20&&g.promise?"The story you wrote":"Your story");
 label(1018,85,15,T,1,"F2   or   ESC    Return");
 for(int j=0;j<5;j++){
  int y=209+j*60;
  if(j==part)rect(63,y-12,333,49,0x163d45,1);
  sprintf(text,"0%d",j+1);
  label(79,y,17,j<=part?O:0x8ba1ad,1,text);
  label(127,y,18,j==part?W:j<part?T:0x8ba1ad,1,chapters[j]);
  if(j<part||(g.stage==20&&g.promise))rect(368,y+8,10,5,T,1);
 }
 rect(415,193,1,295,0x426775,1);
 label(454,199,15,O,1,part<3?"THE PLAN":"THE GROUP RECORD");
 label(454,239,16,W,0,note[part]);
 for(int j=0;j<3;j++){
  int y=299+j*59;
  label(455,y,18,W,1,names[j]);
  label(570,y,16,T,1,part?cities[j]:"Chennai");
  if(g.wages[j])sprintf(text,"Rs %d    /    %s    /    %s",g.wages[j],g.rooms[j]==580?"Private room":g.rooms[j]?"Shared room":"On credit",g.calls[j]>0?"Picked up":"Missed call");
  else sprintf(text,"%s",part==0?"At the table":part<3?"Before departure":g.index==j?"On this flight":"Waiting at the gate");
  label(733,y,16,g.wages[j]?O:W,0,text);
 }
 rect(64,522,1150,108,0x142e3d,1);rect(64,522,4,108,T,1);
 label(86,540,14,T,1,g.stage==20&&g.promise?"STORY COMPLETE":g.begin.step?chapter():districtName());
 const char *task=g.begin.step?cue():objective();
 if(g.stage==20&&g.promise&&!runningJob())task=g.promise==1?"One more turn together. O opens the board wherever you left it.":"The pieces stay on the table. Sunday at eight. O opens the board.";
 label(85,576,label(0,0,21,0,1,task)>1090?17:21,W,1,task);
 label(65,658,15,W,0,"M   Find your way      E   Interact      P   Phone      H   Help      U   Step clear      ESC   Pause and save");
}
