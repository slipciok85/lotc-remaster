// In-between frames for the 12 fps cartoon videos. Only camera moves (pans and zooms of the whole picture) are smoothed; drawings are never bent.
#pragma once
#include "res.h"
#include <algorithm>
#include <cmath>
struct Interp{ static constexpr int W=640,H=480,B=16,GX=W/B,GY=H/B; std::vector<u8> a,b,la,lb; bool sure[GY][GX],still[GY][GX]; bool ok=false; int have=0;
  void reset(){have=0;ok=false;}
  void push(const u8*rgb){ a.swap(b);la.swap(lb);b.assign(rgb,rgb+W*H*3);lb.resize(W*H/4);for(int y=0;y<H/2;y++)for(int x=0;x<W/2;x++){const u8*p=&b[(size_t)(y*2*W+x*2)*3],*q=p+W*3;lb[y*W/2+x]=(u8)((2*(p[0]+p[3]+q[0]+q[3])+5*(p[1]+p[4]+q[1]+q[4])+(p[2]+p[5]+q[2]+q[5]))/32);}if(have<2)have++;ok=have==2&&analyse(); }
  int sad(int x,int y,int dx,int dy,int lim){ // block at half size, seen from the middle of the interval
    const int w=W/2,h=H/2,n=12;int ax=x-dx,ay=y-dy,bx=x+dx,by=y+dy;int s=0;for(int j=0;j<n;j+=1){int Y0=std::clamp(ay+j,0,h-1),Y1=std::clamp(by+j,0,h-1);for(int i=0;i<n;i+=1)s+=abs(la[Y0*w+std::clamp(ax+i,0,w-1)]-lb[Y1*w+std::clamp(bx+i,0,w-1)]);if(s>=lim)return s;}return s; }
  bool analyse(){ long d=0;for(size_t i=0;i<la.size();i+=3)d+=abs(la[i]-lb[i]);if(d*3/(long)la.size()>38)return false;int mov=0;static int V[GY][GX][2];
    for(int gy=0;gy<GY;gy++)for(int gx=0;gx<GX;gx++){int x=gx*B/2-2,y=gy*B/2-2;int s0=sad(x,y,0,0,1<<30);V[gy][gx][0]=V[gy][gx][1]=0;still[gy][gx]=s0<144*2;sure[gy][gx]=true;if(still[gy][gx])continue;mov++;int best=s0-144,bx=0,by=0;auto T=[&](int dx,int dy){int c=sad(x,y,dx,dy,best)+(abs(dx)+abs(dy))*10;if(c<best){best=c;bx=dx;by=dy;}};
      if(gx)T(V[gy][gx-1][0],V[gy][gx-1][1]);if(gy)T(V[gy-1][gx][0],V[gy-1][gx][1]);if(gy&&gx<GX-1)T(V[gy-1][gx+1][0],V[gy-1][gx+1][1]);for(int r:{8,4}){int cx=bx,cy=by;for(int j=-2;j<=2;j++)for(int i=-2;i<=2;i++)if(i||j)T(cx+i*r/(r==8?1:2),cy+j*r/(r==8?1:2));}for(int k=0;k<6;k++){int cx=bx,cy=by;T(cx+1,cy);T(cx-1,cy);T(cx,cy+1);T(cx,cy-1);if(cx==bx&&cy==by)break;}
      V[gy][gx][0]=bx;V[gy][gx][1]=by;int c=sad(x,y,bx,by,1<<30);sure[gy][gx]=c<144*7;}
    if(!mov)return false; // one pan and zoom for the whole picture: v = c + s * position
    struct Q{float x,y,vx,vy;};static std::vector<Q> q;q.clear();for(int gy=0;gy<GY;gy++)for(int gx=0;gx<GX;gx++){int x=gx*8,y=gy*8,lo=255,hi=0;for(int j=0;j<8;j++)for(int i=0;i<8;i++){int v=la[(size_t)(y+j)*(W/2)+x+i];lo=std::min(lo,v);hi=std::max(hi,v);}if(hi-lo<26)continue;q.push_back({gx*16+8-W/2.f,gy*16+8-H/2.f,V[gy][gx][0]*4.f,V[gy][gx][1]*4.f});}
    if(q.size()<150)return false;float s=0,cx=0,cy=0;int top=0;for(size_t k=0;k<q.size();k+=5){int n=0;for(auto&p:q)if(fabsf(p.vx-q[k].vx)<=4&&fabsf(p.vy-q[k].vy)<=4)n++;if(n>top){top=n;cx=q[k].vx;cy=q[k].vy;}}
    float tol=5;int in=0;for(int it=0;it<6;it++){double n=0,sx=0,sy=0,vx=0,vy=0,xx=0,xv=0;for(auto&p:q){if(fabsf(p.vx-cx-s*p.x)>tol||fabsf(p.vy-cy-s*p.y)>tol)continue;n++;sx+=p.x;sy+=p.y;vx+=p.vx;vy+=p.vy;xx+=p.x*p.x+p.y*p.y;xv+=p.x*p.vx+p.y*p.vy;}if(n<100)return false;double d=xx-(sx*sx+sy*sy)/n;s=(float)(d>1?(xv-(sx*vx+sy*vy)/n)/d:0);cx=(float)((vx-s*sx)/n);cy=(float)((vy-s*sy)/n);in=(int)n;tol=std::max(2.6f,tol*.8f);}
    int st=0;for(auto&p:q)if(fabsf(p.vx)+fabsf(p.vy)<1&&fabsf(cx+s*p.x)+fabsf(cy+s*p.y)>2)st++;if(in<(int)(q.size()*.42f)||st>(int)(q.size()*.1f)||fabsf(cx)+fabsf(cy)+fabsf(s)*W/2<1.2f)return false;gc[0]=cx;gc[1]=cy;gs=s;return true; }
  float gc[2]={},gs=0;
  void at(float t,u8*o,int st){ // rgba rows of st bytes, alpha untouched
    bool first=t<.5f;const auto&S=first?a:b;float u=first?t:t-1;for(int y=0;y<H;y++){u8*q=o+(size_t)y*st;for(int x=0;x<W;x++,q+=4){float px=x+.5f-W/2.f,py=y+.5f-H/2.f,X=x-(gc[0]+gs*px)*u,Y=y-(gc[1]+gs*py)*u;float C[3];if(X<0||Y<0||X>W-1||Y>H-1){float r=first?t-1:t;smp(first?b:a,x-(gc[0]+gs*px)*r,y-(gc[1]+gs*py)*r,C);}else smp(S,X,Y,C);q[0]=(u8)(C[0]+.5f);q[1]=(u8)(C[1]+.5f);q[2]=(u8)(C[2]+.5f);}} }
  static void smp(const std::vector<u8>&v,float x,float y,float*o){x=std::clamp(x,0.f,W-1.001f);y=std::clamp(y,0.f,H-1.001f);int X=(int)x,Y=(int)y;float fx=x-X,fy=y-Y;const u8*p=&v[((size_t)Y*W+X)*3],*q=p+W*3;for(int c=0;c<3;c++)o[c]=(p[c]*(1-fx)+p[c+3]*fx)*(1-fy)+(q[c]*(1-fx)+q[c+3]*fx)*fy;}
};
