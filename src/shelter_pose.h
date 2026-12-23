/* A shoulder-relative two-link reach. Lift the elbow away from the ribcage,
   then angle the wrist above the eyes. Link lengths are constant in metres. */
static V visorReach(float t,float amount,V *elbow){
 float arc=sn(PI*amount);
 V shoulder=xyz(.198f,0,1.365f);
 V wrist=xyz(.213f-.148f*amount+.146f*arc,
             .076f+.131f*amount+.208f*arc,
             .804f+.896f*amount+.008f*sn(2.61f*t)*amount);
 *elbow=kneeOrElbow(shoulder,wrist,xyz(.665f,.27f,-.94f),.302f,.28f);
 return wrist;
}
static void visorRig(M spine,float t,float amount){
 V shoulder=xyz(.198f,0,1.365f),elbow;
 V wrist=visorReach(t,amount,&elbow);
 draw(BICEPR,concat(spine,fitBone(shoulder,elbow,.218f,1.365f,1.063f,1)));
 draw(ARMR,concat(spine,fitBone(elbow,wrist,.218f,1.063f,.783f,1)));
 M hand=pose(wrist.x,wrist.y,wrist.z,0,1);
 hand=bend(hand,0,2,-1.54f*amount,0,0);
 hand=joint(hand,.155f*(1-amount)+.087f*amount,0);
 draw(HANDR,concat(spine,concat(hand,pose(-.218f,0,-.783f,0,1))));
}
static V handleReach(float amount,V *elbow){
 V shoulder=xyz(.198f,0,1.365f);
 V wrist=xyz(.225f-.054f*amount,.079f+.142f*amount,.813f+.396f*amount);
 *elbow=kneeOrElbow(shoulder,wrist,xyz(.57f,-.43f,-1),.302f,.28f);
 return wrist;
}
static void canopyRig(M spine,float amount){
 V elbow,wrist=handleReach(amount,&elbow);
 V shoulder=xyz(.198f,0,1.365f);
 M upper=fitBone(shoulder,elbow,.218f,1.365f,1.063f,1);
 M fore=fitBone(elbow,wrist,.218f,1.063f,.783f,1);
 draw(BICEPR,concat(spine,upper));
 draw(ARMR,concat(spine,fore));draw(HANDR,concat(spine,fore));
}
static void canopyProp(M spine,float amount,int id){
 V elbow,wrist=handleReach(amount,&elbow);
 float reach=sat((amount-.095f)*3.57f);
 if(reach<.001f)return;
 float spread=sat((amount-.39f)/.61f);
 spread=.093f+.907f*spread*spread*(3-2*spread);
 M m=pose(wrist.x-.024f,wrist.y+.035f,wrist.z+.013f,0,reach);
 m=bend(m,0,2,.13f+.036f*sn(clockT*1.18f+id),0,0);
 m=joint(m,.095f+.054f*sn(clockT*1.26f+id),0);
 draw(SHAFT,concat(spine,m));
 static const U cloth[]={0x852839,0x214863,0xd38b24,0x245453,0x41344b};
 tint(cloth[(id*7)%5],complexions[roleFace(id)]);
 for(int k=0;k<3;k++){m.v[k]*=spread;m.v[k+4]*=spread;}
 draw(CANOPY,concat(spine,m));
}
