#include "hdgpu.h"
#include <SDL.h>
#include <SDL_opengl.h>
#include <SDL_opengl_glext.h>
#include <cstring>
#include <algorithm>
#define GLF(X) X(PFNGLCREATESHADERPROC,CreateShader)X(PFNGLSHADERSOURCEPROC,ShaderSource)X(PFNGLCOMPILESHADERPROC,CompileShader)X(PFNGLGETSHADERIVPROC,GetShaderiv)X(PFNGLGETSHADERINFOLOGPROC,GetShaderInfoLog)X(PFNGLCREATEPROGRAMPROC,CreateProgram)X(PFNGLATTACHSHADERPROC,AttachShader)X(PFNGLLINKPROGRAMPROC,LinkProgram)X(PFNGLGETPROGRAMIVPROC,GetProgramiv)X(PFNGLUSEPROGRAMPROC,UseProgram)X(PFNGLGETUNIFORMLOCATIONPROC,GetUniformLocation)X(PFNGLUNIFORM1IPROC,Uniform1i)X(PFNGLUNIFORM2IPROC,Uniform2i)X(PFNGLUNIFORM4IPROC,Uniform4i)X(PFNGLGENVERTEXARRAYSPROC,GenVertexArrays)X(PFNGLBINDVERTEXARRAYPROC,BindVertexArray)X(PFNGLGENBUFFERSPROC,GenBuffers)X(PFNGLBINDBUFFERPROC,BindBuffer)X(PFNGLBUFFERDATAPROC,BufferData)X(PFNGLBINDBUFFERRANGEPROC,BindBufferRange)X(PFNGLGETUNIFORMBLOCKINDEXPROC,GetUniformBlockIndex)X(PFNGLUNIFORMBLOCKBINDINGPROC,UniformBlockBinding)X(PFNGLGENFRAMEBUFFERSPROC,GenFramebuffers)X(PFNGLBINDFRAMEBUFFERPROC,BindFramebuffer)X(PFNGLFRAMEBUFFERTEXTURE2DPROC,FramebufferTexture2D)X(PFNGLCHECKFRAMEBUFFERSTATUSPROC,CheckFramebufferStatus)X(PFNGLACTIVETEXTUREPROC,ActiveTexture)
#define X(t,n) static t q##n;
GLF(X)
#undef X
static const char*VS="#version 330 core\nvoid main(){vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2);gl_Position=vec4(p*2.-1.,0,1);}";
static const char*CS=R"(#version 330 core
out vec4 o;layout(std140)uniform B{mat4 M[144];vec4 bi,al;};uniform sampler2D s;uniform ivec2 cell,org;uniform int nt;
void main(){ivec2 p=ivec2(gl_FragCoord.xy)-org;vec4 v=bi;for(int t=0;t<9;t++){ivec2 q=p+ivec2(t%3-1,t/3-1);for(int i=0;i<nt;i++)v+=M[t*16+i]*texelFetch(s,q+ivec2(i&3,i>>2)*cell,0);}o=max(v,0.)+al*min(v,0.);})";
// Sixteen sub-pixels per pixel are put together with the plain picture and brought from four times to three times the size.
static const char*FS=R"(#version 330 core
out vec4 o;uniform sampler2D s,a;uniform ivec2 cell,off,lim;
float ch(ivec2 P,int c){P=clamp(P,ivec2(0),lim*4-1);ivec2 q=P/4;int k=c*16+(P.y&3)*4+(P.x&3),t=k>>2;return texelFetch(s,q+1+ivec2(t&3,t>>2)*cell,0)[k&3]+texelFetch(a,q+1,0)[c];}
void main(){ivec2 p=ivec2(gl_FragCoord.xy),m=p%3,b=(p/3+off)*4+m-ivec2(m.x>0?1:0,m.y>0?1:0);vec2 w0=vec2(m.x==0?.75:m.x==1?0.:0.,m.y==0?.75:0.);
 vec3 kx=m.x==0?vec3(.75,.25,0):m.x==1?vec3(0,.5,.5):vec3(0,.25,.75),ky=m.y==0?vec3(.75,.25,0):m.y==1?vec3(0,.5,.5):vec3(0,.25,.75);vec3 v=vec3(0);
 for(int j=0;j<3;j++)for(int i=0;i<3;i++){float w=kx[i]*ky[j];if(w>0.)for(int c=0;c<3;c++)v[c]+=w*ch(b+ivec2(i,j),c);}o=vec4(clamp(v,0.,1.),1);})";
static GLuint prog(const char*f){GLuint p=qCreateProgram();for(int i=0;i<2;i++){GLuint s=qCreateShader(i?GL_FRAGMENT_SHADER:GL_VERTEX_SHADER);const char*c=i?f:VS;qShaderSource(s,1,&c,0);qCompileShader(s);GLint ok;qGetShaderiv(s,GL_COMPILE_STATUS,&ok);if(!ok){char b[900];qGetShaderInfoLog(s,900,0,b);fprintf(stderr,"HD on the graphics card: %s\n",b);return 0;}qAttachShader(p,s);}qLinkProgram(p);GLint ok;qGetProgramiv(p,GL_LINK_STATUS,&ok);return ok?p:0;}
bool HdGpu::init(Hd&hd,bool force){ if(on)return true;if(!hd.ok())return false;const char*r=(const char*)glGetString(GL_RENDERER);name=r?r:"";for(auto q:{"llvmpipe","softpipe","SwiftShader","GDI Generic","Basic Render"})if(name.find(q)!=std::string::npos&&!force)return false;
#define X(t,n) q##n=(t)SDL_GL_GetProcAddress("gl" #n);if(!q##n)return false;
  GLF(X)
#undef X
  if(!(pc=prog(CS))||!(pf=prog(FS)))return false;GLint al=256;glGetIntegerv(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT,&al);stride=(144*64+32+al-1)/al*al;std::vector<u8> d;
  for(int k=0;k<2;k++)for(auto&l:hd.net[k].l){first[k].push_back((int)(d.size()/stride));auto&W=hd.net[k].w;int nt=(l.in+3)/4;for(int o=0;o<(l.out+3)/4;o++){size_t at=d.size();d.resize(at+stride,0);float*M=(float*)&d[at];for(int t=0;t<9;t++)for(int i=0;i<nt;i++)for(int c=0;c<4;c++)for(int q=0;q<4;q++){int in=i*4+c,out=o*4+q;if(in<l.in&&out<l.out)M[(t*16+i)*16+c*4+q]=W[l.w+(((size_t)(out/32)*3+t/3)*3*l.in+(t%3)*l.in+in)*32+out%32];}for(int q=0;q<4;q++){M[144*16+q]=W[l.b+o*4+q];M[144*16+4+q]=W[l.a+o*4+q];}}}
  qGenBuffers(1,&ubo);qBindBuffer(GL_UNIFORM_BUFFER,ubo);qBufferData(GL_UNIFORM_BUFFER,d.size(),d.data(),GL_STATIC_DRAW);qUniformBlockBinding(pc,qGetUniformBlockIndex(pc,"B"),0);qGenVertexArrays(1,&vao);qGenFramebuffers(2,fb);glGenTextures(4,tex);qActiveTexture(GL_TEXTURE0);
  const int S=(144+24+2)*4;for(int i=0;i<4;i++){glBindTexture(GL_TEXTURE_2D,tex[i]);if(i<2)glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA16F,S,S,0,GL_RGBA,GL_FLOAT,0);else if(i==2)glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA16F,S/4,S/4,0,GL_RGBA,GL_FLOAT,0);else glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,144*3,144*3,0,GL_RGBA,GL_UNSIGNED_BYTE,0);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);}
  qBindFramebuffer(GL_FRAMEBUFFER,fb[0]);qFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tex[0],0);bool good=qCheckFramebufferStatus(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE;qBindFramebuffer(GL_FRAMEBUFFER,0);
  loc[0]=qGetUniformLocation(pc,"cell");loc[1]=qGetUniformLocation(pc,"org");loc[2]=qGetUniformLocation(pc,"nt");loc[3]=qGetUniformLocation(pf,"cell");loc[4]=qGetUniformLocation(pf,"off");loc[5]=qGetUniformLocation(pf,"lim");qUseProgram(pc);qUniform1i(qGetUniformLocation(pc,"s"),0);qUseProgram(pf);qUniform1i(qGetUniformLocation(pf,"s"),0);qUniform1i(qGetUniformLocation(pf,"a"),1);on=good&&glGetError()==GL_NO_ERROR;return on; }
bool HdGpu::start(Hd&hd){ if(!hd.takeTile(t))return false;cw=t.W+2;ch=t.H+2;std::vector<float> p((size_t)cw*ch*4,0);for(int y=0;y<t.H;y++)for(int x=0;x<t.W;x++)for(int c=0;c<3;c++)p[((size_t)(y+1)*cw+x+1)*4+c]=t.in[((size_t)y*t.W+x)*3+c]/255.f;glPixelStorei(GL_UNPACK_ALIGNMENT,1);glBindTexture(GL_TEXTURE_2D,tex[2]);std::vector<float> z(170*170*4,0);glTexSubImage2D(GL_TEXTURE_2D,0,0,0,170,170,GL_RGBA,GL_FLOAT,z.data());glTexSubImage2D(GL_TEXTURE_2D,0,0,0,cw,ch,GL_RGBA,GL_FLOAT,p.data());layer=tile=0;return busy=true; }
void HdGpu::finish(Hd&hd){ qBindFramebuffer(GL_FRAMEBUFFER,fb[1]);qFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tex[3],0);int w=(t.x1-t.x0)*3,h=(t.y1-t.y0)*3;glViewport(0,0,w,h);qUseProgram(pf);qUniform2i(loc[3],cw,ch);qUniform2i(loc[4],t.x0-t.ax,t.y0-t.ay);qUniform2i(loc[5],t.W,t.H);qActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,tex[2]);qActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,tex[(layer-1)&1]);glDrawArrays(GL_TRIANGLES,0,3);std::vector<u8> o((size_t)w*h*4);glPixelStorei(GL_PACK_ALIGNMENT,1);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,o.data());hd.giveTile(t,o.data());busy=false;done++; }
void HdGpu::step(Hd&hd,int n){ if(!on)return;GLint vp[4];glGetIntegerv(GL_VIEWPORT,vp);glDisable(GL_BLEND);qBindVertexArray(vao);qActiveTexture(GL_TEXTURE0);while(n>0){if(!busy&&!start(hd))break;auto&L=hd.net[t.net].l;qUseProgram(pc);qUniform2i(loc[0],cw,ch);
    while(n>0&&layer<(int)L.size()){auto&l=L[layer];int d=layer&1;if(!tile){qBindFramebuffer(GL_FRAMEBUFFER,fb[0]);qFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tex[d],0);glViewport(0,0,cw*4,ch*4);glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT);}else{qBindFramebuffer(GL_FRAMEBUFFER,fb[0]);qFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tex[d],0);}
      glBindTexture(GL_TEXTURE_2D,layer?tex[d^1]:tex[2]);qUniform1i(loc[2],layer?16:1);int nt=(l.out+3)/4;for(;tile<nt&&n>0;tile++,n--){int x=(tile&3)*cw,y=(tile>>2)*ch;glViewport(x+1,y+1,t.W,t.H);qUniform2i(loc[1],x,y);qBindBufferRange(GL_UNIFORM_BUFFER,0,ubo,(GLintptr)(first[t.net][layer]+tile)*stride,144*64+32);glDrawArrays(GL_TRIANGLES,0,3);}
      if(tile>=nt){tile=0;layer++;}}
    if(layer>=(int)L.size()){finish(hd);}}
  qBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(vp[0],vp[1],vp[2],vp[3]);qActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,0);qActiveTexture(GL_TEXTURE0); }
