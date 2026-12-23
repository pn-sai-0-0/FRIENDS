#define SEA_LEVEL (-1.85f)
static V trawlerPose(float time){
 float phase=time*.131f+2.741f;
 // Nose points along the tangent of a closed route in the harbour.
 return xyz(2+7.6f*cs(phase),-119+17*sn(phase),(float)atan2(-7.6f*sn(phase),17*cs(phase)));
}
static M trawler(float time){
 V b=trawlerPose(time);
 float h=.057f*sn(time*1.43f)+.031f*sn(time*2.15f);
 M m=pose(b.x,b.y,SEA_LEVEL+h,b.z,1);
 m=joint(m,.021f*sn(time*1.24f)+.008f*sn(time*1.745f),0);
 return bend(m,0,2,.063f*sn(time*.927f)+.026f*sn(time*1.22f),0,0);
}
static void seaReflection(void){
 // The water lies below the roadway. Reflect across its own plane.
 V e=xyz(eye.x,eye.y,2*SEA_LEVEL-eye.z),d=xyz(front.x,front.y,-front.z),right,up;
 M reflected=camera(e,d,halfW,halfH,0,&right,&up);
 bind(14,0);begin(waterT);common(sky);vector("front",d);vector("upV",up);vector("rightV",right);DrawArrays(4,0,3);
 common(scene);Uniform2f(loc("resolution"),(float)waterT.w,(float)waterT.h);
 vector("eye",e);scalar("reflected",5);mat("view",reflected);
 modLoc=loc("model");Uniform2f(loc("stateFX"),0,0);
 draw(Sealine,pose(0,0,0,0,1));draw(TRAWLER,trawler(clockT));bind(14,waterT.col);
}
