#include <unordered_map>
#include "gfx.h"
#include <cmath>
#include <algorithm>
#include <SDL_opengl.h>
#include <SDL_opengl_glext.h>
#define STB_TRUETYPE_IMPLEMENTATION
#include "../third_party/stb_truetype.h"
extern const unsigned char kFontTitle[],kFontText[];
#define GLF(X) X(PFNGLCREATESHADERPROC,CreateShader)X(PFNGLSHADERSOURCEPROC,ShaderSource)X(PFNGLCOMPILESHADERPROC,CompileShader)X(PFNGLGETSHADERIVPROC,GetShaderiv)X(PFNGLGETSHADERINFOLOGPROC,GetShaderInfoLog)X(PFNGLCREATEPROGRAMPROC,CreateProgram)X(PFNGLATTACHSHADERPROC,AttachShader)X(PFNGLLINKPROGRAMPROC,LinkProgram)X(PFNGLGETPROGRAMIVPROC,GetProgramiv)X(PFNGLUSEPROGRAMPROC,UseProgram)X(PFNGLGETUNIFORMLOCATIONPROC,GetUniformLocation)X(PFNGLUNIFORM1IPROC,Uniform1i)X(PFNGLUNIFORM1FPROC,Uniform1f)X(PFNGLUNIFORM2FPROC,Uniform2f)X(PFNGLUNIFORM4FPROC,Uniform4f)X(PFNGLUNIFORM3FVPROC,Uniform3fv)X(PFNGLUNIFORM4FVPROC,Uniform4fv)X(PFNGLUNIFORM2FVPROC,Uniform2fv)X(PFNGLUNIFORM1FVPROC,Uniform1fv)X(PFNGLGENVERTEXARRAYSPROC,GenVertexArrays)X(PFNGLBINDVERTEXARRAYPROC,BindVertexArray)X(PFNGLGENBUFFERSPROC,GenBuffers)X(PFNGLBINDBUFFERPROC,BindBuffer)X(PFNGLBUFFERDATAPROC,BufferData)X(PFNGLENABLEVERTEXATTRIBARRAYPROC,EnableVertexAttribArray)X(PFNGLVERTEXATTRIBPOINTERPROC,VertexAttribPointer)X(PFNGLGENFRAMEBUFFERSPROC,GenFramebuffers)X(PFNGLBINDFRAMEBUFFERPROC,BindFramebuffer)X(PFNGLFRAMEBUFFERTEXTURE2DPROC,FramebufferTexture2D)X(PFNGLGENERATEMIPMAPPROC,GenerateMipmap)X(PFNGLACTIVETEXTUREPROC,ActiveTexture)
#define X(t,n) static t p##n;
GLF(X)
#undef X
static const char*VS="#version 330 core\nout vec2 uv;void main(){vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2);uv=p;gl_Position=vec4(p*2.-1.,0,1);}";
static const char*FX=R"(#version 330 core
in vec2 uv;out vec4 o;uniform sampler2D c,wt;uniform vec2 sz;uniform float t,left,lb,amb;uniform int fl,wat,sh,ice,nl,nc;uniform vec4 L[4],C[6],hero;uniform vec4 K[4],pr[24];uniform vec2 wl[10];uniform float st[6];uniform int nw,npr;
#define T(u,l) textureLod(c,u,(l)+lb)
float h(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453);} float n(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h(i),h(i+vec2(1,0)),f.x),mix(h(i+vec2(0,1)),h(i+vec2(1,1)),f.x),f.y);} float fb(vec2 p){return n(p)*.55+n(p*2.1+7.)*.3+n(p*4.3)*.15;}
float hot(vec3 q){return smoothstep(.45,.95,q.r)*smoothstep(.12,.45,q.r-q.b)*smoothstep(.15,.5,q.g);}
float body(vec2 p,float l){return smoothstep(.66,.98,T(p/sz,l).a);}
float shade(vec2 q,float r){float s=body(q,1.)*2.;for(int i=0;i<8;i++){float a=float(i)*.7854+.3;s+=body(q+vec2(cos(a),sin(a))*r*(i%2==0?1.:.55),1.+r*.12);}return smoothstep(.08,.72,s/10.);}
float base(float x){if(nw<2||x<wl[0].x||x>wl[nw-1].x)return -1e4;for(int i=1;i<nw;i++)if(x<=wl[i].x)return mix(wl[i-1].y,wl[i].y,(x-wl[i-1].x)/max(wl[i].x-wl[i-1].x,.01));return -1e4;}
float flick(int i){float f=K[i].w;return 1.+f*((n(vec2(t*7.,float(i)*9.))-.5)*.45+(n(vec2(t*17.,float(i)*5.))-.5)*.2);}
void main(){vec2 p=uv*sz,w=p+vec2(left,0);vec2 q=uv; vec4 s0=texture(c,uv);
 if((fl&64)!=0&&s0.a<.2){float g=hot(T(uv+vec2(0,.06),4.).rgb);q+=vec2(sin(p.y*.25+t*5.)*.0016,sin(p.x*.2+t*4.)*.001)*g*1.5;}
 vec4 s=texture(c,q);if(s.a>.2&&s0.a<.2)s=s0;vec3 col=s.rgb;float bg=max(1.-smoothstep(.1,.3,s.a),1.-smoothstep(.03,.05,abs(s.a-.5))),ch=smoothstep(.8,.97,s.a);
 vec2 W=texture(wt,uv).rg;float wet=0.;
 if(wat>0&&W.r>.01&&s.a<.2){wet=W.r;float top=W.g*sz.y,d=p.y-top;
  if(ice>0){vec2 g=vec2(n(w*.035)-.5,n(w*.035+40.)-.5);vec2 r=vec2(p.x+g.x*16.,top-d*.75+g.y*20.);if(hero.w>0.&&abs(p.x-hero.x)<hero.z*1.6&&p.y>hero.y-3.){vec2 m=vec2(p.x+g.x*6.,2.*hero.y-p.y);float a=body(m,1.5);r=mix(r,m,a);}
   vec3 rf=T(clamp(r/sz,vec2(.002),vec2(.998)),1.6).rgb;float f=W.r*(.16+.16*smoothstep(0.,150.,d));col=mix(col,rf,f);float gl=smoothstep(.62,.9,n(w*vec2(.05,.16)))*smoothstep(.5,.8,n(w*vec2(.6,1.1)+3.));col+=gl*W.r*T(uv,4.).rgb*.22;}
  else{float rp=(n(vec2(w.x*.05,p.y*.35-t*1.1))-.5)*(1.6+d*.045)+sin(p.y*.5+t*2.)*.45;vec2 r=vec2(p.x+rp,top-d*.9+rp*.5);
   if(hero.w>0.&&abs(p.x-hero.x)<hero.z*1.6&&p.y>hero.y-4.){vec2 m=vec2(p.x+rp,2.*hero.y-p.y);if(texture(c,m/sz).a>.9)r=m;}
   vec3 rf=T(clamp(r/sz,vec2(.002),vec2(.998)),.6).rgb;float k=W.r*(.22+.2*smoothstep(0.,120.,d));col=mix(col,rf*vec3(.85,.95,1.05),k);
   float a=n(vec2(w.x*.05+t*.35,p.y*.42-t*.6)),b=n(vec2(w.x*.11-t*.25,p.y*.8+t*.4));if(hero.w>0.){vec2 e=(p-hero.xy)*vec2(1.,2.6);float d2=length(e),R=hero.z;float rg=sin(d2*.42-t*4.2)*exp(-abs(d2-R*1.2)/(R*.8))*smoothstep(R*.4,R*.9,d2);col+=rg*W.r*T(uv,4.).rgb*.22;}float g=smoothstep(.62,.95,a*b*1.9);col+=g*W.r*T(uv,4.).rgb*.55;}}
 float lsum=0.;vec3 glow=vec3(0);float dark=1.;
 for(int i=0;i<nl;i++)lsum+=L[i].z;
 if(sh>0){
  // shadows: the outline of every character, laid on the ground away from each light, softer with distance
  if(bg>.05){vec2 gp=p;float up=0.,yb=nc>0?base(p.x):-1e4;if(p.y<yb){up=yb-p.y;gp.y=yb;}else if(st[4]>0.&&p.x>st[0]+(p.y-st[1])*st[5]&&p.x<st[2]+(p.y-st[1])*st[5]&&p.y>st[1]&&p.y<st[3]){float u=(p.y-st[1])/st[4],f=fract(u);gp.y=st[1]+st[4]*(floor(u)+min(f/.45,1.));up=f>.45?(1.-f)*st[4]:0.;}
   for(int k=0;k<nc;k++){vec4 a=C[k];float sole=max(5.,a.z*.2);vec2 e=(p-a.xy+vec2(0,sole*.9))/vec2(a.z*1.15,a.z*.3);dark*=1.-.7*exp(-dot(e,e)*2.);
    for(int i=0;i<nl;i++){vec2 d=a.xy-L[i].xy;float m=length(d*vec2(1.,1.6));vec2 v=d/(m+90.);float ly=v.y*.62;ly=(d.y>=-30.?1.:-1.)*max(abs(ly),.13);float lx=v.x*1.15,m2=0.,hs=0.;
     for(int f=0;f<2;f++){float hh=(gp.y-a.y+(ly>0.?sole*(f==0?.9:2.1):-sole*.2))/ly;if(hh<-1.||hh>a.w*(f==0?1.05:.42))continue;float sx=gp.x-a.x-lx*hh;hh+=up;if(hh>a.w*1.05)continue;if(abs(sx)>a.z*1.9)continue;float q=shade(vec2(a.x+sx,a.y-1.-hh),1.+hh*.024)*(f==0?1.:1.-smoothstep(a.w*.25,a.w*.42,hh));if(q>m2){m2=q;hs=max(hh,0.);}}
     if(m2>0.){float att=1./(1.+pow(m/L[i].w,2.));float share=L[i].z*att/(lsum*.55+amb*.45);dark*=1.-clamp(m2*share*1.35,0.,.72)*(1.-.6*clamp(hs/a.w,0.,1.))*(1.-wet*.6);}}}
   dark=max(dark,.24);for(int i=0;i<npr;i++){vec2 e=(p-pr[i].xy)/vec2(pr[i].z,pr[i].z*.42);float q=dot(e,e);if(q<6.)col*=mix(vec3(1),vec3(.66,.72,.84),pr[i].w*exp(-q*q)*bg*smoothstep(.25,.6,dot(col,vec3(.33))));}
   col*=mix(1.,dark,bg);}
  // light: characters are shaded as rounded bodies, scenery near a flame breathes with it
  vec3 nr=vec3(0,0,1);if(ch>0.){vec2 g=vec2(0);for(int i=0;i<2;i++){float r=i==0?5.:13.,l=i==0?1.6:3.;g+=vec2(body(p+vec2(r,0),l)-body(p-vec2(r,0),l),body(p+vec2(0,r),l)-body(p-vec2(0,r),l));}nr=normalize(vec3(-g*1.25,.8));}
  vec3 lit=vec3(0);float rimv=pow(1.-nr.z,1.5);vec3 rim=vec3(0);
  for(int i=0;i<nl;i++){vec2 d=L[i].xy-p;float m=length(d);float att=L[i].z/(1.+pow(m/L[i].w,2.))*flick(i);vec3 l=normalize(vec3(d,70.+m*.35));float df=max(dot(nr,l),0.);lit+=K[i].rgb*att*df;rim+=K[i].rgb*att*max(dot(normalize(nr.xy+1e-4),normalize(d+1e-4)),0.)*rimv;glow+=K[i].rgb*att*K[i].w*(.2+(flick(i)-1.)*1.1);}
  vec3 a=T(uv,6.).rgb,b=T(uv,9.).rgb;vec3 tint=clamp((a+.08)/(b+.08),.6,1.5);
  vec3 full=(mix(vec3(1),tint,.3)*(.62+.18*amb)+lit*.75);col=mix(col,col*full+rim*(col+.12)*.8,ch);col+=col*glow*(1.-ch);
  float ob=smoothstep(.55,.62,s.a)*(1.-smoothstep(.66,.75,s.a));col*=mix(vec3(1),mix(vec3(1),tint,.15),ob);}
 if((fl&(64|2))!=0){float g=hot(col)*bg;float f=.75+.5*n(vec2(w.x*.02,p.y*.03-t*.7)+t*.15);col*=mix(1.,f*1.18,g);}
 if((fl&8)!=0){float a=w.x*.012-p.y*.0055;float r=smoothstep(.5,.85,fb(vec2(a*2.6+t*.03,t*.05)))*(1.-p.y/sz.y);col+=(1.-col)*r*vec3(1.,.93,.7)*.24*(.4+T(uv,5.).rgb);}
 if((fl&4)!=0){float f=fb(vec2(w.x*.006+t*.05,p.y*.014-t*.012));f=smoothstep(.35,.9,f)*smoothstep(.15,.95,uv.y);vec3 a=T(uv,7.).rgb*1.2+.03;col=mix(col,a,f*.32*(ch>.5?.35:1.));}
 if(abs(s.a-.25)<.05)col=s0.rgb; o=vec4(col,s.a);})";
static const char*EP=R"(#version 330 core
in vec2 uv;out vec4 o;uniform sampler2D c;uniform vec2 sz;
bool eq(vec4 a,vec4 b){vec3 d=abs(a.rgb-b.rgb);return d.r+d.g+d.b<.045&&abs(a.a-b.a)<.3;}
void main(){ivec2 p=ivec2(gl_FragCoord.xy)/2,f=ivec2(gl_FragCoord.xy)&1,m=ivec2(sz)-1;
#define T(x,y) texelFetch(c,clamp(p+ivec2(x,y),ivec2(0),m),0)
 vec4 E=T(0,0),B=T(0,-1),D=T(-1,0),F=T(1,0),H=T(0,1);vec4 a=f.x==0?D:F,b=f.y==0?B:H,a2=f.x==0?F:D,b2=f.y==0?H:B;o=(eq(a,b)&&!eq(a,b2)&&!eq(b,a2))?mix(E,a,.85):E;})";
static const char*FS=R"(#version 330 core
in vec2 uv;out vec4 o;uniform sampler2D c,nt,bt;uniform vec2 sz,os,rs;uniform float t,left,br,fade,vx,lb;uniform int md,fl,bl,pt,crt,vid,cs,np;uniform float off;uniform vec3 pal[64];
float h(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453);} vec2 h2(vec2 p){return vec2(h(p),h(p+17.3));}
vec3 up(vec2 u){vec2 s=vec2(textureSize(c,0)),p=u*s-.5,i=floor(p),f=p-i;vec3 k[16];float l[16];for(int y=0;y<4;y++)for(int x=0;x<4;x++){vec3 v=texelFetch(c,clamp(ivec2(i)+ivec2(x-1,y-1),ivec2(0),ivec2(s)-1),0).rgb;k[y*4+x]=v;l[y*4+x]=dot(v,vec3(.3,.59,.11));}
 vec2 g=vec2(0);for(int y=0;y<3;y++)for(int x=0;x<3;x++){float a=l[y*4+x],b=l[y*4+x+1],d=l[y*4+x+4],e=l[y*4+x+5];float w=(1.-abs(float(x)-f.x)*.45)*(1.-abs(float(y)-f.y)*.45);w=max(w,.05);g+=w*vec2(b+e-a-d,d+e-a-b);}
 float m=length(g);vec2 d=m>1e-4?g/m:vec2(1,0);float an=clamp(m*1.6,0.,1.);vec3 q=vec3(0);float W=0.;vec3 mn=vec3(9),mx=vec3(-9);
 for(int y=0;y<4;y++)for(int x=0;x<4;x++){vec2 r=vec2(x-1,y-1)-f;float a=dot(r,d),b=dot(r,vec2(-d.y,d.x));a*=mix(1.,1.22,an);b*=mix(1.,.62,an);float r2=min(a*a+b*b,4.);float w=(.4*r2-1.);float v=(.25*r2-1.);float e=(25./16.*w*w-9./16.)*v*v;q+=k[y*4+x]*e;W+=e;if(x>0&&x<3&&y>0&&y<3){mn=min(mn,k[y*4+x]);mx=max(mx,k[y*4+x]);}}
 return clamp(q/W,mn,mx);}
float part(vec2 p,float sc,vec2 v,float dens,float r){p=p/sc+v*t;vec2 i=floor(p),f=fract(p);float a=0.;ivec2 lo=ivec2(f.x<.38?-1:0,f.y<.38?-1:0),hi=ivec2(f.x>.62?1:0,f.y>.62?1:0);for(int y=lo.y;y<=hi.y;y++)for(int x=lo.x;x<=hi.x;x++){vec2 g=vec2(x,y);if(h(i+g+3.7)<dens){vec2 k=h2(i+g);float z=.5+h(i+g+9.1);vec2 q=g+k+.25*sin(t*(.6+k.x)+k.yx*6.28)-f;a+=smoothstep(r*z,0.,length(q))*z;}}return a;}
float lum(vec3 q){return dot(q,vec3(.3,.59,.11));}
vec4 src(ivec2 p){return texelFetch(c,clamp(p,ivec2(0),ivec2(sz)-1),0);}
// One cell of the pixel-art picture: scenery becomes flat clusters with hard edges, characters keep their ink outlines.
vec4 cell(ivec2 k){ivec2 b=k*cs-ivec2(int(off),0);if(cs==1)return src(b);vec4 q[4];int ch=0;for(int i=0;i<4;i++){q[i]=src(b+ivec2(i&1,i>>1));if(vid>0)q[i].a=1.;if(q[i].a>.9)ch++;}
 if(ch>=2){float m=0.,mx=0.;for(int i=0;i<4;i++)if(q[i].a>.9)mx=max(mx,lum(q[i].rgb));vec3 dk=vec3(0),lt=vec3(0);float nd=0.,nl=0.;for(int i=0;i<4;i++)if(q[i].a>.9){if(lum(q[i].rgb)<.1&&mx>.2){dk+=q[i].rgb;nd++;}else{lt+=q[i].rgb;nl++;}}return vec4(nd>=2.||nl<1.?dk/max(nd,1.):lt/nl,1.);}
 float ui=0.;for(int i=0;i<4;i++)if(abs(q[i].a-.25)<.05)ui++;if(ui>=2.){for(int i=0;i<4;i++)if(abs(q[i].a-.25)<.05)return q[i];}
 vec3 best=q[0].rgb;float bv=1e9;for(int j=0;j<4;j++){ivec2 o0=b+ivec2((j&1)*3-2,(j>>1)*3-2);vec3 s=vec3(0);float s2=0.,n=0.;for(int y=0;y<3;y++)for(int x=0;x<3;x++){vec4 v=src(o0+ivec2(x,y));if(v.a>.9)continue;s+=v.rgb;s2+=dot(v.rgb,v.rgb);n++;}if(n<3.)continue;s/=n;float v=s2/n-dot(s,s);if(v<bv){bv=v;best=s;}}
 float g=lum(best);return vec4(clamp(mix(vec3(g),best,1.14),0.,1.),q[0].a>.9?0.:q[0].a);}
float bay(ivec2 p){int x=p.x&3,y=p.y&3,a=x^y;return (float(((a&1)<<3)|((y&1)<<2)|((a&2))|((y&2)>>1))+.5)/16.-.5;}
void main(){vec2 u=md==3?(vec2(floor(gl_FragCoord.xy)*float(cs))-vec2(off,0)+.5*float(cs))/sz:vec2(uv.x,1.-uv.y);vec3 col;float al=0.;
 if(md==0)col=up(u);else if(md==3){vec4 q=cell(ivec2(gl_FragCoord.xy));col=q.rgb;al=q.a;}else if(md==1){vec2 s=vec2(textureSize(c,0)),p=(u*sz+vec2(off,0))/float(cs),f=fract(p),sc=os/sz*float(cs);vec2 b=clamp(f*sc,0.,.5)+clamp((f-1.)*sc+.5,0.,.5);col=texture(c,(floor(p)+b)/s).rgb;}else col=texture(c,u).rgb;
 vec2 p=u*sz;
 if(vid>0&&(p.x<vx||p.x>sz.x-vx)){float e=p.x<vx?vx+(vx-p.x)*.8:sz.x-vx-(p.x-sz.x+vx)*.8;float d=(p.x<vx?vx-p.x:p.x-sz.x+vx)/max(vx,1.);col=textureLod(nt,vec2(e/sz.x,u.y),4.5+lb).rgb*(.55-.45*d);}
 if(bl>0){vec3 b=texture(bt,u).rgb*7.;float av=lum(textureLod(nt,vec2(.5),9.+lb).rgb);col+=b*.15*max(1.-col,0.)*(1.-av*.75);vec3 k=col;col=mix(col,col*col*(3.-2.*col),.18);}
 if(pt>0&&vid==0){vec2 w=p+vec2(left*.9,0);vec3 a=textureLod(nt,u,4.+lb).rgb;
  if((fl&1)!=0){float s=part(w,26.,vec2(.25,-1.5),.5,.07)+part(w+99.,48.,vec2(.45,-1.2),.45,.06)*.9+part(w+31.,90.,vec2(.6,-.9),.35,.05)*.7;col=mix(col,vec3(.93,.96,1.),clamp(s,0.,.85));}
  if((fl&2)!=0){float s=part(w,60.,vec2(-.12,.42),.35,.03)+part(w+50.,34.,vec2(.1,.6),.22,.035);col+=s*vec3(1.,.5,.13)*(.6+.4*sin(t*7.+w.x))*(.35+.65*u.y);}
  if((fl&16)!=0){float s=part(w,70.,vec2(.03,.02),.4,.022);col+=s*(a*.9+.08)*.5;}
  if((fl&32)!=0){float s=part(w,110.,vec2(.05,.03),.4,.03);col+=s*vec3(.55,1.,.45)*(.5+.5*sin(t*2.+floor(w.x/110.)*2.));}
  if((fl&128)!=0){float s=part(w,130.,vec2(-.22,-.3),.35,.028);col=mix(col,vec3(.62,.6,.22)*(.4+a),clamp(s,0.,.8));}}
 if(crt>0){float l=.5+.5*cos(u.y*sz.y*6.28318);col*=1.12*mix(1.,.72,l*(1.-dot(col,vec3(.33))*.5));int k=int(gl_FragCoord.x)%3;col*=vec3(k==0?1.06:.95,k==1?1.06:.95,k==2?1.06:.95);}
 if(md==3){ivec2 k=ivec2(gl_FragCoord.xy)+ivec2((int(left)+int(off))/cs,0);float d=bay(k)*(vid>0?0.:al>.9?.012:cs==1?.02:.05);col=clamp(col+d*(.35+lum(col)*1.3),0.,1.);
  if(vid>0)col=pow(floor(pow(max(col,0.),vec3(.6))*18.+.5)/18.,vec3(1./.6));else if(al>.9)col=floor(col*20.+.5)/20.;else if(np>0){float bd=1e9;vec3 r=col;for(int i=0;i<np;i++){vec3 e=(pal[i]-col)*vec3(1.4,2.,1.1);float q=dot(e,e);if(q<bd){bd=q;r=pal[i];}}col=r;}else col=floor(col*11.+.5)/11.;o=vec4(col,1.);return;}
 vec2 v=uv-.5;if(bl>0)col*=1.-dot(v,v)*.45;col=pow(max(col,0.),vec3(1./br));o=vec4(col*fade,1.);o.rgb+=(h(gl_FragCoord.xy+t)-.5)/255.;})";
static const char*BL=R"(#version 330 core
in vec2 uv;out vec4 o;uniform sampler2D c;uniform float lb;void main(){vec3 b=vec3(0);for(int i=2;i<7;i++)b+=max(textureLod(c,uv,float(i)+lb).rgb-.42,0.);o=vec4(b*.2,1.);})";
static const char*CV="#version 330 core\nuniform vec4 r;uniform vec2 sz;out vec2 u,p;void main(){vec2 q=vec2(gl_VertexID&1,gl_VertexID>>1);u=q;p=r.xy+q*r.zw;gl_Position=vec4(p/sz*2.-1.,0,1);}";
static const char*CF="#version 330 core\nin vec2 u,p;layout(location=0,index=0)out vec4 o;layout(location=0,index=1)out vec4 k;uniform sampler2D c,b;uniform vec4 br;uniform int kd;uniform float mk,g;void main(){vec4 t=texture(c,u);if(kd==1)t.rgb=texture(b,(p-br.xy)/br.zw).rgb;o=vec4(kd==2?t.rgb*g:t.rgb*t.a*g,mk*t.a);k=vec4(t.a);}";
static const char*UV="#version 330 core\nlayout(location=0)in vec4 a;layout(location=1)in vec4 b;out vec4 k;out vec2 u;uniform vec2 s;void main(){k=b;u=a.zw;gl_Position=vec4(a.x/s.x*2.-1.,1.-a.y/s.y*2.,0,1);}";
static const char*UF="#version 330 core\nin vec4 k;in vec2 u;out vec4 o;uniform sampler2D c;uniform int m;uniform float px;void main(){vec2 u=u;if(px>1.&&m>0&&m<3){vec2 f=gl_FragCoord.xy,g=(floor(f/px)+.5)*px-f;u=u+dFdx(u)*g.x+dFdy(u)*g.y;if(m==1&&(u.x<0.||u.y<0.||u.x>1.||u.y>1.))discard;}if(m==0){float a=texture(c,u).r;o=vec4(k.rgb,k.a*a);}else if(m==1||m==3){o=k*textureLod(c,u,0.);if(px>1.&&m==1){o.a=smoothstep(.35,.65,o.a/max(k.a,.01))*k.a;o.rgb=floor(o.rgb*13.+.5)/13.;}}else{float d=length(u);o=vec4(k.rgb,k.a*pow(max(0.,1.-d),2.));}}";
static GLuint P[6],vao,uvao,vbo,tx[8],fbo[5];static int aw=0,ah=0,cw=0,ch=0,as=0;struct HT{GLuint t;size_t n;u32 use;};static std::unordered_map<u64,HT> ht;static size_t htN=0;static u32 htU=0;static float uiPx=0;static GLuint fnt[2];static stbtt_packedchar pc[2][2][384];static const int SZ[2][2]={{110,44},{34,64}};static float asc[2];
struct Vx{float x,y,u,v;float r,g,b,a;};static std::vector<Vx> vb;static int cm=-1;static GLuint ct=0;static GLuint img[160];static int iw[160],ih[160];
static GLuint prog(const char*v,const char*f,std::string&e){GLuint p=pCreateProgram();for(int i=0;i<2;i++){GLuint s=pCreateShader(i?GL_FRAGMENT_SHADER:GL_VERTEX_SHADER);const char*c=i?f:v;pShaderSource(s,1,&c,0);pCompileShader(s);GLint ok;pGetShaderiv(s,GL_COMPILE_STATUS,&ok);if(!ok){char b[2000];pGetShaderInfoLog(s,2000,0,b);e=b;return 0;}pAttachShader(p,s);}pLinkProgram(p);GLint ok;pGetProgramiv(p,GL_LINK_STATUS,&ok);if(!ok){e="link";return 0;}return p;}
// Names are string literals, so their address identifies them.
static GLint U(int p,const char*n){static std::unordered_map<const char*,GLint> m[6];auto i=m[p].find(n);return i!=m[p].end()?i->second:m[p][n]=pGetUniformLocation(P[p],n);}
static void par(GLenum mn,GLenum mg){glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,mn);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,mg);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);}
bool Gfx::hasTex(u64 k){auto i=ht.find(k);if(i==ht.end())return false;i->second.use=htU;return true;}
void Gfx::putTex(u64 k,int w,int h,const u8*d){ pActiveTexture(GL_TEXTURE0);GLuint t;glGenTextures(1,&t);glBindTexture(GL_TEXTURE_2D,t);glPixelStorei(GL_UNPACK_ALIGNMENT,1);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,d);par(GL_LINEAR,GL_LINEAR);size_t n=(size_t)w*h*4;ht[k]={t,n,htU};htN+=n;while(htN>(600u<<20)){auto b=ht.end();for(auto i=ht.begin();i!=ht.end();++i)if(i->second.use+2<htU&&(b==ht.end()||i->second.use<b->second.use))b=i;if(b==ht.end())break;glDeleteTextures(1,&b->second.t);htN-=b->second.n;ht.erase(b);} }
bool Gfx::init(std::string&e,bool hid,int w,int h){ SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,3);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,3);SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_CORE);SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
  win=SDL_CreateWindow("Warcraft Adventures: Lord of the Clans - Remaster",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,w,h,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI|(hid?SDL_WINDOW_HIDDEN:0));if(!win){e=SDL_GetError();return false;}ctx=SDL_GL_CreateContext(win);if(!ctx){e=std::string("OpenGL 3.3 is required. ")+SDL_GetError();return false;}SDL_GL_SetSwapInterval(1);
#define X(t,n) p##n=(t)SDL_GL_GetProcAddress("gl" #n);if(!p##n){e="missing gl" #n;return false;}
  GLF(X)
#undef X
  const char*s[6][2]={{VS,FX},{VS,EP},{VS,FS},{UV,UF},{CV,CF},{VS,BL}};for(int i=0;i<6;i++)if(!(P[i]=prog(s[i][0],s[i][1],e))){e="shader "+std::to_string(i)+": "+e;return false;}
  pGenVertexArrays(1,&vao);pGenVertexArrays(1,&uvao);pGenBuffers(1,&vbo);glGenTextures(8,tx);pGenFramebuffers(5,fbo);glGenTextures(2,fnt);glGenTextures(160,img);
  pBindVertexArray(uvao);pBindBuffer(GL_ARRAY_BUFFER,vbo);pEnableVertexAttribArray(0);pVertexAttribPointer(0,4,GL_FLOAT,0,32,0);pEnableVertexAttribArray(1);pVertexAttribPointer(1,4,GL_FLOAT,0,32,(void*)16);
  for(int f=0;f<2;f++){const u8*d=f?kFontText:kFontTitle;std::vector<u8> a(2048*2048);stbtt_pack_context c;stbtt_PackBegin(&c,a.data(),2048,2048,0,2,0);stbtt_PackSetOversampling(&c,1,1);for(int k=0;k<2;k++)stbtt_PackFontRange(&c,d,0,(float)SZ[f][k],32,352,pc[f][k]);stbtt_PackEnd(&c);a[0]=a[1]=a[2048]=a[2049]=255;stbtt_fontinfo I;stbtt_InitFont(&I,d,stbtt_GetFontOffsetForIndex(d,0));int A,D,G;stbtt_GetFontVMetrics(&I,&A,&D,&G);asc[f]=(float)A/(A-D);glBindTexture(GL_TEXTURE_2D,fnt[f]);glPixelStorei(GL_UNPACK_ALIGNMENT,1);glTexImage2D(GL_TEXTURE_2D,0,GL_R8,2048,2048,0,GL_RED,GL_UNSIGNED_BYTE,a.data());pGenerateMipmap(GL_TEXTURE_2D);par(GL_LINEAR_MIPMAP_LINEAR,GL_LINEAR);}
  size();return true; }
void Gfx::size(){SDL_GL_GetDrawableSize(win,&DW,&H);DW=std::max(DW,64);H=std::max(H,64);W=std::min(DW,(H*16+4)/9);ox=(DW-W)/2;}
void Gfx::present(const Frame&f,const Opts&o){ size(); if(f.w<1)return; pActiveTexture(GL_TEXTURE0); glDisable(GL_BLEND);glPixelStorei(GL_UNPACK_ALIGNMENT,1); const int S=f.hd?f.hdScale:1;htU++;bool re=aw!=f.w||ah!=f.h||as!=S;aw=f.w;ah=f.h;as=S;float lb=f.hd?log2f((float)S):0;
  auto T=[&](int i,int w,int h,GLenum in,GLenum fm,const void*d){glBindTexture(GL_TEXTURE_2D,tx[i]);if(re)glTexImage2D(GL_TEXTURE_2D,0,in,w,h,0,fm,GL_UNSIGNED_BYTE,d);else if(d)glTexSubImage2D(GL_TEXTURE_2D,0,0,0,w,h,fm,GL_UNSIGNED_BYTE,d);};
  T(0,f.w,f.h,GL_RGBA8,GL_RGBA,f.rgba.data());pGenerateMipmap(GL_TEXTURE_2D);par(GL_NEAREST_MIPMAP_LINEAR,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR); static std::vector<u8> z;const u8*wd=f.waterOn?f.water.data():nullptr;if(re&&!wd){z.assign((size_t)f.w*f.h*2,0);wd=z.data();} if(wd){T(1,f.w,f.h,GL_RG8,GL_RG,wd);par(GL_LINEAR,GL_LINEAR);}
  if(re){T(2,f.w*S,f.h*S,GL_RGBA8,GL_RGBA,nullptr);pGenerateMipmap(GL_TEXTURE_2D);T(3,f.w*2,f.h*2,GL_RGBA8,GL_RGBA,nullptr);if(f.hd){T(5,f.w*S,f.h*S,GL_RGBA8,GL_RGBA,nullptr);pGenerateMipmap(GL_TEXTURE_2D);pBindFramebuffer(GL_FRAMEBUFFER,fbo[3]);pFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tx[5],0);}for(int i=0;i<2;i++){pBindFramebuffer(GL_FRAMEBUFFER,fbo[i]);pFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tx[2+i],0);}}
  pBindVertexArray(vao); bool fx=o.fx,pxl=o.mode==1;int cs=std::max(1,f.cell),off=((int)f.left%cs+cs)%cs; int base=0; if(f.hd){base=5;pBindFramebuffer(GL_FRAMEBUFFER,fbo[3]);glViewport(0,0,f.w*S,f.h*S);glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT);glEnable(GL_BLEND);glBlendFunc(GL_ONE,GL_ONE_MINUS_SRC1_ALPHA);pUseProgram(P[4]);pUniform1i(U(4,"c"),0);pUniform1i(U(4,"b"),1);pUniform2f(U(4,"sz"),(float)f.w,(float)f.h);pUniform4f(U(4,"br"),f.bgRect[0],f.bgRect[1],f.bgRect[2],f.bgRect[3]);pUniform1f(U(4,"g"),f.gain);auto b=ht.find(f.bgTex);pActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,b==ht.end()?0:b->second.t);pActiveTexture(GL_TEXTURE0);
    for(auto&q:f.ops){auto i=ht.find(q.tex);if(i==ht.end())continue;i->second.use=htU;glBindTexture(GL_TEXTURE_2D,i->second.t);pUniform4f(U(4,"r"),q.x,q.y,q.w,q.h);pUniform1i(U(4,"kd"),q.kind);pUniform1f(U(4,"mk"),q.mk);glDrawArrays(GL_TRIANGLE_STRIP,0,4);}glDisable(GL_BLEND);glBindTexture(GL_TEXTURE_2D,tx[5]);pGenerateMipmap(GL_TEXTURE_2D);par(GL_LINEAR_MIPMAP_LINEAR,GL_LINEAR);}
  pBindFramebuffer(GL_FRAMEBUFFER,fbo[0]);glViewport(0,0,f.w*S,f.h*S);pUseProgram(P[0]);pUniform1i(U(0,"c"),0);pUniform1i(U(0,"wt"),1);pUniform2f(U(0,"sz"),(float)f.w,(float)f.h);pUniform1f(U(0,"t"),f.time);pUniform1f(U(0,"left"),f.left);pUniform1i(U(0,"fl"),fx&&!f.video?f.flags:0);pUniform1i(U(0,"wat"),fx&&o.reflect&&f.waterOn&&!f.video);pUniform1i(U(0,"sh"),fx&&o.shadows&&!f.video);pUniform1i(U(0,"ice"),f.ice);pUniform1i(U(0,"nw"),f.nw);pUniform1i(U(0,"npr"),f.np);pUniform2fv(U(0,"wl"),10,&f.wall[0][0]);pUniform1fv(U(0,"st"),6,f.steps);pUniform4fv(U(0,"pr"),24,&f.prints[0][0]);pUniform1f(U(0,"lb"),lb);pUniform1f(U(0,"amb"),f.amb);pUniform1i(U(0,"nl"),f.nl);pUniform1i(U(0,"nc"),f.nc);pUniform4fv(U(0,"L"),4,&f.light[0][0]);pUniform4fv(U(0,"K"),4,&f.lcol[0][0]);pUniform4fv(U(0,"C"),6,&f.cast[0][0]);pUniform4f(U(0,"hero"),f.hero[0],f.hero[1],f.hero[2],f.hero[3]);
  pActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,tx[1]);pActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,tx[base]);glDrawArrays(GL_TRIANGLES,0,3);glBindTexture(GL_TEXTURE_2D,tx[2]);pGenerateMipmap(GL_TEXTURE_2D);par(GL_LINEAR_MIPMAP_LINEAR,f.hd?GL_LINEAR:GL_NEAREST);
  if(re){glBindTexture(GL_TEXTURE_2D,tx[6]);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,f.w/2,f.h/2,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);par(GL_LINEAR,GL_LINEAR);pBindFramebuffer(GL_FRAMEBUFFER,fbo[4]);pFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tx[6],0);}
  if(fx&&o.bloom){pBindFramebuffer(GL_FRAMEBUFFER,fbo[4]);glViewport(0,0,f.w/2,f.h/2);pUseProgram(P[5]);pUniform1i(U(5,"c"),0);pUniform1f(U(5,"lb"),lb);glBindTexture(GL_TEXTURE_2D,tx[2]);glDrawArrays(GL_TRIANGLES,0,3);}
  int src=2;if(!pxl&&!f.hd){pBindFramebuffer(GL_FRAMEBUFFER,fbo[1]);glViewport(0,0,f.w*2,f.h*2);pUseProgram(P[1]);pUniform1i(U(1,"c"),0);pUniform2f(U(1,"sz"),(float)f.w,(float)f.h);glDrawArrays(GL_TRIANGLES,0,3);src=3;glBindTexture(GL_TEXTURE_2D,tx[3]);par(GL_LINEAR,GL_LINEAR);}
  pBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(ox,0,W,H);glClearColor(0,0,0,1);glClear(GL_COLOR_BUFFER_BIT); scale=std::min((float)W/f.w,(float)H/f.h);if(pxl&&!f.fill&&scale>=2&&fabsf(scale-roundf(scale))<.12f)scale=roundf(scale);vw=f.w*scale;vh=f.h*scale;vx=floorf((W-vw)/2);vy=floorf((H-vh)/2);if(f.fill&&(float)W/f.w>scale){scale=(float)W/f.w;vw=W;vh=f.h*scale;vx=0;vy=-floorf(std::clamp(f.top*scale,0.f,std::max(0.f,vh-H)));}glViewport(ox+(int)vx,(int)floorf(H-vy-vh),(int)roundf(vw),(int)roundf(vh));
  auto draw=[&](int md,int tex){bool post=md!=1;pUseProgram(P[2]);pUniform1i(U(2,"c"),0);pUniform1i(U(2,"nt"),1);pUniform1i(U(2,"bt"),2);pUniform2f(U(2,"sz"),(float)f.w,(float)f.h);pUniform2f(U(2,"os"),vw,vh);pUniform1f(U(2,"t"),f.time);pUniform1f(U(2,"left"),f.left);pUniform1f(U(2,"br"),o.bright);pUniform1f(U(2,"fade"),f.fade);pUniform1f(U(2,"vx"),f.vx);pUniform1f(U(2,"lb"),lb);pUniform1i(U(2,"md"),md);pUniform1i(U(2,"fl"),f.flags);pUniform1i(U(2,"bl"),post&&fx&&o.bloom);pUniform1i(U(2,"pt"),post&&fx&&o.parts);pUniform1i(U(2,"crt"),md!=3&&o.crt);pUniform1i(U(2,"vid"),post&&f.video);pUniform1i(U(2,"cs"),cs);pUniform1f(U(2,"off"),(float)off);pUniform1i(U(2,"np"),f.nPal);if(f.nPal)pUniform3fv(U(2,"pal"),f.nPal,&f.pal[0][0]);
    pActiveTexture(GL_TEXTURE2);glBindTexture(GL_TEXTURE_2D,tx[6]);pActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,tx[2]);pActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,tx[tex]);glDrawArrays(GL_TRIANGLES,0,3);};
  uiPx=pxl?std::max(2.f,roundf(H/360.f)):0; if(pxl){int a=f.w/cs+1,b=f.h/cs;pActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,tx[4]);if(a!=cw||b!=ch){cw=a;ch=b;glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,a,b,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);par(GL_LINEAR,GL_LINEAR);pBindFramebuffer(GL_FRAMEBUFFER,fbo[2]);pFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tx[4],0);}
    GLint vp[4];glGetIntegerv(GL_VIEWPORT,vp);pBindFramebuffer(GL_FRAMEBUFFER,fbo[2]);glViewport(0,0,a,b);draw(3,2);pBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(vp[0],vp[1],vp[2],vp[3]);draw(1,4);}else draw(f.hd?2:0,src);
  glViewport(ox,0,W,H); }
void Gfx::flush(){ if(vb.empty())return; glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);pUseProgram(P[3]);pUniform2f(U(3,"s"),uw(),1080);pUniform1i(U(3,"c"),0);pUniform1i(U(3,"m"),cm);pUniform1f(U(3,"px"),uiPx);pActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,ct);pBindVertexArray(uvao);pBindBuffer(GL_ARRAY_BUFFER,vbo);pBufferData(GL_ARRAY_BUFFER,vb.size()*32,vb.data(),GL_STREAM_DRAW);glDrawArrays(GL_TRIANGLES,0,(int)vb.size());vb.clear(); }
static void quad(Gfx*g,int m,GLuint t,float x,float y,float w,float h,float u0,float v0,float u1,float v1,u32 c,u32 c2){ if(m!=cm||t!=ct){g->flush();cm=m;ct=t;} auto V=[&](float X,float Y,float a,float b,u32 k){vb.push_back({X,Y,a,b,(k>>24)/255.f,(k>>16&255)/255.f,(k>>8&255)/255.f,(k&255)/255.f});};V(x,y,u0,v0,c);V(x+w,y,u1,v0,c);V(x,y+h,u0,v1,c2);V(x+w,y,u1,v0,c);V(x+w,y+h,u1,v1,c2);V(x,y+h,u0,v1,c2); }
void Gfx::rect(float x,float y,float w,float h,u32 c,float){float a=.7f/2048;quad(this,0,fnt[1],x,y,w,h,a,a,a,a,c,c);} void Gfx::glow(float x,float y,float r,u32 c){quad(this,2,fnt[1],x-r,y-r,2*r,2*r,-1,-1,1,1,c,c);}
static int cp(const std::string&s,size_t&i){u8 c=s[i++];if(c<0x80)return c;if(c<0xE0&&i<s.size())return (c&31)<<6|(s[i++]&63);while(i<s.size()&&(s[i]&0xC0)==0x80)i++;return '?';}
float Gfx::textW(int f,float z,const std::string&s){int k=fabsf(z-SZ[f][0])<=fabsf(z-SZ[f][1])?0:1;float x=0;for(size_t i=0;i<s.size();){int c=cp(s,i);if(c>=32&&c<384)x+=pc[f][k][c-32].xadvance;}return x*z/SZ[f][k];}
float Gfx::text(int f,float z,float x,float y,const std::string&s,u32 c,int al){ int k=fabsf(z-SZ[f][0])<=fabsf(z-SZ[f][1])?0:1;float q=z/SZ[f][k],w=textW(f,z,s);if(al==1)x-=w/2;else if(al==2)x-=w;float X=x,b=y+asc[f]*z; bool ink=(c>>24)<0x80&&((c>>16)&255)<0x60; for(int ps=ink?1:0;ps<2;ps++){x=X;float o=ps?0:std::max(1.5f,z*.045f);u32 C=ps?c:(u32)((c&255)*3/4);for(size_t i=0;i<s.size();){int g=cp(s,i);if(g<32||g>=384)continue;auto&p=pc[f][k][g-32];quad(this,0,fnt[f],x+p.xoff*q+o,b+p.yoff*q+o,(p.xoff2-p.xoff)*q,(p.yoff2-p.yoff)*q,p.x0/2048.f,p.y0/2048.f,p.x1/2048.f,p.y1/2048.f,C,C);x+=p.xadvance*q;}} return w; }
void Gfx::setImage(int i,const u8*d,int w,int h){flush();pActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,img[i]);glPixelStorei(GL_UNPACK_ALIGNMENT,1);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,d);par(GL_LINEAR,GL_LINEAR);iw[i]=w;ih[i]=h;}
void Gfx::imageUV(int i,float x,float y,float w,float h,float u0,float v0,float u1,float v1,u32 c){if(!iw[i])return;flush();pActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,img[i]);quad(this,h<44?3:1,img[i],x,y,w,h,u0,v0,u1,v1,c,c);}
void Gfx::image(int i,float x,float y,float w,float h,u32 c,bool s){if(!iw[i])return;flush();pActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,img[i]);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,s?GL_LINEAR:GL_NEAREST);quad(this,h<44?3:1,img[i],x,y,w,h,0,0,1,1,c,c);}
bool Gfx::grab(std::vector<u8>&o){flush();o.resize((size_t)W*H*3);glPixelStorei(GL_PACK_ALIGNMENT,1);glReadPixels(ox,0,W,H,GL_RGB,GL_UNSIGNED_BYTE,o.data());std::vector<u8> r(W*3);for(int y=0;y<H/2;y++){memcpy(r.data(),&o[(size_t)y*W*3],W*3);memcpy(&o[(size_t)y*W*3],&o[(size_t)(H-1-y)*W*3],W*3);memcpy(&o[(size_t)(H-1-y)*W*3],r.data(),W*3);}return true;}
void Gfx::swap(){flush();SDL_GL_SwapWindow(win);} void Gfx::quit(){if(ctx)SDL_GL_DeleteContext(ctx);if(win)SDL_DestroyWindow(win);}
