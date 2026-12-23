#include "tabletop.h"
static void tableUI(void){
 if(physicalBoard()){tabletopUI();return;}
 Board*b=&g.board;int w=b->turn%3;int a=b->at[w];
 U mark[]={0x71dac9,0xf6bb57,0xf49780};
 rect(0,0,1280,720,0x071622,.98f);
 for(int j=0;j<36;j++){
  int col=j<=9?j:j<=18?9:j<=27?27-j:0;
  int row=j<=9?9:j<=18?18-j:j<=27?0:j-27;
  int x=43+119*col,y=39+64*row;
  int own=b->owner[j];U co=own?mark[own-1]:0x425f68;
  rect(x,y,115,60,0x193441,1);rect(x,y,115,5,co,1);
  if(b->decision&&j==a)rect(x,y,115,60,0x876344,.69f);
  label(x+6,y+10,13,W,1,square[j]);
  for(int i=0;i<3;i++)if(b->at[i]==j)mapdot(x+13+i*15,y+44,5.77f,mark[i]);
  if(costs[j]){char money[32];sprintf(money,"%d",costs[j]);label(x+62,y+36,12,own?co:W,0,money);}
 }
 char buf[140];
 label(198,129,14,T,1,g.stage>=13?"SUNDAY   /   GROUP CALL":"PRACTICE   /   PASS THE KEYBOARD");
 label(197,153,34,W,1,"One more turn");
 label(835,145,14,0xb5c6ce,1,"TAB   Board     O   Return");
 for(int i=0;i<3;i++){
  int x=199+299*i;
  rect(x,219,280,94,i==w?0x263f4b:0x122932,1);rect(x,219,4,94,mark[i],1);
  label(x+17,231,17,mark[i],1,names[i]);
  sprintf(buf,"Cash   Rs %d",b->cash[i]);label(x+17,258,16,W,1,buf);
  sprintf(buf,"Total value   Rs %d",netBoard(i));label(x+17,282,14,W,0,buf);
 }
 if(b->turn>=36){
  sprintf(buf,"%s wins on total value.",names[champion()]);
  center(377,27,W,1,buf);center(431,18,T,0,"Cash and property are both counted. The three of you made it back.");
  center(523,18,O,1,"N    New board         O    Back to the story");
 }else{
  sprintf(buf,"Round %d of 12",1+b->turn/3);label(201,342,15,T,1,buf);
  if(!b->decision){
   sprintf(buf,"%s to roll",names[w]);center(391,28,mark[w],1,buf);
   center(438,17,W,0,"Buy property or pass. Rent goes directly to the friend who owns it.");
   center(516,19,O,1,"E    Roll both dice");
  }else{
   sprintf(buf,"%s    /    %d + %d    /    %s",names[w],b->d1,b->d2,square[a]);center(379,24,mark[w],1,buf);
   center(422,17,W,0,insight[a]);
   if(b->bonus)label(819,342,14,T,1,"Passed Start     +Rs 1500");
   if(b->rent)sprintf(buf,"Rent paid to %s    /    Rs %d",names[b->owner[a]-1],b->rent);
   else if(b->income)sprintf(buf,"Event settlement    /    Rs %+d",b->income);
   else if(!costs[a])sprintf(buf,"%s","Back where we started.");
   else if(b->owner[a])sprintf(buf,"%s","You own this property.");
   else sprintf(buf,"Property price    /    Rs %d",costs[a]);
   center(463,18,W,1,buf);
   center(520,18,O,1,b->decision==2?"Y    Buy          N    Pass":"E    End turn");
  }
 }
 center(577,14,0xa0b7bf,0,"Board balances are separate from wallets. Each player gets 12 turns.");
}
