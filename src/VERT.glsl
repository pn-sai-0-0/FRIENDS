#version 330 core
layout(location=0) in vec3 pos;
layout(location=1) in vec3 normal;
layout(location=2) in vec4 color;
layout(location=3) in vec2 uv;
uniform mat4 view,model,light;
uniform vec3 acting,sculpt,gazeDrive;
uniform float seconds,storm;
out vec3 P,N,S,J;flat out vec4 C;out vec2 T;
void main(){
 vec3 q=pos;
 if(color.a==18.||color.a==25.){
  float a=abs(pos.x);
  float jaw=(1.-smoothstep(1.531,1.621,pos.z))*smoothstep(1.502,1.542,pos.z);
  float bridge=exp(-a*a*1761.-pow(abs(pos.z-1.62)/.032,2.))*smoothstep(.072,.12,pos.y);
  float cheeks=exp(-pow(abs(a-.042)/.032,2.)-pow(abs(pos.z-1.623)/.023,2.))*smoothstep(.01,.085,pos.y);
  q.x+=pos.x*(.181*sculpt.x*jaw+.076*sculpt.z*cheeks);
  q.y+=.009*bridge*sculpt.y+.0067*cheeks*sculpt.z+.004*jaw*sculpt.x;
  q.z+=.005*sculpt.x*(1.-smoothstep(1.521,1.562,pos.z))+.0031*sculpt.y*bridge;
  float mouth=smoothstep(.066,.104,pos.y)*(1.-smoothstep(.022,.043,a));
  float corner=mouth*exp(-pow(abs(a-.022)/.012,2.)-pow(abs(pos.z-1.575)/.011,2.));
  q.z+=acting.z*.0042*corner;
  if(pos.z<1.574){
   float open=acting.y*mouth*smoothstep(1.507,1.545,pos.z);
   q.z-=open*.0108;
   q.x*=1.-open*.046;
   q.y-=open*.003;
  }
  float brow=smoothstep(.061,.099,pos.y)*exp(-pow(abs(pos.z-1.672)/.012,2.));
  q.z+=brow*(acting.z*(.005-abs(pos.x)*.081));
  // Close the upper and lower orbital rims around the same rest crease.
  float lidX=(a-.037)/.021;
  float lidZ=pos.z-1.652;
  float eyelid=smoothstep(.058,.095,pos.y)*exp(-lidX*lidX-pow(abs(lidZ)/.011,2.));
  float tension=clamp(acting.x+.14*abs(acting.z)+.15*gazeDrive.z,.0,1.);
  q.z-=eyelid*tension*(.66*lidZ+.0014);
  q.y+=eyelid*tension*.0011;
  q.z+=brow*(.0028*acting.z+.0014*sign(pos.x)*sin(seconds*1.6)*abs(acting.z));
  float cheek=exp(-pow(abs(a-.043)/.019,2.)-pow(abs(pos.z-1.622)/.025,2.));
  q.z+=cheek*acting.z*.003*smoothstep(.02,.09,pos.y);
  q.y+=cheek*acting.z*.002*smoothstep(.02,.09,pos.y);
 }
 if(color.a==15.){
  // Coherent wind at branch scale, with a second faster flutter.
  float high=smoothstep(.19,6.2,pos.z);
  float gust=sin(pos.y*.221+pos.x*.25+seconds*1.41)*.59+sin(seconds*.71-pos.y*.095)*.41;
  float flutter=sin(pos.y*1.47+seconds*2.43+pos.x*.729)*.024+sin(pos.x*4.1+seconds*4.67)*.007;
  float sway=(.068*gust+flutter)*(.47+.53*high)*(1.+1.62*storm);
  q.x+=sway; q.y+=.32*sway; q.z+=flutter*(.64+storm);
 }
 vec4 v=model*vec4(q,1.);
 P=v.xyz; J=pos;N=mat3(model)*normal; S=(light*v).xyz*.5+.5;
 C=vec4(color.rgb/255.,color.a); T=uv;
 gl_Position=view*v;
}
