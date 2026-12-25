// Own paintings beside the places that are only 640 columns wide. Each one is a strip that reaches some columns into the old picture; for every line it is
// known where the old picture ends and how it runs into the new one: at once along trunks, rocks and walls, over some columns where alike ground, snow or sky meets. The strips lie in plus.dat ("side18r.jpg",
// with the joins in "sides.bin"); the finished dots are made here, in the colours of the place and with the same loose dots, so that they go through all later steps like the rest.
#include "widen.h"
#include "../third_party/stb_image.h"
#include <cmath>
#include <cstring>
#include <map>
#include <algorithm>
namespace {
struct Strip{int ov=0,m=0;u8 at[960];/* per line: where the join begins, in half dots, and how wide it is, in quarter dots */std::vector<u8> jpg;};
std::map<std::pair<u64,int>,Strip> strips;
typedef std::vector<float> Pic;
// Some places need more than a strip: there the ground, a wall, a pillar or a fence goes on with parts of the old picture itself (moved, turned over, seen from nearer), found at run time by a recipe:
// "recNN.png": for every dot which two parts lie there, how much the first one shows and how much own painting covers them; "recNNp.jpg": that painting; "recNNf.jpg": the light on the ground;
// "recNNk.jpg": light on parts put down as they are; "recNNm.png": where the old picture shows free ground, so that its light can be told from its stones. "rec.bin" holds the parts.
struct Part{int kind=0;float a=0,b=1,c=0,d=0,e=0,f=1,more=1;};
struct Recipe{int lib=0,w=0;std::vector<Part> T;std::vector<u8> map,own,light,gain,open;};
std::map<u64,Recipe> recipes;
struct Img{int w=0,h=0;u8*p=nullptr;Img(const std::vector<u8>&f,int n){int c;if(!f.empty())p=stbi_load_from_memory(f.data(),(int)f.size(),&w,&h,&c,n);}~Img(){if(p)stbi_image_free(p);}Img(const Img&)=delete;Img&operator=(const Img&)=delete;};
void blur(Pic&v,int w,int h,int n,float s){ const int r=(int)(s*3.6f+.5f);std::vector<float> g(r+1);float t=0;for(int i=0;i<=r;i++)t+=(g[i]=expf(-.5f*i*i/(s*s)))*(i?2:1);for(float&q:g)q/=t;auto at=[](int i,int m){while(i<0||i>=m)i=i<0?-i:2*m-2-i;return i;};Pic o(v.size(),0.f);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){float*q=&o[((size_t)y*w+x)*n];for(int k=-r;k<=r;k++){const float*p=&v[((size_t)y*w+at(x+k,w))*n];const float m=g[abs(k)];for(int c=0;c<n;c++)q[c]+=p[c]*m;}}std::fill(v.begin(),v.end(),0.f);
  for(int y=0;y<h;y++)for(int k=-r;k<=r;k++){const float*p=&o[(size_t)at(y+k,h)*w*n];float*q=&v[(size_t)y*w*n];const float m=g[abs(k)];for(int i=0;i<w*n;i++)q[i]+=p[i]*m;} }
bool cook(const Recipe&R,const BitmapP&b,const Pic&src,Pic&w,std::vector<u8>&nw,Bitmap&out,int l){ const int W=R.w;Img M(R.map,4),P(R.own,3),F(R.light,3),K(R.gain,1),O(R.open,1);if(!M.p||M.w!=W||M.h!=480)return false;for(const Img*i:{&P,&F,&K})if(i->p&&(i->w!=W||i->h!=480))return false;
  Pic o=src;if(R.lib==39)for(int y=0;y<480;y++)for(int k=0;k<3;k++)o[((size_t)y*640+639)*3+k]=o[((size_t)y*640+638)*3+k]; /* its last column is damaged */
  if(R.lib==39)for(int y=0;y<480;y++){const size_t i=(size_t)y*W+l+639;if(!M.p[i*4]&&!M.p[i*4+3])out.px[i]=b->px[(size_t)y*640+638];}
  Pic det;if(O.p&&F.p&&O.w==640&&O.h==480){Pic lo((size_t)640*480*4);for(size_t i=0;i<(size_t)640*480;i++){const float m=O.p[i]>127;for(int k=0;k<3;k++)lo[i*4+k]=o[i*3+k]*m;lo[i*4+3]=m;}blur(lo,640,480,4,13);det.assign(o.size(),1.f);for(size_t i=0;i<(size_t)640*480;i++)if(O.p[i]>127)for(int k=0;k<3;k++)det[i*3+k]=(o[i*3+k]+6)/(lo[i*4+k]/(lo[i*4+3]+1e-4f)+6);}
  auto get=[&](int part,int x,int y,float*c){const Part&t=R.T[part];const bool d=t.kind==1&&!det.empty();const Pic&s=d?det:o;const float sx=std::clamp(t.a+t.b*x+t.c*y,0.f,639.f),sy=std::clamp(t.d+t.e*x+t.f*y,0.f,479.f);const int X=std::min(638,(int)sx),Y=std::min(478,(int)sy);const float u=sx-X,v=sy-Y;const float*p=&s[((size_t)Y*640+X)*3];const size_t i=(size_t)y*W+x;for(int k=0;k<3;k++){float q=(p[k]*(1-u)+p[k+3]*u)*(1-v)+(p[k+1920]*(1-u)+p[k+1923]*u)*v;if(d){q=std::clamp(q,.15f,6.f);if(t.more!=1)q=powf(q,t.more);q=(F.p[i*3+k]+6)*q-6;}else if(part&&K.p)q*=K.p[i]/128.f;c[k]=q;}};
  for(int y=0;y<480;y++)for(int x=0;x<W;x++){const size_t i=(size_t)y*W+x;const u8*m=&M.p[i*4];const int A=m[0],B=m[1],s=m[2],a=m[3];if((size_t)A>=R.T.size()||(size_t)B>=R.T.size())return false;const bool in=x>=l&&x<l+640;if(!a&&!A&&!(s<255&&B)&&in)continue;
    if(!a&&s==255&&R.T[A].kind==0&&(!K.p||abs(K.p[i]-128)<2)){const Part&t=R.T[A];const float sx=t.a+t.b*x+t.c*y,sy=t.d+t.e*x+t.f*y;if(fabsf(t.b)==1&&t.f==1&&!t.c&&!t.e&&sx>=0&&sx<=639&&sy>=0&&sy<=479&&fabsf(sx-roundf(sx))<.01f&&fabsf(sy-roundf(sy))<.01f){out.px[i]=b->px[(size_t)lroundf(sy)*640+lroundf(sx)];continue;}} // the very dots of the old picture
    float c[3],e[3];get(A,x,y,c);if(s<255){get(B,x,y,e);const float q=s/255.f;for(int k=0;k<3;k++)c[k]=c[k]*q+e[k]*(1-q);}if(a&&P.p){const float q=a/255.f;for(int k=0;k<3;k++)c[k]+=(P.p[i*3+k]-c[k])*q;}for(int k=0;k<3;k++)w[i*3+k]=std::clamp(c[k],0.f,255.f);nw[i]=1;}
  return true; }
}
void sidesLoad(const std::function<const std::vector<u8>*(const std::string&)>&get){ strips.clear();recipes.clear();
  if(auto b=get("rec.bin")){const std::vector<u8> d=*b;for(size_t p=0;p+12<=d.size();){Recipe r;r.lib=d[p];const int n=d[p+1];r.w=rd16(&d[p+2]);const u64 k=(u64)rd32(&d[p+4])|(u64)rd32(&d[p+8])<<32;p+=12;if(p+(size_t)n*32>d.size())break;for(int i=0;i<n;i++,p+=32){float f[8];memcpy(f,&d[p],32);r.T.push_back({(int)f[0],f[1],f[2],f[3],f[4],f[5],f[6],f[7]});}auto part=[&](const char*e,std::vector<u8>&v){char s[24];snprintf(s,24,"rec%d%s",r.lib,e);if(auto q=get(s))v=*q;};part(".png",r.map);part("p.jpg",r.own);part("f.jpg",r.light);part("k.jpg",r.gain);part("m.png",r.open);if(!r.map.empty()&&n)recipes[k]=std::move(r);}}
  auto b=get("sides.bin");if(!b)return;const std::vector<u8> d=*b;for(size_t p=0;p+972<=d.size();p+=972){Strip s;const int lib=d[p],sd=d[p+1]&1;s.ov=d[p+2];s.m=d[p+3];const u64 k=(u64)rd32(&d[p+4])|(u64)rd32(&d[p+8])<<32;memcpy(s.at,&d[p+12],960);char n[32];snprintf(n,32,"side%02d%c.jpg",lib,sd?'r':'l');auto j=get(n);if(!j)continue;s.jpg=*j;strips[{k,sd}]=std::move(s);} }
BitmapP paintedScene(const BitmapP&b,u64 key,int /*lib*/,const u8 pal[256][3],int an){ const Strip*S[2]={};auto rc=recipes.find(key);const Recipe*R=rc==recipes.end()?nullptr:&rc->second;for(int s=0;s<2&&!R;s++){if(an&&(s==0)!=(an>0))continue;auto i=strips.find({key,s});if(i==strips.end())return nullptr;S[s]=&i->second;}
  const int l=R?(an<0?0:an>0?214:107):S[0]?S[0]->m:0,r=R?(an<0?214:an>0?0:107):S[1]?S[1]->m:0,W=640+l+r;Pic o((size_t)640*480*3),w((size_t)W*480*3,0.f);for(size_t i=0;i<b->px.size();i++)for(int k=0;k<3;k++)o[i*3+k]=pal[b->px[i]][k];for(int y=0;y<480;y++)memcpy(&w[((size_t)y*W+l)*3],&o[(size_t)y*1920],1920*sizeof(float));
  auto out=std::make_shared<Bitmap>();out->type=b->type;out->w=W;out->h=480;out->px.assign((size_t)W*480,0);for(int y=0;y<480;y++)memcpy(&out->px[(size_t)y*W+l],&b->px[(size_t)y*640],640);std::vector<u8> nw((size_t)W*480,0);u64 h=key*31+11;
  for(int s=0;s<2;s++)if(S[s]){const Strip&q=*S[s];int sw=0,sh=0,c;u8*p=stbi_load_from_memory(q.jpg.data(),(int)q.jpg.size(),&sw,&sh,&c,3);if(!p||sw!=q.ov+q.m||sh!=480){if(p)stbi_image_free(p);return nullptr;}for(size_t i=0;i<q.jpg.size();i+=97)h=(h^q.jpg[i])*1099511628211ull;for(u8 v:q.at)h=(h^v)*1099511628211ull;
      for(int y=0;y<480;y++)for(int i=q.at[y]/2;i<sw;i++){float a=std::clamp((i+.5f-q.at[y]*.5f)/(std::max(1,(int)q.at[480+y])*.25f),0.f,1.f);a*=a*(3-2*a);if(a<.02f)continue;const int x=s?W-sw+i:sw-1-i;float*z=&w[((size_t)y*W+x)*3];const u8*t=&p[((size_t)y*sw+i)*3];for(int k=0;k<3;k++)z[k]+=(t[k]-z[k])*a;nw[(size_t)y*W+x]=1;}stbi_image_free(p);}
  if(R){if(R->w!=W||!cook(*R,b,o,w,nw,*out,l))return nullptr;for(auto*f:{&R->map,&R->own,&R->light,&R->gain})for(size_t i=0;i<f->size();i+=97)h=(h^(*f)[i])*1099511628211ull;}
  // Back to the colours of the place. What a dot is off by goes to its neighbours, as in the old pictures.
  int cnt[256]={};for(u8 v:b->px)cnt[v]++;std::vector<int> use;for(int i=1;i<255;i++)if(cnt[i]>3)use.push_back(i);if(use.empty())return nullptr;std::vector<float> er((size_t)(W+2)*3,0),nx;for(int y=0;y<480;y++){nx.assign(er.size(),0.f);const bool back=y&1;float e[3]={};for(int j=0;j<W;j++){const int x=back?W-1-j:j,dx=back?-1:1;const size_t i=(size_t)y*W+x;if(!nw[i]){e[0]=e[1]=e[2]=0;continue;}float t[3];for(int k=0;k<3;k++)t[k]=std::clamp(w[i*3+k]+std::clamp(e[k]*.42f+er[(x+1)*3+k],-26.f,26.f),0.f,255.f);int v=use[0];float best=1e9f;for(int q:use){const u8*z=pal[q];const float a0=z[0]-t[0],a1=z[1]-t[1],a2=z[2]-t[2],d=a0*a0+a1*a1*1.6f+a2*a2*.7f;if(d<best){best=d;v=q;}}out->px[i]=(u8)v;for(int k=0;k<3;k++){e[k]=t[k]-pal[v][k];nx[(x+1)*3+k]+=e[k]*.3f;nx[(x+1-dx)*3+k]+=e[k]*.18f;nx[(x+1+dx)*3+k]+=e[k]*.05f;}}er.swap(nx);}
  out->key=h?h:1;return out; }
