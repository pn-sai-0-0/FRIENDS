/* Keep player portraits out of background traffic, including the south loop. */
static int roleFace(int who){
 if(who<3)return who;
 if(who>=100){
  static const int chauffeur[]={3,4,5,6,7,8,9,10,0,0,0,11,12,13};
  static const int guest[]={8,7,14,12,3,5,11,15,0,0,0,6,9,4};
  return who>=200?guest[who-200]:chauffeur[who-100];
 }
 if(who>=60)return ((int[]){5,12,3,6,13,9,14,8,11,15,6,12,9,13,3,8,15,11,14,5})[who-60];
 if(who>=50)return ((int[]){6,9,12,5,14,4,10,3,8,11})[who-50];
 if(who<15)return who;
 return ((int[]){9,7,14,10,15,3,4,11,6,13,8,5,12,7,4,3,6,11,8,7})[(who-15)%20];
}
static V faceShape(int who){
 if(who<3)return xyz(0,0,0);
 // Independent changes to jaw and lower face, nasal bridge, cheek and brow.
 return xyz(((who*7)%17-8)*.123f,((who*13)%19-9)*.11f,((who*3)%11-5)*.19f);
}
static int accessory(int who){
 if(who<3)return 0;
 if(who>=100)return 0;
 if(g.begin.step)return who==30?LANYARD:0;
 if(g.zone==WORK)return LANYARD;
 if(g.zone==DEPARTURES)return who==22||who==24||who>=38?LANYARD:0;
 if(g.zone)return 0;
 if(who>=15&&who<29){
  static const int job[]={APRON,LANYARD,LANYARD,APRON,LANYARD,APRON,GILET,0,0,APRON,LANYARD,GILET,APRON,LANYARD};
  return job[who-15];
 }
 return ((int[]){GILET,0,LANYARD,SATCHEL,0,0,SATCHEL})[who%7];
}
static void wear(int role,M at){
 int garment=accessory(role);
 if(garment)draw(garment,at);
}
