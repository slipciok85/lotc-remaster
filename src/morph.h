// In-between drawings for the characters: where every part of a figure moves from one drawing to the next.
// Two drawings are matched from coarse to fine; the picture shown is always one of them, bent along that motion, so the ink lines stay clean.
#pragma once
#include "res.h"
#include <algorithm>
#include <cmath>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <memory>
#include <unordered_map>
namespace morph{
constexpr int G=4; // one motion vector for 4 x 4 pixels
struct Flow{int w=0,h=0;bool ok=false;float rub=1;std::vector<float> a,b;}; // grid size; a: first to second, b: second to first (x, y)
struct Img{int w=0,h=0;std::vector<float> v;}; // four channels: colour over white, and the shape
inline Img down(const Img&s){Img d;d.w=(s.w+1)/2;d.h=(s.h+1)/2;d.v.resize((size_t)d.w*d.h*4);for(int y=0;y<d.h;y++)for(int x=0;x<d.w;x++){int x1=std::min(x*2+1,s.w-1),y1=std::min(y*2+1,s.h-1);for(int c=0;c<4;c++)d.v[((size_t)y*d.w+x)*4+c]=.25f*(s.v[((size_t)y*2*s.w+x*2)*4+c]+s.v[((size_t)y*2*s.w+x1)*4+c]+s.v[((size_t)y1*s.w+x*2)*4+c]+s.v[((size_t)y1*s.w+x1)*4+c]);}return d;}
inline void blur(std::vector<float>&v,int w,int h,int ch,int r){static thread_local std::vector<float> t;t.resize(v.size());const float k=1.f/(2*r+1);
  for(int y=0;y<h;y++)for(int c=0;c<ch;c++){float s=0;auto V=[&](int x){return v[((size_t)y*w+std::clamp(x,0,w-1))*ch+c];};for(int x=-r;x<=r;x++)s+=V(x);for(int x=0;x<w;x++){t[((size_t)y*w+x)*ch+c]=s*k;s+=V(x+r+1)-V(x-r);}}
  std::vector<float> s((size_t)w*ch,0);auto R=[&](int y){return &t[(size_t)std::clamp(y,0,h-1)*w*ch];};for(int y=-r;y<=r;y++){const float*p=R(y);for(int i=0;i<w*ch;i++)s[i]+=p[i];}for(int y=0;y<h;y++){float*o=&v[(size_t)y*w*ch];const float*p=R(y+r+1),*q=R(y-r);for(int i=0;i<w*ch;i++){o[i]=s[i]*k;s[i]+=p[i]-q[i];}}}
inline void sample(const Img&s,float x,float y,float*o){x=std::clamp(x,0.f,s.w-1.001f);y=std::clamp(y,0.f,s.h-1.001f);int X=(int)x,Y=(int)y;float fx=x-X,fy=y-Y;int dx=X+1<s.w?4:0;size_t dy=Y+1<s.h?(size_t)s.w*4:0;const float*p=&s.v[((size_t)Y*s.w+X)*4],*q=p+dy;for(int c=0;c<4;c++)o[c]=(p[c]*(1-fx)+p[c+dx]*fx)*(1-fy)+(q[c]*(1-fx)+q[c+dx]*fx)*fy;}
// b(x+f) = a(x)
inline std::vector<float> match(const std::vector<Img>&A,const std::vector<Img>&B){ std::vector<float> f;int pw=0,ph=0;for(int l=(int)A.size()-1;l>=0;l--){const Img&a=A[l],&b=B[l];int w=a.w,h=a.h;std::vector<float> g((size_t)w*h*2,0);if(!f.empty())for(int y=0;y<h;y++)for(int x=0;x<w;x++){int X=std::min(x/2,pw-1),Y=std::min(y/2,ph-1);for(int c=0;c<2;c++)g[((size_t)y*w+x)*2+c]=2*f[((size_t)Y*pw+X)*2+c];}
    std::vector<float> m((size_t)w*h*5);int its=l==0?2:l==1?4:7;for(int it=0;it<its;it++){for(int y=0;y<h;y++)for(int x=0;x<w;x++){size_t i=(size_t)y*w+x;float gx=g[i*2],gy=g[i*2+1],s[4],s1[4],s2[4];sample(b,x+gx,y+gy,s);sample(b,x+gx+1,y+gy,s1);sample(b,x+gx,y+gy+1,s2);float xx=0,xy=0,yy=0,xt=0,yt=0;for(int c=0;c<4;c++){int x0=std::max(x-1,0),x1=std::min(x+1,w-1),y0=std::max(y-1,0),y1=std::min(y+1,h-1);float dx=.5f*(s1[c]-s[c])+.25f*(a.v[((size_t)y*w+x1)*4+c]-a.v[((size_t)y*w+x0)*4+c]),dy=.5f*(s2[c]-s[c])+.25f*(a.v[((size_t)y1*w+x)*4+c]-a.v[((size_t)y0*w+x)*4+c]),dt=s[c]-a.v[i*4+c];float k=1/(1+fabsf(dt)*3);xx+=dx*dx*k;xy+=dx*dy*k;yy+=dy*dy*k;xt+=dx*dt*k;yt+=dy*dt*k;}float*o=&m[i*5];o[0]=xx;o[1]=xy;o[2]=yy;o[3]=xt;o[4]=yt;}
      blur(m,w,h,5,l>=2?2:3);blur(m,w,h,5,l>=2?2:3);const float e=.004f;for(size_t i=0;i<(size_t)w*h;i++){float*o=&m[i*5];float xx=o[0]+e,yy=o[2]+e,xy=o[1],d=xx*yy-xy*xy;float ux=-(yy*o[3]-xy*o[4])/d,uy=-(xx*o[4]-xy*o[3])/d,n=sqrtf(ux*ux+uy*uy);if(n>2){ux*=2/n;uy*=2/n;}g[i*2]+=ux;g[i*2+1]+=uy;}
      blur(g,w,h,2,l>=2?1:2);}
    f.swap(g);pw=w;ph=h;}return f; }
// Where the way there and the way back disagree, a part has turned, appeared or gone. Such a part keeps its shape and goes along with what is next to it.
inline void settle(const Img&a,const std::vector<float>&f,const std::vector<float>&back,std::vector<float>&out){ int w=a.w,h=a.h;std::vector<float> q((size_t)w*h*3);std::vector<float> c((size_t)w*h);for(int y=0;y<h;y++)for(int x=0;x<w;x++){size_t i=(size_t)y*w+x;float X=std::clamp(x+f[i*2],0.f,w-1.001f),Y=std::clamp(y+f[i*2+1],0.f,h-1.001f);int X0=(int)X,Y0=(int)Y,X1=std::min(X0+1,w-1),Y1=std::min(Y0+1,h-1);float u=X-X0,v=Y-Y0,e[2];for(int k=0;k<2;k++)e[k]=f[i*2+k]+(back[((size_t)Y0*w+X0)*2+k]*(1-u)+back[((size_t)Y0*w+X1)*2+k]*u)*(1-v)+(back[((size_t)Y1*w+X0)*2+k]*(1-u)+back[((size_t)Y1*w+X1)*2+k]*u)*v;
    float r=e[0]*e[0]+e[1]*e[1],m=1+.02f*(f[i*2]*f[i*2]+f[i*2+1]*f[i*2+1]);int xa=std::max(x-2,0),xb=std::min(x+2,w-1),ya=std::max(y-2,0),yb=std::min(y+2,h-1);auto F=[&](int xx,int yy,int k){return f[((size_t)yy*w+xx)*2+k];};float s=0;for(int k=0;k<2;k++){float gx=(F(xb,y,k)-F(xa,y,k))/std::max(1,xb-xa),gy=(F(x,yb,k)-F(x,ya,k))/std::max(1,yb-ya);s+=gx*gx+gy*gy;}
    c[i]=a.v[i*4+3]>.5f?.02f:1/(1+r/m*r/m)/(1+s*s*60);}
  blur(c,w,h,1,1);for(size_t i=0;i<c.size();i++){float k=c[i]*c[i]+1e-4f;q[i*3]=f[i*2]*k;q[i*3+1]=f[i*2+1]*k;q[i*3+2]=k;}blur(q,w,h,3,5);blur(q,w,h,3,5);out.resize(f.size());for(size_t i=0;i<c.size();i++){float k=std::clamp(c[i]*1.6f-.3f,0.f,1.f);for(int d=0;d<2;d++)out[i*2+d]=f[i*2+d]*k+q[i*3+d]/q[i*3+2]*(1-k);}blur(out,w,h,2,1); }
// part of the figure that would have to stretch or shrink like rubber
inline float rubber(const Img&a,const std::vector<float>&f){int w=a.w,h=a.h;double n=0,bad=0;for(int y=2;y<h-2;y++)for(int x=2;x<w-2;x++){size_t i=(size_t)y*w+x;if(a.v[i*4+3]>.3f)continue;float s=0;for(int k=0;k<2;k++){float gx=(f[(i+2)*2+k]-f[(i-2)*2+k])/4,gy=(f[(i+2*w)*2+k]-f[(i-2*(size_t)w)*2+k])/4;s+=gx*gx+gy*gy;}n++;bad+=s>.06f;}return n?(float)(bad/n):1;}
// two pictures of the same size, rgba
inline Flow between(const std::vector<u8>&p,const std::vector<u8>&q,int W,int H){ Flow r;auto mk=[&](const std::vector<u8>&s){std::vector<Img> v(1);v[0].w=(W+1)/2;v[0].h=(H+1)/2;Img f;f.w=W;f.h=H;f.v.resize((size_t)W*H*4);for(size_t i=0;i<(size_t)W*H;i++){bool in=s[i*4+3]>0;for(int c=0;c<3;c++)f.v[i*4+c]=in?s[i*4+c]/255.f:1.f;f.v[i*4+3]=in?0.f:.6f;}v[0]=down(f);while(v.back().w>20&&v.back().h>20&&v.size()<5)v.push_back(down(v.back()));return v;};
  auto A=mk(p),B=mk(q);r.w=W/G;r.h=H/G;auto put=[&](std::vector<float> f,std::vector<float>&o){int w=A[0].w,h=A[0].h;o.resize((size_t)r.w*r.h*2);for(int y=0;y<r.h;y++)for(int x=0;x<r.w;x++)for(int c=0;c<2;c++){int X=std::min(x*2,w-2),Y=std::min(y*2,h-2);o[((size_t)y*r.w+x)*2+c]=.5f*(f[((size_t)Y*w+X)*2+c]+f[((size_t)Y*w+X+1)*2+c]+f[((size_t)(Y+1)*w+X)*2+c]+f[((size_t)(Y+1)*w+X+1)*2+c]);}};
  auto fa0=match(A,B),fb0=match(B,A);std::vector<float> fa,fb;settle(A[0],fa0,fb0,fa);settle(B[0],fb0,fa0,fb);float ra=rubber(A[0],fa),rb=rubber(B[0],fb);
  // is the first drawing, moved all the way, close to the second?
  double d=0,d0=0,n=0;const Img&a=A[0],&b=B[0];for(int y=0;y<a.h;y+=2)for(int x=0;x<a.w;x+=2){size_t i=(size_t)y*a.w+x;if(a.v[i*4+3]>.5f&&b.v[i*4+3]>.5f)continue;float s[4];sample(b,x+fa[i*2],y+fa[i*2+1],s);for(int c=0;c<3;c++){d+=fabsf(s[c]-a.v[i*4+c]);d0+=fabsf(b.v[i*4+c]-a.v[i*4+c]);}n+=3;}
  r.ok=n>0&&d/n<.125;r.rub=std::max(ra,rb);if(getenv("MORPHLOG"))printf("morph %dx%d still %.3f moved %.3f rubber %.3f %.3f %s\n",W,H,d0/n,d/n,ra,rb,r.ok?"ok":"no");put(std::move(fa),r.a);put(std::move(fb),r.b);return r; }
inline void at(const std::vector<float>&f,int w,int h,float x,float y,float&dx,float&dy){x=std::clamp((x+.5f)/G-.5f,0.f,w-1.001f);y=std::clamp((y+.5f)/G-.5f,0.f,h-1.001f);int X=(int)x,Y=(int)y;float fx=x-X,fy=y-Y;const float*p=&f[((size_t)Y*w+X)*2],*q=p+w*2;float o[2];for(int c=0;c<2;c++)o[c]=(p[c]*(1-fx)+p[c+2]*fx)*(1-fy)+(q[c]*(1-fx)+q[c+2]*fx)*fy;dx=o[0];dy=o[1];}
// The matching runs beside the game and every pair of drawings is matched once.
typedef std::shared_ptr<Flow> FlowP;
struct Worker{ struct Job{u64 k;std::vector<u8> a,b;int w,h;}; std::unordered_map<u64,FlowP> known; std::deque<u64> age; std::deque<Job> q; std::mutex m; std::condition_variable cv,done; std::thread th; bool quit=false;
  FlowP get(u64 k){std::lock_guard<std::mutex> l(m);auto i=known.find(k);return i==known.end()?nullptr:i->second;}
  void ask(Job j){ std::lock_guard<std::mutex> l(m);if(known.count(j.k))return;for(auto&o:q)if(o.k==j.k)return;if(q.size()>12)q.pop_front();q.push_back(std::move(j));if(!th.joinable())th=std::thread([this]{std::unique_lock<std::mutex> l(m);for(;;){cv.wait(l,[&]{return quit||!q.empty();});if(quit)return;Job j=std::move(q.front());q.pop_front();l.unlock();auto f=std::make_shared<Flow>(between(j.a,j.b,j.w,j.h));l.lock();known[j.k]=f;age.push_back(j.k);if(age.size()>260){known.erase(age.front());age.pop_front();}done.notify_all();}});cv.notify_one(); }
  FlowP wait(u64 k){std::unique_lock<std::mutex> l(m);done.wait_for(l,std::chrono::seconds(2),[&]{return known.count(k)>0;});auto i=known.find(k);return i==known.end()?nullptr:i->second;}
  ~Worker(){{std::lock_guard<std::mutex> l(m);quit=true;}cv.notify_all();if(th.joinable())th.join();}
};
}
