static void viewfinderUI(void){
 int ready=jobAim();
 U tint=ready==1?T:W;
 // Same horizontal angle and pitch limits as the shutter test.
 float xx=640*.23f/.531709f;
 float top=360-640*.22f/.531709f,bot=360+640*.075f/.531709f;
 for(int side=-1;side<=1;side+=2){
  float x=640+side*xx;
  for(int j=0;j<2;j++){
   float y=j?bot:top;
   rect(x-(side>0?30:0),y,32,3,tint,.93f);rect(x,y-(j?28:0),3,31,tint,.93f);
  }
 }
 rect(0,0,1280,60,K,.85);rect(0,624,1280,96,K,.92);
 label(35,20,16,W,1,"MADRAS PRESS    /    SOUTH LOOKOUT");
 label(990,20,16,T,1,"16:9     /     PHOTO");
 center(641,18,tint,1,ready==1?"E    Take the portrait":!ready?"Stand on the sea side, two to four metres from Meera":"Centre her face in the frame. Keep the foreground clear.");
 center(678,14,W,0,waveRequest?"WASD    Move     Mouse or arrows    Aim     Space    Relax     Esc    Return":"WASD    Move     Mouse or arrows    Aim     Space    Wave     Esc    Return");
}
static void pressCard(void){
 char line[160];
 rect(0,0,1280,720,K,.75f);
 rect(266,49,748,620,0x0c1c27,.99f);rect(266,49,748,6,O,1);
 label(310,85,15,T,1,"MADRAS PRESS     /     BEACH ROAD");
 label(309,119,32,W,1,"The other side of the lens");
 if(g.press.step==SIGNED){
  if(g.press.proof){
   rect(313,179,654,373,W,1);
   quad(320,186,640,360,0,512,1024,-512,0xffffff,-1);
  }else label(323,339,18,O,1,"Print unavailable. Your fee is still recorded.");
  sprintf(line,"%s   /   Rs %d paid   /   %s",names[g.press.owner],g.press.onTime?240:160,g.press.onTime?"Evening edition":"Photo archive");
  label(315,570,17,T,1,line);
 }else{
  label(311,203,18,O,1,"MEERA    /    Staff photographer");
  label(311,247,18,W,0,"My father sails at dusk. I've photographed his boat a hundred times.");
  label(311,277,18,W,0,"This time, I want him to have a picture of me on the shore.");
  label(311,335,17,T,1,"01     Meet me at the blue roadster. Stop and press E.");
  label(311,376,17,T,1,"02     Take the coast road south. Pull over by the gold pin.");
  label(311,417,17,T,1,"03     Let me out with E, park, step out and take my picture.");
  label(311,477,16,W,0,"Rs 160 for the portrait. Rs 80 more if we arrive within 24 seconds.");
  label(311,502,15,W,0,"The clock starts when I get in. It's fine to miss the early edition.");
  rect(310,553,648,44,O,1);
  label(331,566,16,K,1,runningJob()?"G     End the assignment and return to your story":"E     Accept assignment");
 }
 label(311,621,15,W,0,"J    Messages           P or Esc    Close");
}
