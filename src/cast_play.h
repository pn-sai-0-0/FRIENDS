/* Use the same player inputs for the outdoor, seating, and driver checks. */
static void castPass(int preview){
 fresh();climate(0,-1,0);citizens(0);press(13);press('R');press(117);
 for(int i=0;i<17;i++)press('T');
 steps(224);assert(!g.zone&&skyDay>.9f);
 press(118);steps(50);assert(closeLens);
 screenshot("face.ppm");assert(castFocus>0);
 if(!preview){
  for(int i=1;i<=2;i++){
   press('1'+i);steps(63);assert(g.index==i);
   screenshot(i==1?"amal.ppm":"gopal.ppm");
  }
  press('1');assert(!g.index);
 }
 press(118);assert(!closeLens);
 assert(move('S',-33.8f));assert(move('D',4.72f));assert(move('S',-39.1f));assert(canDrive());
 press('F');assert(inRoadster());steps(190);
 press(118);assert(closeLens);steps(12);
 screenshot("driver.ppm");
 press('Z');assert(shades[0]);press('Q');steps(50);
 screenshot("rider.ppm");assert(castFocus>0);
 press('Z');assert(!shades[g.index]);
 screenshot("dashPortrait.ppm");press('Z');
 press('V');assert(!closeLens);steps(62);
 key['W']=1;steps(124);
 printf("At the wheel %.2f km/h\n",g.auto3.vel*3.6f);
 assert(g.auto3.vel>.1f);
 screenshot("grasp.ppm");
 key['D']=1;steps(19);
 screenshot("turning.ppm");
 printf("Turn angle %.4f, speed %.2f km/h\n",handTurn,g.auto3.vel*3.6f);
 assert(ab(handTurn)>.38f);
 key['W']=key['D']=0;key[32]=1;steps(95);key[32]=0;
 press('V');steps(37);
 for(int i=0;i<6;i++)press('T');
 press(118);steps(104);
 screenshot("dashSun.ppm");press('Q');
 screenshot("sunset.ppm");
 press('Z');steps(53);
 screenshot("evening.ppm");
 press('F');assert(!g.drive&&!closeLens);
 press(118);steps(120);
 screenshot("sunWalk.ppm");
 press('Z');steps(53);press('Q');screenshot("glasses.ppm");press('Z');steps(38);screenshot("uncovered.ppm");
 puts("PASS close camera, per-person eyewear switch, roadster steering, cockpit and exit");
}
