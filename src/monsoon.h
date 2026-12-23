/* Wiper angle advances in cycles, independent of world hours and vehicle speed.
   Finish any stroke before parking. Pausing the simulation also pauses the blade. */
enum {SENSE_RAIN, RAPID, PARK};
static int bladeSetting;
static float stroke,bladeHz;
static void sweep(float dt){
 int rapid=bladeSetting==RAPID;
 int wipe=g.drive&&(rapid||(bladeSetting==SENSE_RAIN&&storm>.11f));
 if(wipe)bladeHz=rapid?1.4f:.49f+.46f*storm+.014f*ab(g.auto3.vel);
 if(!g.drive||(!wipe&&stroke==0)){bladeHz=stroke=0;return;}
 stroke+=dt*bladeHz;
 if(stroke>=1){
  stroke=wipe?wrap(stroke,1):0;
  if(!wipe)bladeHz=0;
 }
}
static void selectBlade(void){
 bladeSetting=(bladeSetting+1)%3;
 notify(bladeSetting==RAPID?"Wipers on high":bladeSetting==PARK?"Wipers off":"Automatic wipers");
}
static float rainExposure(int id,int region){
 if(!g.drive||id!=g.index)return 1;
 if(g.auto3.type!=5||region<4)return 0;
 // Footwell stays under the dashboard. The upper legs get less rain
 // behind the screen than the seated driver's shoulders and chest.
 return region<6?.38f:1.f;
}
