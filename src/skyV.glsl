#version 300 es
out vec2 pos;
void main(){ pos=vec2(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.);gl_Position=vec4(pos,1.,1.); }