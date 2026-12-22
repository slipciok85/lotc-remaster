#include "vnet.h"
#include <SDL.h>
#include <SDL_opengl.h>
#include <SDL_opengl_glext.h>
#include <vector>
#include <cstring>
#include <cstdio>
extern const unsigned short kVidNet[]; extern const int kVidNetN; // half floats: for each layer weights [out][in][3][3], then biases
#define GLF(X) X(PFNGLCREATESHADERPROC,CreateShader)X(PFNGLSHADERSOURCEPROC,ShaderSource)X(PFNGLCOMPILESHADERPROC,CompileShader)X(PFNGLGETSHADERIVPROC,GetShaderiv)X(PFNGLGETSHADERINFOLOGPROC,GetShaderInfoLog)X(PFNGLCREATEPROGRAMPROC,CreateProgram)X(PFNGLATTACHSHADERPROC,AttachShader)X(PFNGLLINKPROGRAMPROC,LinkProgram)X(PFNGLGETPROGRAMIVPROC,GetProgramiv)X(PFNGLUSEPROGRAMPROC,UseProgram)X(PFNGLGETUNIFORMLOCATIONPROC,GetUniformLocation)X(PFNGLUNIFORM1IPROC,Uniform1i)X(PFNGLUNIFORM2IPROC,Uniform2i)X(PFNGLUNIFORM1FPROC,Uniform1f)X(PFNGLGENVERTEXARRAYSPROC,GenVertexArrays)X(PFNGLBINDVERTEXARRAYPROC,BindVertexArray)X(PFNGLGENBUFFERSPROC,GenBuffers)X(PFNGLBINDBUFFERPROC,BindBuffer)X(PFNGLBUFFERDATAPROC,BufferData)X(PFNGLBINDBUFFERRANGEPROC,BindBufferRange)X(PFNGLGETUNIFORMBLOCKINDEXPROC,GetUniformBlockIndex)X(PFNGLUNIFORMBLOCKBINDINGPROC,UniformBlockBinding)X(PFNGLGENFRAMEBUFFERSPROC,GenFramebuffers)X(PFNGLBINDFRAMEBUFFERPROC,BindFramebuffer)X(PFNGLFRAMEBUFFERTEXTURE2DPROC,FramebufferTexture2D)X(PFNGLCHECKFRAMEBUFFERSTATUSPROC,CheckFramebufferStatus)X(PFNGLACTIVETEXTUREPROC,ActiveTexture)
#define X(t,n) static t v##n;
GLF(X)
#undef X
static const int C=16,N=6; // channels are kept four to a tile, tiles side by side on a 4 x 2 sheet
static const char*VS="#version 330 core\nvoid main(){vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2);gl_Position=vec4(p*2.-1.,0,1);}";
static const char*CS=R"(#version 330 core
out vec4 o;layout(std140)uniform B{mat4 M[36];vec4 bi;};uniform sampler2D s;uniform ivec2 sz,org;uniform int nt;uniform float slope;
void main(){ivec2 p=ivec2(gl_FragCoord.xy)-org;vec4 v=bi;for(int t=0;t<9;t++){ivec2 q=clamp(p+ivec2(t%3-1,t/3-1),ivec2(0),sz-1);if(nt==1)v+=M[t*4]*vec4(texelFetch(s,q,0).rgb-.5,0.);else for(int i=0;i<4;i++)v+=M[t*4+i]*texelFetch(s,q+ivec2(i,0)*sz,0);}o=max(v,0.)+slope*min(v,0.);})";
static const char*FS=R"(#version 330 core
out vec4 o;uniform sampler2D s,a;uniform ivec2 sz;vec3 A(ivec2 p){return texelFetch(a,clamp(p,ivec2(0),sz-1),0).rgb;}
void main(){ivec2 p=ivec2(gl_FragCoord.xy),q=p/3,m=p-q*3;vec2 f=(vec2(p)+.5)/3.-.5;ivec2 b=ivec2(floor(f));f-=vec2(b);vec3 c=mix(mix(A(b),A(b+ivec2(1,0)),f.x),mix(A(b+ivec2(0,1)),A(b+ivec2(1,1)),f.x),f.y);
 for(int k=0;k<3;k++){int h=k*9+m.y*3+m.x,t=h>>2;c[k]+=texelFetch(s,q+ivec2(t&3,t>>2)*sz,0)[h&3];}o=vec4(clamp(c,0.,1.),texelFetch(a,q,0).a);})";
static GLuint prog(const char*f){GLuint p=vCreateProgram();for(int i=0;i<2;i++){GLuint s=vCreateShader(i?GL_FRAGMENT_SHADER:GL_VERTEX_SHADER);const char*c=i?f:VS;vShaderSource(s,1,&c,0);vCompileShader(s);GLint ok;vGetShaderiv(s,GL_COMPILE_STATUS,&ok);if(!ok){char b[900];vGetShaderInfoLog(s,900,0,b);fprintf(stderr,"HD videos: %s\n",b);return 0;}vAttachShader(p,s);}vLinkProgram(p);GLint ok;vGetProgramiv(p,GL_LINK_STATUS,&ok);return ok?p:0;}
static float half(unsigned short h){unsigned s=(h&0x8000u)<<16,e=h>>10&31,m=h&1023,r;if(!e){float f=m/16777216.f;return s?-f:f;}r=s|(e+112)<<23|m<<13;float f;memcpy(&f,&r,4);return f;}
bool VidNet::init(){ if(st)return st>0;st=-1;
#define X(t,n) v##n=(t)SDL_GL_GetProcAddress("gl" #n);if(!v##n)return false;
  GLF(X)
#undef X
  if(!(pc=prog(CS))||!(pf=prog(FS)))return false;GLint al=256;glGetIntegerv(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT,&al);stride=(36*64+16+al-1)/al*al;std::vector<unsigned char> d;const unsigned short*w=kVidNet;
  for(int l=0;l<N;l++){int in=l?C:3,out=l<N-1?C:27;for(int o=0;o<(out+3)/4;o++){size_t at=d.size();d.resize(at+stride,0);float*M=(float*)&d[at];for(int q=0;q<4&&o*4+q<out;q++){for(int i=0;i<in;i++)for(int t=0;t<9;t++)M[(t*4+i/4)*16+i%4*4+q]=half(w[((size_t)(o*4+q)*in+i)*9+t]);M[36*16+q]=half(w[(size_t)out*in*9+o*4+q]);}}w+=(size_t)out*in*9+out;}
  if(w-kVidNet!=kVidNetN)return false;
  vGenBuffers(1,&ubo);vBindBuffer(GL_UNIFORM_BUFFER,ubo);vBufferData(GL_UNIFORM_BUFFER,d.size(),d.data(),GL_STATIC_DRAW);vUniformBlockBinding(pc,vGetUniformBlockIndex(pc,"B"),0);vGenVertexArrays(1,&vao);vGenFramebuffers(2,fb);glGenTextures(2,tex);
  loc[0]=vGetUniformLocation(pc,"sz");loc[1]=vGetUniformLocation(pc,"org");loc[2]=vGetUniformLocation(pc,"nt");loc[3]=vGetUniformLocation(pc,"slope");loc[4]=vGetUniformLocation(pf,"sz");vUseProgram(pc);vUniform1i(vGetUniformLocation(pc,"s"),0);vUseProgram(pf);vUniform1i(vGetUniformLocation(pf,"s"),0);vUniform1i(vGetUniformLocation(pf,"a"),1);st=1;return true; }
void VidNet::run(unsigned src,int w,int h,unsigned fbo){ vBindVertexArray(vao);vActiveTexture(GL_TEXTURE0);glDisable(GL_BLEND);
  if(w!=W||h!=H){W=w;H=h;for(int i=0;i<2;i++){glBindTexture(GL_TEXTURE_2D,tex[i]);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA16F,w*4,h*2,0,GL_RGBA,GL_FLOAT,nullptr);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);vBindFramebuffer(GL_FRAMEBUFFER,fb[i]);vFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tex[i],0);if(vCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE){st=-1;return;}}}
  vUseProgram(pc);vUniform2i(loc[0],w,h);int at=0;for(int l=0;l<N;l++){vBindFramebuffer(GL_FRAMEBUFFER,fb[l&1]);glBindTexture(GL_TEXTURE_2D,l?tex[(l-1)&1]:src);vUniform1i(loc[2],l?4:1);vUniform1f(loc[3],l<N-1?.1f:1.f);for(int o=0;o<(l<N-1?4:7);o++,at++){glViewport((o&3)*w,(o>>2)*h,w,h);vUniform2i(loc[1],(o&3)*w,(o>>2)*h);vBindBufferRange(GL_UNIFORM_BUFFER,0,ubo,(GLintptr)at*stride,36*64+16);glDrawArrays(GL_TRIANGLES,0,3);}}
  vBindFramebuffer(GL_FRAMEBUFFER,fbo);glViewport(0,0,w*3,h*3);vUseProgram(pf);vUniform2i(loc[4],w,h);vActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,src);vActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,tex[(N-1)&1]);glDrawArrays(GL_TRIANGLES,0,3); }
