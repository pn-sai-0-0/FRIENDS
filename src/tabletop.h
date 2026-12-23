static void tabletopUI(void){
 Board*b=&g.board;
 U mark[]={0x70d9cc,0xf6b553,0xf49b84};
 int who=b->turn%3,spot=b->at[who],done=b->turn>=36;
 char note[128];
 rect(23,28,268,65,K,.93f);rect(23,28,4,65,O,1);
 label(43,39,14,T,1,"THE SUNDAY CLUB");
 sprintf(note,"Round %d of 12",done?12:1+b->turn/3);label(43,61,17,W,1,note);
 rect(24,122,266,299,K,.92f);
 for(int i=0;i<3;i++){
  int top=133+i*94;
  if(who==i&&!done)rect(24,top,4,79,mark[i],1);
  label(43,top+3,17,mark[i],1,names[i]);
  sprintf(note,"Rs %d    /    %s",b->cash[i],square[b->at[i]]);
  label(43,top+31,14,W,0,note);
  sprintf(note,"Total value    Rs %d",netBoard(i));label(43,top+53,13,W,0,note);
 }
 rect(989,28,269,68,K,.92f);
 label(1005,40,15,T,1,"TAB    Property ledger");
 label(1005,68,14,W,0,"O    or    ESC    Back to the story");
 if(done){
  sprintf(note,"%s wins on total value.",names[champion()]);
  block(326,22,W,note);block(397,16,T,"N    New board       O    Back to the story");
  return;
 }
 if(!b->decision){
  sprintf(note,"%s to roll",names[who]);block(628,17,mark[who],note);block(675,16,W,"SPACE    Roll both dice");
 }else if(boardSeconds<1.53f){
  block(662,16,W,boardSeconds<.78f?"Rolling...":"Moving the piece");
 }else{
  rect(982,148,275,182,K,.94f);
  sprintf(note,"%d + %d",b->d1,b->d2);label(1005,166,15,T,1,note);
  label(1004,196,21,W,1,square[spot]);
  if(b->rent)sprintf(note,"Rent to %s    Rs %d",names[b->owner[spot]-1],b->rent);
  else if(b->income)sprintf(note,b->income>0?"Received    Rs %d":"Paid    Rs %d",b->income>0?b->income:-b->income);
  else if(b->owner[spot])sprintf(note,"Owned by %s",names[b->owner[spot]-1]);
  else if(costs[spot])sprintf(note,"Price    Rs %d",costs[spot]);
  else sprintf(note,"Start");
  label(1004,239,15,O,1,note);
  if(b->bonus)label(1004,269,14,T,1,"Passed Start    +Rs 1500");
  block(624,16,W,insight[spot]);block(673,17,T,b->decision==2?"Y    Buy          N    Pass":"E    End turn");
 }
}
