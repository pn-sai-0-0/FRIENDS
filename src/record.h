/* Replay actual input simulation, exporting a sample of each scene.
   Run from the src folder with capture.sh and an output path. */
static int captureFrames=0;
static void playClip(int frames){
 for(int j=0;j<frames;j++){
  steps(5);
  render(.05f);hud();assert(!GetError());
  ReadPixels(0,0,scrW,scrH,6407,5121,pix);
  for(int y=scrH-1;y>=0;y--)fwrite(pix+y*scrW*3,1,scrW*3,stdout);
  captureFrames++;
 }
 fprintf(stderr,"frame %d / stage %d\n",captureFrames,g.stage);
}
static void recordGame(void){
 mode=0;
 fresh();climate(0,-1,0);citizens(0);press(13);press('H');
 key['W']=1;playClip(38);key['W']=0;
 assert(routewalk(0));press('H');help=0;
 assert(move('D',3.84f));assert(move('W',33.85f));assert(move('A',-4.46f));
 press(32);playClip(19);assert(interact(5));
 steps(245);key['W']=1;playClip(36);key['W']=0;steps(48);
 assert(move('A',-5.49f));assert(move('W',-10.44f));assert(interact(6));
 assert(move('D',0));assert(move('W',-3.24f));assert(interact(7));
 assert(move('W',13.72f));press('E');playClip(29);press('E');playClip(30);press('E');playClip(29);press('E');
 assert(move('W',17));assert(move('D',3.79f));assert(move('W',19.37f));assert(interact(9));
 steps(44);playClip(48);steps(210);playClip(35);steps(270);playClip(42);steps(912);
 assert(move('W',-1.55f));playClip(27);assert(interact(10));
 assert(move('D',7.69f));assert(move('W',18.84f));assert(move('A',.36f));assert(interact(11));
 steps(250);key['W']=1;playClip(34);key['W']=0;steps(35);
 assert(move('A',-2.37f));assert(move('W',5.25f));assert(move('A',-4.55f));assert(interact(12));
 assert(move('D',-2.4f));assert(move('S',-1.62f));assert(move('D',0));assert(interact(13));steps(175);
 press('O');press('E');playClip(36);press('O');
 assert(move('S',-7.36f));assert(interact(14));steps(260);key['W']=1;playClip(31);key['W']=0;steps(42);
 assert(move('W',4.92f));assert(interact(15));assert(move('S',.11f));assert(move('A',-4.11f));assert(interact(16));
 assert(move('D',4.05f));assert(interact(17));assert(move('A',0));assert(move('W',5));assert(targetNear());
 press('E');playClip(44);press('2');playClip(32);
 followFriend(1,0);followFriend(2,1);press('P');playClip(37);press('P');
 visitMani();playClip(34);press('E');playClip(33);press('E');playClip(45);press('E');playClip(30);
 fprintf(stderr,"Complete: %d frames\n",captureFrames);
}
