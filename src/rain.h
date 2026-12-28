// The rain of the opening film. It was laid over the finished drawings in blocks of two dots and more, and enlarged it is a rain of little steps.
// Here the streaks are lifted off the picture, drawn out along the way they fall and laid back; everything else stays as it was.
#pragma once
#include "res.h"
#include <algorithm>
#include <cmath>
#include <future>
#include <vector>
struct FilmRain{ static constexpr int W=640,H=480; typedef std::vector<float> F; F I[3],B[3],T[3],t,a,b,v,h,m,q;
  // Pictures of the finished opening in which it rains, and how far a drop moves sideways while it falls one dot.
  static float falls(int n){ static constexpr struct{int a,b;float d;} S[]={{336,460,.48f},{461,485,.42f},{486,501,.52f},{662,725,-.42f},{726,811,.38f},{812,844,.4f},{862,877,.4f},{878,921,-.52f},{922,957,-.42f},{958,987,.5f}};for(auto&s:S)if(n>=s.a&&n<=s.b)return s.d;return 0; }
  template<class G> static void rows(G g){ std::future<void> j[3];for(int i=0;i<3;i++)j[i]=std::async(std::launch::async,[=]{g(H*(i+1)/4,H*(i+2)/4);});g(0,H/4);for(auto&k:j)k.get(); }
  // the mean along the line of fall, seven dots up and down
  static void along(const F&s,F&o,float d,float k){ o.resize((size_t)W*H);rows([&s,&o,d,k](int y0,int y1){for(int y=y0;y<y1;y++){float*r=&o[(size_t)y*W];std::fill(r,r+W,0.f);float all=0;for(int i=-7;i<=7;i++)all+=expf(-i*i/24.5f);
      for(int i=-7;i<=7;i++){const float w=k*expf(-i*i/24.5f)/all,x=i*d;const int X=(int)floorf(x);const float f=x-X;const float*p=&s[(size_t)std::clamp(y+i,0,H-1)*W];const int l=std::max(0,-X),e=std::min(W,W-1-X);for(int c=l;c<e;c++)r[c]+=w*(p[c+X]*(1-f)+p[c+X+1]*f);}}}); }
  static void box(F&s,F&u,int rx,int ry){ u.resize(s.size());rows([&s,&u,rx](int y0,int y1){for(int y=y0;y<y1;y++){const float*p=&s[(size_t)y*W];float*o=&u[(size_t)y*W],n=0;for(int x=-rx;x<=rx;x++)n+=p[std::clamp(x,0,W-1)];for(int x=0;x<W;x++){o[x]=n/(2*rx+1);n+=p[std::min(W-1,x+rx+1)]-p[std::max(0,x-rx)];}}});
    F n(W,0.f);for(int y=-ry;y<=ry;y++){const float*p=&u[(size_t)std::clamp(y,0,H-1)*W];for(int x=0;x<W;x++)n[x]+=p[x];}for(int y=0;y<H;y++){float*o=&s[(size_t)y*W];const float*p=&u[(size_t)std::min(H-1,y+ry+1)*W],*z=&u[(size_t)std::max(0,y-ry)*W];for(int x=0;x<W;x++){o[x]=n[x]/(2*ry+1);n[x]+=p[x]-z[x];}} }
  static void most(F&s,F&u,int r){ u.resize(s.size());rows([&s,&u,r](int y0,int y1){for(int y=y0;y<y1;y++)for(int x=0;x<W;x++){float z=0;for(int i=std::max(0,x-r);i<=std::min(W-1,x+r);i++)z=std::max(z,s[(size_t)y*W+i]);u[(size_t)y*W+x]=z;}});
    rows([&s,&u,r](int y0,int y1){for(int y=y0;y<y1;y++){float*o=&s[(size_t)y*W];std::fill(o,o+W,0.f);for(int j=std::max(0,y-r);j<=std::min(H-1,y+r);j++){const float*p=&u[(size_t)j*W];for(int x=0;x<W;x++)o[x]=std::max(o[x],p[x]);}}}); }
  void run(u8*rgb,float d){ const size_t N=(size_t)W*H;for(auto*z:{&I[0],&I[1],&I[2],&B[0],&B[1],&B[2],&T[0],&T[1],&T[2],&t,&h,&m,&q})z->resize(N);
    // what is brighter than both its sides within seven dots
    rows([this,rgb](int y0,int y1){float e[W];for(int y=y0;y<y1;y++){const size_t r=(size_t)y*W;for(int c=0;c<3;c++){float*i=&I[c][r],*o=&B[c][r],*s=&T[c][r];for(int x=0;x<W;x++)i[x]=rgb[(r+x)*3+c];for(int x=0;x<W;x++){float z=255;for(int k=std::max(0,x-3);k<=std::min(W-1,x+3);k++)z=std::min(z,i[k]);e[x]=z;}for(int x=0;x<W;x++){float z=0;for(int k=std::max(0,x-3);k<=std::min(W-1,x+3);k++)z=std::max(z,e[k]);o[x]=z;s[x]=i[x]-z;}}
      for(int x=0;x<W;x++){const float R=T[0][r+x],G=T[1][r+x],L=T[2][r+x];t[r+x]=std::min(40.f,.5f*std::min({R,G,L})+(R+G+L)/6);const float cr=I[0][r+x],cg=I[1][r+x],cb=I[2][r+x];q[r+x]=cr>150&&cg>95&&cr-cb>55;}}});
    along(t,b,d,1);along(t,a,-d,1);along(t,v,0,1);h=t;F u;box(h,u,7,1);
    for(size_t i=0;i<N;i++){const float o=1.05f*std::max({a[i],v[i],h[i]});m[i]=std::clamp((b[i]-o)/(b[i]*.18f+1),0.f,1.f)*std::clamp((b[i]-2)/3,0.f,1.f);}
    h=m;box(h,u,20,20);most(m,u,2);for(size_t i=0;i<N;i++)if(t[i]>0)m[i]=std::max(m[i],std::clamp((20-t[i])/8,0.f,1.f)*std::clamp((h[i]-.06f)/.08f,0.f,1.f)*std::clamp((60-std::max({B[0][i],B[1][i],B[2][i]}))/20,0.f,1.f)); // loose crumbs of the blocks
    box(m,u,1,1);most(q,u,7);box(q,u,2,2);box(q,u,1,1); // faces and hands are left alone
    F s[3];double all[3]={};for(int c=0;c<3;c++){along(T[c],s[c],d,1.12f);for(size_t i=0;i<N;i+=7)all[c]+=s[c][i];box(B[c],u,0,1);box(B[c],u,0,1);}const float g=(float)std::max(1.,(all[0]+all[1]+all[2])/3);
    rows([&,this](int y0,int y1){for(size_t i=(size_t)y0*W;i<(size_t)y1*W;i++){const float k=m[i]*(1-q[i]),l=(s[0][i]+s[1][i]+s[2][i])/6;for(int c=0;c<3;c++)rgb[i*3+c]=(u8)std::clamp((B[c][i]+s[c][i]*.5f+l*(float)all[c]/g)*k+I[c][i]*(1-k)+.5f,0.f,255.f);}}); }
};
