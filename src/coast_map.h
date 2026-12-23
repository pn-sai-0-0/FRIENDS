static void coastMap(int big){
 Person*p=player();
 float cx=big?640:1145,cy=big?368:222,w=big?162:105,h=big?276:99;
 float scale=big?3.32f:5.49f,focus=big?-42:bound(p->y,-103,22);
 float xm=cx-(big?-11:coast(focus))*scale,ym=cy+focus*scale;
 float l=cx-w,r=cx+w,t=cy-h,b=cy+h;
 if(big){
  rect(0,0,1280,720,0x081620,.996f);rect(0,0,1280,68,0x122432,1);
  label(38,17,28,W,1,"BEACH ROAD");label(288,28,13,O,1,"CHENNAI   /   DISTRICT  01");
  label(1019,24,16,T,1,"M  or  ESC    Close map");
  label(46,120,14,T,1,"CURRENT OBJECTIVE");label(46,149,14,O,1,objective());
  label(46,255,19,W,1,"Market district");
  label(46,285,14,0xbbc9cc,0,"Walk north to see the shop directory.");
  label(46,446,19,W,1,"Coastal road");
  label(46,476,14,0xbbc9cc,0,"F    Enter or leave a parked vehicle");
  label(46,504,14,0xbbc9cc,0,"V    Switch driving camera");
  label(870,335,17,0x82c9dc,1,"BAY OF BENGAL");
  mapControls();
 }else{
  rect(l-3,t-3,2*w+6,2*h+6,K,.93f);rect(l-3,b+3,2*w+6,28,K,.95f);
  label(l+8,b+9,13,T,1,"M   Map      F2   Story");
 }
 rect(l,t,w*2,h*2,0x166580,1);
 for(int j=0;j<2*h;j+=2){
  float line=t+j,y=(ym-line)/scale,mid=xm+coast(y)*scale;
  if(y>37.6f||y< -118.4f)continue;
  float sea=y< -32?mid+8.3f*scale:r;
  rect(l,line,sea-l,2,0x374550,1);
  rect(mid-7.1f*scale,line,14.4f*scale,2,0x647181,1);
  rect(mid-4.26f*scale,line,8.52f*scale,2,0x172431,1);
  if(j%10<4)rect(mid-.7f,line,1.4f,2,0x8b919d,1);
 }
 for(int j=0;j<14;j++){
  float y=ym-((j%7)*9-27)*scale,x=xm+(j>=7?11.25f:-11.25f)*scale;
  float low=bound(y-4.2f*scale,t,b),high=bound(y+4.2f*scale,t,b);
  if(high>low)rect(x-3.75f*scale,low,7.5f*scale,high-low,0x52677a,1);
  Car*c=streetCar(j);x=xm+c->x*scale;y=ym-c->y*scale;
  if(y>t+5&&y<b-5&&x>l+4&&x<r-4)rect(x-2.5f,y-4,5,8,j>=8&&j<=10?0xffd34f:0x9baab4,1);
 }
 for(int j=0;j<3+WALKERS;j++){
  if(j==g.index)continue;
  Person*q=j<3?g.p+j:walkers+j-3;float x=xm+q->x*scale,y=ym-q->y*scale;
  if(y>t+5&&y<b-5&&x>l+5&&x<r-5)mapdot(x,y,j<3?4:2,j<3?0x58b6ff:W);
 }
 mapPath(xm,ym,scale,l,r,t,b);
 float x=xm+p->x*scale,y=ym-p->y*scale;
 mapdot(x,y,7.2f,K);mapdot(x,y,4.8f,T);
 for(int j=0;j<8;j++)mapdot(x+sn(g.yaw)*(6+j),y-cs(g.yaw)*(6+j),3.6f-.4f*j,T);
 label(r-21,t+6,13,W,1,"N");
}
