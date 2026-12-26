#include "litter.h"
#include <algorithm>
#include <cmath>
#include <cstring>
static const LitterKind KINDS[]={
 {'p',3.6f,0,.34f,3.4f,11,true,{.55f,.53f,.50f}},   // pebble
 {'k',3.4f,0,.22f,4.5f,11,true,{.20f,.18f,.18f}},   // cinder
 {'o',4.4f,.1f,.30f,3.0f,16,true,{.33f,.23f,.15f}}, // cone
 {'r',3.0f,.1f,.45f,2.6f,16,true,{.70f,.52f,.34f}}, // cork
 {'i',3.8f,0,.28f,1.8f,15,false,{.72f,.88f,1.f}},   // ice
 {'S',3.9f,.1f,0,11.f,14,false,{.93f,.96f,1.f}},    // snow
 {'s',9.0f,.55f,0,9.f,12,false,{.80f,.68f,.36f}},   // straw
 {'l',7.0f,.9f,0,8.f,12,false,{.56f,.42f,.17f}},    // leaf
 {'f',8.5f,1.f,0,7.f,0,false,{.80f,.79f,.76f}},     // feather
 {'P',5.6f,.85f,0,8.f,12,false,{.86f,.79f,.62f}},   // scrap of paper
 {'L',4.8f,.3f,0,8.f,0,false,{.44f,.29f,.18f}},     // scrap of leather
 {'c',4.8f,.15f,.18f,6.f,16,false,{.66f,.48f,.28f}},// chip of wood
 {'t',11.f,.1f,.12f,6.5f,16,false,{.43f,.32f,.22f}},// twig
 {'D',9.5f,.1f,.14f,6.5f,16,false,{.67f,.63f,.57f}},// driftwood
 {'b',7.0f,0,.20f,5.5f,16,false,{.84f,.80f,.68f}},  // bone
 {'d',4.6f,0,.24f,5.f,15,false,{.66f,.37f,.23f}},   // shard of a pot
 {'h',4.6f,0,.26f,5.f,15,false,{.88f,.78f,.70f}},   // shell
 {'N',4.6f,0,.30f,4.5f,13,false,{.44f,.44f,.47f}},  // nail
 {'m',3.4f,0,.36f,4.2f,13,false,{.50f,.47f,.42f}},  // iron ring
 {'e',16.5f,0,.30f,5.5f,16,false,{.56f,.19f,.18f}},// pencil
 {'C',3.1f,0,.42f,4.f,13,false,{.80f,.61f,.24f}},   // coin
};
const LitterKind&litterKind(char k){for(auto&q:KINDS)if(q.k==k)return q;return KINDS[0];}
const char*litterAt(int p){ static const struct{short p;const char*k;}T[]={
 {1,"ppsb"},{2,"ssc"},{3,"ppbc"},{4,"PPf"},{5,"pppf"},{6,"lllto"},{8,"pppm"},{9,"ppp"},{10,"lllto"},{11,"ppp"},{12,"pppm"},{13,"ccNP"},{15,"pppt"},{17,"bkk"},{18,"ppsdb"},{19,"kktb"},{20,"sscdf"},
 {21,"ppbd"},{22,"SSp"},{24,"iiS"},{25,"tSSl"},{26,"SSot"},{27,"SSi"},{28,"bppk"},{29,"SSi"},{30,"SSip"},{31,"iii"},{32,"iii"},{33,"lllpt"},{34,"llp"},{35,"ppp"},{36,"LLf"},{37,"kkN"},{38,"fss"},
 {39,"sssc"},{40,"btt"},{41,"kktb"},{42,"ppp"},{43,"ppbd"},{44,"ppb"},{45,"bpp"},{47,"hhpD"},{48,"ttkb"},{49,"ppb"},{50,"kkb"},{51,"kkb"},{52,"C"},{53,"b"},{54,"llp"},{55,"pps"},{56,"pppf"},{57,"ssrc"}};
 for(auto&t:T)if(t.p==p)return t.k;return "";}
const char*litterAt(const std::string&s){ static const struct{const char*s,*k;}T[]={{"ford","llp"},{"hut","sscf"},{"kiln","ddk"},{"fence","ttl"},{"hollow","SSt"},{"shrine","iip"},{"toll","Cppp"},{"archive","PPf"},{"shore","hhp"},{"yard","ssNp"},{"cliff","llp"}};
 for(auto&t:T)if(s==t.s)return t.k;return "";}

static float hash(uint32_t s,int k){s^=(uint32_t)k*0x9E3779B1u;s^=s>>15;s*=0x85EBCA6Bu;s^=s>>13;s*=0xC2B2AE35u;s^=s>>16;return (s&0xffffff)/16777216.f;}
static float seg(float x,float y,float ax,float ay,float bx,float by){float dx=bx-ax,dy=by-ay,t=std::clamp(((x-ax)*dx+(y-ay)*dy)/std::max(1e-6f,dx*dx+dy*dy),0.f,1.f);return hypotf(x-ax-dx*t,y-ay-dy*t);}
// One spot of a thing: x,y in its own frame (x along it), u,v as it is seen. Returns how much of it is there; tone: lighter or darker than its colour.
static float spot(char k,uint32_t s,float x,float y,float u,float v,float&tone){
  const float a=hash(s,1)*6.28f,b=hash(s,2)*6.28f,c=hash(s,3)*6.28f;auto step=[](float t){return floorf(t*6+.5f)/6;};tone=1;
  switch(k){
   case 'p':case 'k':{const float th=atan2f(y,x),j=k=='k'?1.7f:1.f,R=(k=='k'?3.3f:3.5f)*(1+.13f*j*sinf(2*th+a)+.07f*j*sinf(3*th+b)+.035f*j*sinf(5*th+c));if(hypotf(x,y*1.22f)>R)return 0;tone=step(1.02f-.42f*v/R-.16f*u/R);if(k=='k'&&sinf(x*2.6f+a)*sinf(y*2.9f+b)>.55f)tone*=.55f;return 1;}
   case 'o':{const float X=x+.4f,W=X<0?3.f*sqrtf(std::max(0.f,1-X*X/12.f)):3.f*powf(std::max(0.f,1-X/4.6f),.62f);if(W<=0||fabsf(y)>W*(1+.1f*sinf(x*5.4f)))return 0;const float r=X*1.05f+fabsf(y)*.42f+40,row=floorf(r),f=r-row,z=y*1.35f+((int)row&1)*.5f,g=fabsf(z-floorf(z)-.5f)*2;tone=f<.24f?1.75f-.5f*g:(.62f+.55f*(1-f))*(1.05f-.25f*g);tone*=1.1f-.34f*v/3;return 1;}
   case 'r':{if(fabsf(x)>2.9f||fabsf(y)>1.85f)return 0;tone=step(1.1f-.3f*v/2);if(x>2.1f)tone*=1.16f;if(sinf(x*5+a)*sinf(y*6+b)>.6f)tone*=.72f;return 1;}
   case 'i':{float d=1e9f;for(int i=0;i<5;i++){const float t=i*1.2566f+.45f*(hash(s,10+i)-.5f)+a,R=2.7f+1.5f*hash(s,20+i);d=std::min(d,R*.82f-(x*cosf(t)+y*sinf(t)));}if(d<0)return 0;const float f=x*cosf(b)+y*sinf(b);tone=f>.5f?1.18f:f>-.7f?.96f:.78f;if(d<.42f&&v<.4f)tone=1.35f;return .86f;}
   case 'S':{float in=0,h=0,n=.16f*sinf(u*3.1f+a)*sinf(v*3.7f+b);for(int i=0;i<5;i++){const float X=(hash(s,30+i)-.5f)*4.4f,Y=(hash(s,40+i)-.35f)*1.5f,R=1.3f+1.2f*hash(s,50+i),q=1+n-((u-X)*(u-X)+(v-Y)*(v-Y)*1.7f)/(R*R);if(q>0){in=1;h=std::max(h,.52f-(v-Y)/R*.75f+n);}}tone=.56f+.44f*step(std::clamp(h*1.15f,0.f,1.f));return in;}
   case 's':{const float y0=1.2f*sinf(x*.14f+a)-1.2f*sinf(a);if(fabsf(x)>9*(.7f+.3f*hash(s,4))||fabsf(y-y0)>.72f)return 0;tone=y<y0?1.16f:.82f;if(fabsf(x-2.5f)<.5f)tone*=.8f;return 1;}
   case 'l':{if(x<-5.6f){if(x<-8||fabsf(y-.25f*(x+5.6f))>.36f)return 0;tone=.7f;return 1;}const float q=1-(x/6)*(x/6);if(q<=0)return 0;const float w=2.9f*powf(q,.75f)*(1-.13f*x/6)*(1+.07f*sinf(x*4.5f+a));if(fabsf(y)>w)return 0;tone=y<0?1.12f:.9f;if(fabsf(y)<.3f)tone=.68f;else if(sinf((x+fabsf(y)*1.15f)*2.2f)>.86f)tone*=.84f;return 1;}
   case 'f':{const float q=1-(x/8.5f)*(x/8.5f);if(x<-6.4f){if(x<-8.5f||fabsf(y)>.26f)return 0;tone=1.05f;return 1;}if(q<=0)return 0;const float w=2.f*powf(q,.55f)*(y<0?1.f:.8f);if(fabsf(y)>w)return 0;if(fabsf(y)>w*.45f&&sinf(x*2.3f+fabsf(y)*2.4f+a)>.88f)return 0;tone=fabsf(y)<.28f?1.16f:y<0?1.f:.84f;if(x>4.5f)tone*=.72f;return 1;}
   case 'P':{const float X=5.f*(.75f+.3f*hash(s,5)),Y=3.9f*(.75f+.3f*hash(s,6));if(fabsf(x)>X+.3f*sinf(y*1.1f+a)||fabsf(y)>Y+.32f*sinf(x*.8f+b)||x*.8f+y>X*.8f+Y-1.7f+.35f*sinf((x-y)*2.2f+c))return 0;tone=x+y*.4f<.8f?1.05f:.88f;for(float l:{-1.5f,.1f})if(fabsf(y-l)<.24f&&x>-X*.7f&&x<X*(l<0?.62f:.2f))tone*=.74f;return 1;}
   case 'L':{const float th=atan2f(y,x),R=4.3f*(1+.2f*sinf(2*th+a)+.13f*sinf(3*th+b)+.05f*sinf(7*th+c)),r=hypotf(x,y*1.3f);if(r>R)return 0;tone=r>R-.8f?.72f:(sinf(x*1.3f+a)*sinf(y*1.7f+b)>.45f?1.14f:1.f);return 1;}
   case 'c':{const float w=2.f-.5f*x/4.6f*(hash(s,7)-.3f);if(fabsf(x)>4.4f+.7f*sinf(y*2.4f+a)||fabsf(y)>w)return 0;tone=1+.13f*sinf(y*4.6f+b)+(y>w-.7f?-.3f:.03f);return 1;}
   case 't':case 'D':{const bool d=k=='D';const float L=d?9.2f:10.8f,bend=d?1.3f:.8f,y0=bend*sinf(x*.22f+a)-bend*sinf(a)+.25f*sinf(x*.8f+b),w=(d?1.25f:.86f)*(1-.4f*(x+L)/(2*L));bool in=fabsf(x)<L&&fabsf(y-y0)<w;const float dir=hash(s,8)>.5f?1.f:-1.f,bx=1.5f+2*hash(s,9),by=bend*sinf(bx*.22f+a)-bend*sinf(a);if(!d&&seg(x,y,bx,by,bx+4.2f,by+dir*3.9f)<.5f)in=true;if(d&&seg(x,y,-2,y0,-4.6f,-dir*2.8f)<.62f)in=true;if(!in)return 0;tone=(y<y0?1.14f:.8f)*(1+.1f*sinf(x*1.9f+c));return 1;}
   case 'b':{bool in=fabsf(x)<5.4f&&fabsf(y)<.95f+.2f*(x/5.4f)*(x/5.4f);for(float X:{-5.4f,5.4f})for(float Y:{-1.05f,1.05f})in|=hypotf(x-X,y-Y)<1.42f;if(!in)return 0;tone=v<-.2f?1.12f:v<.5f?.92f:.66f;return 1;}
   case 'd':{const float r=hypotf(x+6,y);if(fabsf(x)>4.4f||r>9.6f||r<4.2f||fabsf(y)>3.3f+.35f*x*hash(s,11)||y<-2.6f-.2f*x)return 0;tone=r>8.6f?.68f:r<5?1.2f:1;if(fabsf(r-7.2f)<.42f)tone*=.76f;return 1;}
   case 'h':{const float X=x+2.1f,r=hypotf(X,y),f=atan2f(y,X);if(X<-.4f||fabsf(f)>1.18f||r>4.7f*(1+.045f*cosf(f*11)))return r<1.1f?1.f:0.f;tone=(.86f+.24f*cosf(f*11))*(1.08f-.1f*floorf(r*.9f)*.4f);return 1;}
   case 'N':{const bool head=fabsf(x+4)<.62f&&fabsf(y)<1.45f;if(!head&&(x<-4||x>4.4f||fabsf(y)>.62f*(1-(x+4)/11)))return 0;tone=y<0?1.5f:.82f;return 1;}
   case 'm':{const float r=hypotf(x,y);if(r>3.4f||r<1.55f)return 0;tone=v<0?1.25f:.78f;return 1;}
   case 'e':{const float w=x<-8.5f?2.7f*(x+16.4f)/7.9f:x>15.2f?2.2f:2.7f;if(x<-16.4f||x>16.4f||fabsf(y)>w)return 0;tone=y<-.9f?1.35f:y>1.f?.72f:1.f;if(x<-13.8f)tone*=.6f;else if(fabsf(x+8.5f)<.5f||fabsf(x-12.f)<.5f)tone*=.75f;return 1;}
   case 'C':{const float r=hypotf(x,y);if(r>3.1f)return 0;tone=r>2.4f?(v<0?1.2f:.66f):(fabsf(x)<.5f||fabsf(y)<.5f?.82f:1.f);return 1;}
  }
  return 0; }
LitterPic litterPic(char k,uint32_t s,float ang,float flip,float size,int res,const float*rgb){
  const LitterKind&q=litterKind(k);LitterPic p;p.half=ceilf((q.r*1.25f+1.2f)*size+.5f);const int n=p.w=p.h=(int)(2*p.half)*res;p.px.assign((size_t)n*n*4,0);
  const bool solid=q.round||k=='S';const float ca=cosf(ang),sa=sinf(ang),fl=cosf(flip),thin=std::max(.18f,fabsf(fl)),lit=fl<0?.86f:1.f;const int N=res>1?3:4;
  for(int y=0;y<n;y++)for(int x=0;x<n;x++){float al=0,c=0,tip=0;for(int j=0;j<N;j++)for(int i=0;i<N;i++){
      const float u=((x+(i+.5f)/N)/res-p.half)/size,v=((y+(j+.5f)/N)/res-p.half)/size,gy=solid?v:v/.55f;float X=u*ca+gy*sa,Y=-u*sa+gy*ca;if(!solid)Y/=thin;float t=1;const float a=spot(k,s,X,Y,u,v,t);if(a<=0)continue;if(k!='f'&&k!='s'){const float e=(k=='S'?.5f:.62f)/std::max(.7f,size);auto at=[&](float dv){const float V=v+dv,g=solid?V:V/.55f;float x2=u*ca+g*sa,y2=-u*sa+g*ca,q=1;if(!solid)y2/=thin;return spot(k,s,x2,y2,u,V,q)>0;};if(!at(e))t*=.62f;else if(!at(-e))t*=1.16f;}al+=a;c+=a*t;if(k=='e'&&X<-8.5f)tip+=a;}
    if(al<=0)continue;c=c/al*lit;tip/=al;al/=N*N;float own[3]={rgb[0],rgb[1],rgb[2]};if(tip>0){static const float W[3]={1.75f,3.5f,1.35f};for(int i=0;i<3;i++)own[i]*=1+(W[i]-1)*tip;} /* the bare wood of the pencil */uint8_t*d=&p.px[((size_t)y*n+x)*4];const float cold=k=='S'?std::clamp(1-c,0.f,.5f):0;for(int i=0;i<3;i++)d[i]=(uint8_t)std::clamp(own[i]*c*(1+cold*(i==2?.62f:i==1?.12f:-.1f))*255.f+.5f,0.f,255.f);d[3]=res>1?(uint8_t)(al*255+.5f):al>.42f?255:0;}
  return p; }
