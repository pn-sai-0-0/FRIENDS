static void encore(int frames){
 mode=0;
 openingRun(0,1);
 assert(g.playedOpening&&g.board.turn==3);
 Board initial=g.board;
 // No scene reset. Play through the short story starting at the end of the exam sequence.
 assert(streetWalk(0));
 assert(move('D',3.84f));assert(move('W',33.85f));assert(move('A',-4.46f));assert(move('W',33.85f));
 press(32);assert(player()->climb>0);steps(78);assert(interact(5));
 assert(move('A',-5.49f));assert(move('W',-10.44f));assert(interact(6));
 assert(move('D',0));assert(move('W',-3.24f));assert(interact(7));
 assert(move('W',13.72f));assert(interact(8));
 assert(move('W',17));assert(move('D',3.79f));assert(move('W',19.37f));assert(interact(9));
 landAndWork(0,1,1);followFriend(1,0);followFriend(2,1);
 visitMani();press('E');press('E');if(sceneShot){steps(88);sceneShot("friends.ppm");}press('E');
 assert(!memcmp(&g.board,&initial,sizeof initial));
 assert(g.stage==20&&g.begin.step==BACK_HOME&&valid(&g));steps(100);
 if(frames)screenshot("backHome.ppm");
 press('E');steps(94);assert(g.begin.step==REMEMBER);
 if(frames)screenshot("remember.ppm");
 press('E');steps(123);assert(g.begin.step==DECIDE_HOME);
 press('E');assert(g.begin.step==DECIDE_HOME);
 if(frames)screenshot("dinner.ppm");
 Save choice=g;
 for(int k=2;k>=1;k--){
  g=choice;press('0'+k);assert(g.begin.step==ANSWER_HOME&&g.promise==k&&valid(&g));
  if(sceneShot&&k==2){steps(123);sceneShot("complete.ppm");}
  Save now=g;fresh();g=now;assert(valid(&g));press('E');
  assert(!g.begin.step&&g.stage==20&&boardOpen==(k==1));
  if(!boardOpen){press('P');assert(phone);if(frames)screenshot("reminder.ppm");press('O');}
  assert(physicalBoard()&&!phone);
  assert(!memcmp(&g.board,&initial,sizeof initial));
  press(9);assert(!physicalBoard()&&boardOpen);press(9);assert(physicalBoard());
  int cash=g.p[0].money;
  if(k==1)while(g.board.turn<36){
   press(32);assert(g.board.decision);Board underway=g.board;
   press('E');assert(!memcmp(&underway,&g.board,sizeof underway));
   if(frames&&g.board.turn==3){steps(37);screenshot("newroll.ppm");}
   steps(162);if(frames&&g.board.turn==3)screenshot("landing.ppm");
   if(g.board.turn==6){
    press('O');assert(!boardOpen&&valid(&g));Save slot=g;
    fresh();g=slot;press('O');assert(physicalBoard());
    assert(!memcmp(&underway,&g.board,sizeof underway));
   }
   press(g.board.decision==2?'Y':'E');assert(!g.board.decision&&valid(&g));
  }
  if(k==1&&frames)screenshot("winner.ppm");
  press(27);assert(!boardOpen&&!phone&&valid(&g)&&g.p[0].money==cash);
  press('2');assert(g.stage==20&&g.index==1);
 }
 puts("PASS continuous opening to reunion, both table endings, group phone, playable 3D board through turn 36, reload during purchase and return to free roam");
}
