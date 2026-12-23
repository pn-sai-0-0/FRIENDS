/* Capture the running player simulation at street level. Use movement,
   time skip and camera keys only. Never assign positions or traffic. */
static void travelShots(void){
 fresh();climate(0,-1,0);citizens(0);press(13);
 press('R');
 assert(move('S',-33.8f));assert(move('D',4.72f));assert(move('S',-39.1f));assert(canDrive());
 press('F');assert(inRoadster()&&valid(&g));
 for(int j=0;j<17;j++)press('T');
 steps(67);assert(skyDay>.95f&&g.wet<.05f);
 press('H');press(120);steps(365);assert(tracking==1);
 key['W']=1;int reached=0;
 for(int i=0;i<2300&&g.auto3.y> -96;i++){
  float y=g.auto3.y,offset=g.auto3.x-coast(y);
  float angle=PI+(float)atan2(.011f*maxf(.0f,-y-45.65f)+.162f*(offset-1.64f),1.f);
  float a=turn(g.auto3.a,angle,4)-g.auto3.a;
  key['A']=a<-.01f;key['D']=a>.01f;steps(1);
  if(reached==0&&y< -54.8f&&roadLens()){
   int low=roadLens();
   printf("Chase lens %d, km/h %.2f\n",low,ab(g.auto3.vel)*3.6);
   screenshot("promenade.ppm");press(117);screenshot("promenadeClean.ppm");reached++;
  }
  if(reached==1&&y< -61.3f){press(120);reached++;}
  if(reached==2&&y< -64&&roadLens()){
   screenshot("lead.ppm");press('Q');reached++;
  }
  if(reached==3&&y< -72&&roadLens()){
   screenshot("leadSea.ppm");press(120);assert(!tracking);reached++;
  }
  if(reached==4&&y< -77){
   press('V');steps(36);assert(g.view);screenshot("insideRide.ppm");
   press('V');steps(24);press(120);reached++;
  }
 }
 key['W']=key['A']=key['D']=0;key[32]=1;steps(84);key[32]=0;
 printf("End of live test %d  %.3f\n",reached,g.auto3.y);fflush(stdout);
 assert(reached==5&&g.auto3.y< -95&&valid(&g));
 press('F');assert(!g.drive&&!tracking);
 press('R');steps(172);assert(storm>.9f);
 // Turn as a pedestrian using the regular look controller.
 aimMotion(.455f,-.041f);screenshot("monsoonWalk.ppm");
 puts("PASS coast from first street input to a stopped exit with both tracking cameras and cockpit");
}
static void marketShower(void){
 fresh();climate(0,-1,0);citizens(0);
 press(13);press('R');press('R');press(117);
 steps(265);assert(storm>.99f&&guardPose[0]>.97f);
 int open=0;
 for(int i=3;i<3+WALKERS;i+=3)open+=guardPose[i]>.8f;
 assert(open>=2);printf("Pedestrians with umbrellas %d\n",open);
 screenshot("marketShower.ppm");
 press('V');key['W']=1;steps(194);key['W']=0;
 aimMotion(.28f,-.01f);screenshot("pavement.ppm");
 press('V');steps(75);screenshot("wetCrowd.ppm");
 press('C');steps(90);
 assert(guardPose[0]==0&&player()->coat);
 puts("PASS street shower, umbrella deployment, foot cameras and raincoat");
}
