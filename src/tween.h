// In-between pictures for the early opening, which has 8 drawings a second and runs beside a film with 12. Movement is measured both
// ways between two drawings; the picture in the middle is used only where both ways agree. Where a small thing changes on the spot (a
// mouth, an eye) the nearer drawing is taken as it is. If anything larger does not agree, there is no picture and the drawing stays.
#pragma once
#include <vector>
#include <cmath>
#include <cstring>
#include <algorithm>
struct Tween{ typedef unsigned char u8; static constexpr int W=640,H=480; struct F{float x,y;};
  struct Lum{int w,h;std::vector<u8> p;}; typedef std::vector<Lum> Pyr;
  static Pyr pyramid(const u8*rgb){ Pyr r(3);Lum&a=r[0];a.w=W/2;a.h=H/2;a.p.resize(a.w*a.h);for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){const u8*p=rgb+(size_t)(y*2*W+x*2)*3,*q=p+W*3;a.p[y*a.w+x]=(u8)((2*(p[0]+p[3]+q[0]+q[3])+5*(p[1]+p[4]+q[1]+q[4])+(p[2]+p[5]+q[2]+q[5]))/32);}
    for(int k=1;k<3;k++){const Lum&s=r[k-1];Lum&d=r[k];d.w=s.w/2;d.h=s.h/2;d.p.resize(d.w*d.h);for(int y=0;y<d.h;y++)for(int x=0;x<d.w;x++){const u8*p=&s.p[(size_t)y*2*s.w+x*2];d.p[y*d.w+x]=(u8)((p[0]+p[1]+p[s.w]+p[s.w+1]+2)/4);}}return r; }
  static constexpr int B=8,S=4;
  static int sad(const Lum&a,const Lum&b,int x,int y,int u,int v,int lim){ int s=0;const int X=x+u,Y=y+v;if(X>=0&&Y>=0&&X+B<=b.w&&Y+B<=b.h){for(int j=0;j<B;j++){const u8*p=&a.p[(size_t)(y+j)*a.w+x],*q=&b.p[(size_t)(Y+j)*b.w+X];for(int i=0;i<B;i++)s+=abs(p[i]-q[i]);if(s>=lim)return s;}return s;}
    for(int j=0;j<B;j++){const int yy=std::clamp(Y+j,0,b.h-1);for(int i=0;i<B;i++)s+=abs(a.p[(size_t)(y+j)*a.w+x+i]-b.p[(size_t)yy*b.w+std::clamp(X+i,0,b.w-1)]);if(s>=lim)return s;}return s; }
  // Movement of every point of a (half size) towards b.
  static std::vector<F> flow(const Pyr&A,const Pyr&Bq){ std::vector<F> up;int uw=0,uh=0;for(int k=2;k>=0;k--){const Lum&a=A[k],&b=Bq[k];const int gw=(a.w-B)/S+1,gh=(a.h-B)/S+1;std::vector<F> g(gw*gh);std::vector<int> cu(gw*gh),cv(gw*gh);
      for(int pass=0;pass<2;pass++)for(int n=0;n<gw*gh;n++){const int id=pass?gw*gh-1-n:n,gx=id%gw,gy=id/gw,x=gx*S,y=gy*S;int bu,bv,best;auto T=[&](int u,int v){if(abs(u)>60||abs(v)>60)return;int c=sad(a,b,x,y,u,v,best);if(c+4<best){best=c;bu=u;bv=v;}};
        if(!pass){bu=bv=0;best=sad(a,b,x,y,0,0,1<<30)-24;if(!up.empty()){const F&q=up[(size_t)std::min(uh-1,(y+B/2)/2)*uw+std::min(uw-1,(x+B/2)/2)];T((int)lroundf(q.x*2),(int)lroundf(q.y*2));}else for(int v=-12;v<=12;v+=2)for(int u=-12;u<=12;u+=2)T(u,v);}
        else{bu=cu[id];bv=cv[id];best=sad(a,b,x,y,bu,bv,1<<30);}
        if(best>40)for(int d:{pass?1:-1})for(int q=0;q<3;q++){const int nx=gx+(q!=1)*d,ny=gy+(q!=0)*d;if(nx>=0&&ny>=0&&nx<gw&&ny<gh)T(cu[ny*gw+nx],cv[ny*gw+nx]);}
        if(best>40)for(int r=0;r<4;r++){const int u=bu,v=bv;T(u+1,v);T(u-1,v);T(u,v+1);T(u,v-1);if(u==bu&&v==bv)break;}
        cu[id]=bu;cv[id]=bv; }
      for(int id=0;id<gw*gh;id++){const int x=id%gw*S,y=id/gw*S,u=cu[id],v=cv[id];F f{(float)u,(float)v};if(k==0){auto sub=[&](int l,int m,int r){const int d=l-2*m+r;return d>0?std::clamp(.5f*(l-r)/d,-.5f,.5f):0.f;};const int m=sad(a,b,x,y,u,v,1<<30);if(m>60){f.x+=sub(sad(a,b,x,y,u-1,v,1<<30),m,sad(a,b,x,y,u+1,v,1<<30));f.y+=sub(sad(a,b,x,y,u,v-1,1<<30),m,sad(a,b,x,y,u,v+1,1<<30));}}g[id]=f;}
      // every point: the patches that lie over it, those that fit count more
      std::vector<F> o(a.w*a.h);std::vector<float> n(a.w*a.h,0);for(auto&f:o)f={0,0};for(int id=0;id<gw*gh;id++){const int x=id%gw*S,y=id/gw*S;const F f=g[id];const int u=(int)lroundf(f.x),v=(int)lroundf(f.y);for(int j=0;j<B;j++)for(int i=0;i<B;i++){const int X=std::clamp(x+i+u,0,b.w-1),Y=std::clamp(y+j+v,0,b.h-1);const int e=abs(a.p[(size_t)(y+j)*a.w+x+i]-b.p[(size_t)Y*b.w+X]);const float w=1.f/(1+e*e*.25f);const size_t q=(size_t)(y+j)*a.w+x+i;o[q].x+=f.x*w;o[q].y+=f.y*w;n[q]+=w;}}
      for(size_t q=0;q<o.size();q++)if(n[q]>0){o[q].x/=n[q];o[q].y/=n[q];}
      up.swap(o);uw=a.w;uh=a.h; } return up; }
  static void take(const u8*s,const std::vector<F>&f,float t,u8*o){ const int w=W/2,h=H/2;for(int y=0;y<H;y++)for(int x=0;x<W;x++){const float hx=std::clamp(x*.5f-.25f,0.f,w-1.001f),hy=std::clamp(y*.5f-.25f,0.f,h-1.001f);const int X=(int)hx,Y=(int)hy;const float fx=hx-X,fy=hy-Y;const F*p=&f[(size_t)Y*w+X];
      const float u=(p[0].x*(1-fx)+p[1].x*fx)*(1-fy)+(p[w].x*(1-fx)+p[w+1].x*fx)*fy,v=(p[0].y*(1-fx)+p[1].y*fx)*(1-fy)+(p[w].y*(1-fx)+p[w+1].y*fx)*fy;u8*q=o+((size_t)y*W+x)*3;if(fabsf(u)+fabsf(v)<.12f){memcpy(q,s+((size_t)y*W+x)*3,3);continue;}
      const float sx=std::clamp(x-u*2*t,0.f,W-1.001f),sy=std::clamp(y-v*2*t,0.f,H-1.001f);const int A=(int)sx,C=(int)sy;const float ax=sx-A,ay=sy-C;const u8*r=s+((size_t)C*W+A)*3,*z=r+W*3;for(int c=0;c<3;c++)q[c]=(u8)((r[c]*(1-ax)+r[c+3]*ax)*(1-ay)+(z[c]*(1-ax)+z[c+3]*ax)*ay+.5f);} }
  // The picture at t (0 to 1) between a and b. False: the two are too far apart.
  static bool make(const u8*a,const u8*b,float t,std::vector<u8>&o,float*why=nullptr){ const Pyr A=pyramid(a),Bq=pyramid(b);long d=0;for(size_t i=0;i<A[2].p.size();i++)d+=abs(A[2].p[i]-Bq[2].p[i]);if(d>(long)A[2].p.size()*34)return false;const auto f=flow(A,Bq),g=flow(Bq,A);std::vector<u8> p((size_t)W*H*3),q((size_t)W*H*3);take(a,f,t,p.data());take(b,g,1-t,q.data());
    const bool first=t<.5f;o=first?p:q;const u8*s=first?a:b;static constexpr int G=16,gw=W/G,gh=H/G;std::vector<int> bad(gw*gh,0),mv(gw*gh,0);for(int y=0;y<H;y++)for(int x=0;x<W;x++){const size_t k=((size_t)y*W+x)*3;const int e=abs(p[k]-q[k])+abs(p[k+1]-q[k+1])+abs(p[k+2]-q[k+2]);const int c=y/G*gw+x/G;bad[c]+=e>84;const F&v=(first?f:g)[(size_t)(y/2)*(W/2)+x/2];mv[c]+=fabsf(v.x)+fabsf(v.y)>1;}
    int far=0,tot=0;std::vector<char> swap(gw*gh,0);for(int c=0;c<gw*gh;c++){tot+=bad[c];if(bad[c]<G*G/6)continue;int m=0,n=0;const int cx=c%gw,cy=c/gw;for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++)if((i||j)&&cx+i>=0&&cx+i<gw&&cy+j>=0&&cy+j<gh){m+=mv[(cy+j)*gw+cx+i];n+=G*G;}if(m*5<n)swap[c]=1;else far++;}
    if(why){why[0]=tot/(float)(W*H);why[1]=(float)far;}if(far>45||tot>W*H/45)return false;for(int c=0;c<gw*gh;c++)if(swap[c])for(int y=c/gw*G;y<c/gw*G+G;y++)memcpy(&o[((size_t)y*W+c%gw*G)*3],s+((size_t)y*W+c%gw*G)*3,G*3);return true; }
};
