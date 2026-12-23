static void openingRun(int capture,int peek){
 startOpening();pauseGame=1;press(13);assert(!pauseGame&&valid(&g));
 steps(110);
 if(capture)screenshot("television.ppm");
 press('E');steps(62);assert(g.begin.step==TO_TABLE);
 press('E');assert(g.begin.step==TO_TABLE);
 key['W']=1;steps(174);key['W']=0;
 assert(atTable());
 if(capture)screenshot("club.ppm");
 press('E');steps(89);assert(g.begin.step==BUY_IN);
 if(capture)screenshot("stakes.ppm");
 press('E');steps(75);assert(g.begin.step==ROLL_ONE);
 for(int j=0;j<3;j++)assert(g.board.cash[j]==16500&&g.p[j].money==2250);
 for(int j=0;j<3;j++){
  press(32);assert(g.board.turn==j+1);int spot=g.board.d1+g.board.d2;assert(g.board.at[j]==spot);
  press('E');assert(g.begin.step==ROLL_TWO+j);
  steps(65);Save a=g;assert(valid(&a));
  press(27);steps(50);assert(!memcmp(&a,&g,sizeof a));press(27);
  fresh();g=a;assert(valid(&g));steps(101);
  if(j==1&&capture)screenshot("throw.ppm");
 }
 press('E');steps(113);assert(g.begin.step==EXAM);
 if(capture)screenshot("exam.ppm");
 press(peek?'1':'2');steps(115);assert(g.begin.step==ANSWER&&g.begin.peek==peek);
 if(capture&&peek)screenshot("proctor.ppm");
 if(peek){press('2');assert(g.begin.step==ANSWER);steps(121);}
 press('1');assert(g.begin.tries);steps(226);if(capture)screenshot("paper.ppm");
 press('2');steps(62);assert(g.begin.step==HAND_IN);
 press('E');steps(96);assert(g.begin.step==MARKS);
 if(capture)screenshot("passes.ppm");
 press('E');steps(77);if(capture)screenshot("rohit_offer.ppm");
 press('E');steps(92);if(capture)screenshot("amal_offer.ppm");
 press('E');steps(82);
 if(capture)screenshot("placements.ppm");
 press('E');steps(123);if(capture)screenshot("last_day.ppm");
 assert(g.begin.step==LEAVE);press('E');assert(valid(&g));
 assert(!g.begin.step&&g.stage==0&&g.board.turn==3&&!g.zone);
 press('O');assert(boardOpen&&g.board.turn==3);press('O');
 for(int j=0;j<3;j++)assert(g.p[j].money==2250);
 puts("PASS playable prologue, entry fees, 3 dice rolls, resume, exam and city offers to Beach Road");
}
static void openingTests(void){
 for(int k=1;k<=6;k++){
  M m=dicePose(0,k,2);
  V face=((V[]){{0,0,1},{0,1,0},{1,0,0},{-1,0,0},{0,-1,0},{0,0,-1}})[k-1];
  assert(point(m,face).z>1.8039);
 }
 for(int k=0;k<36;k++){
  V a=tokenLocation(k,1),b=tokenLocation((k+1)%36,1);
  assert(ab(length2(b.x-a.x,b.y-a.y)-.094921875f)<.0001f);
 }
 puts("PASS all six upper die faces and board token pitch");
 openingRun(0,0);openingRun(0,1);
 startOpening();pauseGame=1;press(13);press('K');assert(!g.begin.step&&valid(&g));press(27);press('N');assert(pauseGame&&confirmStory);press(27);assert(!confirmStory&&pauseGame);press('N');press('N');assert(g.begin.step==TV&&!pauseGame);
}
