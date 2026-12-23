entries="""U CreateShader U
void ShaderSource U,int,const char**,const int*
void CompileShader U
void GetShaderiv U,U,int*
void GetShaderInfoLog U,int,int*,char*
U CreateProgram void
void AttachShader U,U
void LinkProgram U
void GetProgramiv U,U,int*
void GetProgramInfoLog U,int,int*,char*
void UseProgram U
int GetUniformLocation U,const char*
void Uniform1f int,float
void Uniform1i int,int
void Uniform2f int,float,float
void Uniform3f int,float,float,float
void UniformMatrix4fv int,int,B,const float*
void GenBuffers int,U*
void BindBuffer U,U
void BufferData U,Q,const void*,U
void GenVertexArrays int,U*
void BindVertexArray U
void EnableVertexAttribArray U
void VertexAttribPointer U,int,U,B,int,void*
void ActiveTexture U
void GenerateMipmap U
void GenFramebuffers int,U*
void BindFramebuffer U,U
void FramebufferTexture2D U,U,U,U,int
U CheckFramebufferStatus U
void GenRenderbuffers int,U*
void BindRenderbuffer U,U
void RenderbufferStorage U,U,int,int
void FramebufferRenderbuffer U,U,U,U
void GenTextures int,U*
void BindTexture U,U
void TexImage2D U,int,int,int,int,int,U,U,const void*
void CopyTexSubImage2D U,int,int,int,int,int,int,int
void TexParameteri U,U,int
void Clear U
void Viewport int,int,int,int
void DrawArrays U,int,int
void DrawBuffer U
void ReadBuffer U
void Enable U
void Disable U
void DepthFunc U
void BlendFunc U,U
U GetError void
void ReadPixels int,int,int,int,U,U,void*"""
with open('api.h','w') as f:
 lines=[]
 for row in entries.splitlines():
  r,n,a=row.split(" ",2)
  f.write(f'static {r} (*{n})({a});\n')
  lines.append(f'{n}=proc("gl{n}");if(!{n})fail("OpenGL driver does not expose gl{n}.");')
 f.write('static void loadapi(void){\n'+'\n'.join(lines)+'\n}\n')
