/* Sunday call, a separate set of board balances for the family game. */
static int boardOpen,ledger;
static float boardSeconds;
static int physicalBoard(void){return boardOpen&&!ledger;}
static const char* square[]={
 "Start","Mumbai","Shipping","Railway","Spain","Income tax","Nepal","Chance","Japan","Jail visit",
 "Delhi","Singapore","Electric","Bus depot","America","Community","Russia","Srinagar","Club",
 "Agra","Chance","Hawaii","China","Darjeeling","Airline","Kolkata","Norway","Rest house",
 "Chennai","Community","Chicago","Wealth tax","Italy","Bangkok","Motor boat","Goa"};
static const int costs[]={0,5000,5500,9500,4000,0,1500,0,3500,0,5500,3000,2500,3500,8500,0,3500,5000,0,2500,0,2000,3500,3000,10500,6500,3500,0,7000,0,4000,0,2500,3000,5500,4000};
static const char* insight[]={
 "You passed Start. Everyone gets another shot.",
 "A client needs an office near the docks.","A cargo space opens on the next sailing.","Commuters are waiting for a late train.",
 "A family is selling a small bakery.","Your payslip needs a correction.","You find a hill guesthouse with a vacant room.",
 "A former colleague gets in touch.","A supplier wants a second inspection.","A friend needs help with a case.",
 "Your contact saved you a desk.","A conference brings in new bookings.","A shopkeeper needs the power back on.",
 "Last bus out. Everyone made it.","A research team is renting a lab.","Someone remembered your birthday.",
 "A winter shipment arrives.","A houseboat has one last booking.","Three friends share a meal.",
 "A walking tour needs a guide.","A water pipe bursts in the kitchen.","A weekend retreat needs a host.",
 "A trade fair brings a new order.","The first hillside train is full.","The seats go on sale at midnight.",
 "A warehouse wants to extend its lease.","A ferry is back in service.","One quiet night. Sleep, finally.",
 "Mani kept your table free.","Friends put together a collection.","A new firm needs meeting space.",
 "Your portfolio statement arrives.","A cafe is taking reservations.","The night market opens early.",
 "Tourists queue for the last crossing.","A place to meet when everyone is free."};
static void prepareTable(void){
 Board*b=&g.board;
 if(!b->seed){b->seed=13506u+(U)(clockT*103);for(int j=0;j<3;j++)b->cash[j]=18000;}
 boardOpen=1;ledger=!g.playedOpening;boardSeconds=5;
}
static int die(Board*b){b->seed=b->seed*1664525u+1013904223u;return 1+(int)((b->seed>>12)%6);}
static int netBoard(int k){
 int v=g.board.cash[k];
 for(int i=0;i<36;i++)if(g.board.owner[i]==k+1)v+=costs[i];
 return v;
}
static int champion(void){
 int winner=0;for(int k=1;k<3;k++)if(netBoard(k)>netBoard(winner))winner=k;return winner;
}
static void boardInput(int k){
 Board*b=&g.board;
 if(k==27||k=='O'){boardOpen=0;dirty=1;saveGame();return;}
 if(k==9){ledger^=1;return;}
 if(boardSeconds<1.53f)return;
 if(b->turn>=36){
  if(k=='N'){*b=(Board){0};prepareTable();dirty=1;saveGame();}
  return;
 }
 int who=b->turn%3;
 if(!b->decision){
  if(k!='E'&&k!=13&&k!=32)return;
  boardSeconds=physicalBoard()?0:5;
  b->d1=die(b);b->d2=die(b);b->income=b->rent=b->bonus=0;
  int loc=b->at[who]+b->d1+b->d2;
  if(loc>=36){loc-=36;b->bonus=1500;b->cash[who]+=1500;}
  b->at[who]=loc;
  int own=b->owner[loc],price=costs[loc];
  if(own&&own-1!=who){
   b->rent=price/10;b->cash[who]-=b->rent;b->cash[own-1]+=b->rent;
  }else if(!price){
   switch(loc){
    case 5:b->income=-450;break;
    case 7:b->income=1250;break;
    case 9:b->income=-250;break;
    case 15:b->income=500;break;
    case 18:b->income=-180;break;
    case 20:b->income=-750;break;
    case 27:b->income=-120;break;
    case 29:b->income=350;break;
    case 31:b->income=-600;break;
   }
   b->cash[who]+=b->income;
  }
  b->decision=price&&!own&&b->cash[who]>=price?2:1;
 }else{
  int loc=b->at[who];
  if(k=='Y'&&b->decision==2){
   b->cash[who]-=costs[loc];b->owner[loc]=who+1;
  }else if(k!='N'&&k!='E'&&k!=13)return;
  b->turn++;b->decision=0;
 }
 dirty=1;saveGame();sound(2);
}
