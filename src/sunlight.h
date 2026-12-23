static M sunMatrix(V centre,float radius,int samples){
 M m=camera(add(centre,mul(sun,65)),mul(sun,-1),radius,radius,1,0,0);
 for(int j=12;j<14;j++)m.v[j]=(float)floor(.5f*m.v[j]*samples+.5f)*2.f/samples;
 return m;
}
static void sunPass(Target t,M matrix,int slot){
 bind(slot,0);begin(t);useProgram(depth);scalar("seconds",clockT);scalar("storm",g.zone||inFlat()?0:storm);
 mat("view",matrix);world(9);
 BindFramebuffer(36160,0);bind(slot,t.col);
}
