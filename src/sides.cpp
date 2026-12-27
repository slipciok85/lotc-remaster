// Own paintings beside the places that are only 640 columns wide. Each one is a strip that reaches some columns into the old picture; for every line it is
// known where the old picture ends and how it runs into the new one: at once along trunks, rocks and walls, over some columns where alike ground, snow or sky meets. The strips lie in plus.dat ("side18r.jpg",
// with the joins in "sides.bin"); a place that looks otherwise later in the story uses the same strip and may lay one more picture over it ("side08r1.png"). The finished dots are made here, in the colours of the place and with the same loose dots, so that they go through all later steps like the rest.
#include "widen.h"
#include "scenes.h"
#include "../third_party/stb_image.h"
#include <cmath>
#include <cstring>
#include <map>
#include <mutex>
#include <algorithm>
namespace {
struct Strip{int ov=0,m=0;u8 at[960];/* per line: where the join begins, in half dots, and how wide it is, in quarter dots */std::vector<u8> jpg,over;};
std::map<std::pair<u64,int>,Strip> strips;
typedef std::vector<float> Pic;
// Some places need more than a strip: there the ground, a wall, a pillar or a fence goes on with parts of the old picture itself (moved, turned over, seen from nearer), found at run time by a recipe:
// "recNN.png": for every dot which two parts lie there, how much the first one shows and how much own painting covers them; "recNNp.jpg": that painting; "recNNf.jpg": the light on the ground;
// "recNNk.jpg": light on parts put down as they are; "recNNm.png": where the old picture shows free ground, so that its light can be told from its stones. "rec.bin" holds the parts. Another version of the same place has pictures of its own where it needs them ("rec28_1p.jpg") and shares the rest.
struct Part{int kind=0;float a=0,b=1,c=0,d=0,e=0,f=1,more=1;};
struct Recipe{int lib=0,w=0;std::vector<Part> T;std::vector<u8> map,own,light,gain,open;};
std::map<u64,Recipe> recipes;
struct Img{int w=0,h=0;u8*p=nullptr;Img(const std::vector<u8>&f,int n){int c;if(!f.empty())p=stbi_load_from_memory(f.data(),(int)f.size(),&w,&h,&c,n);}~Img(){if(p)stbi_image_free(p);}Img(const Img&)=delete;Img&operator=(const Img&)=delete;};
void blur(Pic&v,int w,int h,int n,float s){ const int r=(int)(s*3.6f+.5f);std::vector<float> g(r+1);float t=0;for(int i=0;i<=r;i++)t+=(g[i]=expf(-.5f*i*i/(s*s)))*(i?2:1);for(float&q:g)q/=t;auto at=[](int i,int m){while(i<0||i>=m)i=i<0?-i:2*m-2-i;return i;};Pic o(v.size(),0.f);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){float*q=&o[((size_t)y*w+x)*n];for(int k=-r;k<=r;k++){const float*p=&v[((size_t)y*w+at(x+k,w))*n];const float m=g[abs(k)];for(int c=0;c<n;c++)q[c]+=p[c]*m;}}std::fill(v.begin(),v.end(),0.f);
  for(int y=0;y<h;y++)for(int k=-r;k<=r;k++){const float*p=&o[(size_t)at(y+k,h)*w*n];float*q=&v[(size_t)y*w*n];const float m=g[abs(k)];for(int i=0;i<w*n;i++)q[i]+=p[i]*m;} }
bool cook(const Recipe&R,const BitmapP&b,const Pic&src,Pic&w,std::vector<u8>&nw,Bitmap&out,int l){ const int W=R.w,H=b->h;const size_t N=(size_t)640*H;Img M(R.map,4),P(R.own,3),F(R.light,3),K(R.gain,1),O(R.open,1);if(!M.p||M.w!=W||M.h!=H)return false;for(const Img*i:{&P,&F,&K})if(i->p&&(i->w!=W||i->h!=H))return false;
  Pic o=src;if(R.lib==39)for(int y=0;y<H;y++)for(int k=0;k<3;k++)o[((size_t)y*640+639)*3+k]=o[((size_t)y*640+638)*3+k]; /* its last column is damaged */
  if(R.lib==39)for(int y=0;y<H;y++){const size_t i=(size_t)y*W+l+639;if(!M.p[i*4]&&!M.p[i*4+3])out.px[i]=b->px[(size_t)y*640+638];}
  Pic det;if(O.p&&F.p&&O.w==640&&O.h==H){Pic lo(N*4);for(size_t i=0;i<N;i++){const float m=O.p[i]>127;for(int k=0;k<3;k++)lo[i*4+k]=o[i*3+k]*m;lo[i*4+3]=m;}blur(lo,640,H,4,13);det.assign(o.size(),1.f);for(size_t i=0;i<N;i++)if(O.p[i]>127)for(int k=0;k<3;k++)det[i*3+k]=(o[i*3+k]+6)/(lo[i*4+k]/(lo[i*4+3]+1e-4f)+6);}
  auto get=[&](int part,int x,int y,float*c){const Part&t=R.T[part];const bool d=t.kind==1&&!det.empty();const Pic&s=d?det:o;const float sx=std::clamp(t.a+t.b*x+t.c*y,0.f,639.f),sy=std::clamp(t.d+t.e*x+t.f*y,0.f,H-1.f);const int X=std::min(638,(int)sx),Y=std::min(H-2,(int)sy);const float u=sx-X,v=sy-Y;const float*p=&s[((size_t)Y*640+X)*3];const size_t i=(size_t)y*W+x;for(int k=0;k<3;k++){float q=(p[k]*(1-u)+p[k+3]*u)*(1-v)+(p[k+1920]*(1-u)+p[k+1923]*u)*v;if(d){q=std::clamp(q,.15f,6.f);if(t.more!=1)q=powf(q,t.more);q=(F.p[i*3+k]+6)*q-6;}else if(part&&K.p)q*=K.p[i]/128.f;c[k]=q;}};
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){const size_t i=(size_t)y*W+x;const u8*m=&M.p[i*4];const int A=m[0],B=m[1],s=m[2],a=m[3];if((size_t)A>=R.T.size()||(size_t)B>=R.T.size())return false;const bool in=x>=l&&x<l+640;if(!a&&!A&&!(s<255&&B)&&in)continue;
    if(!a&&s==255&&R.T[A].kind==0&&(!K.p||abs(K.p[i]-128)<2)){const Part&t=R.T[A];const float sx=t.a+t.b*x+t.c*y,sy=t.d+t.e*x+t.f*y;if(fabsf(t.b)==1&&t.f==1&&!t.c&&!t.e&&sx>=0&&sx<=639&&sy>=0&&sy<=H-1&&fabsf(sx-roundf(sx))<.01f&&fabsf(sy-roundf(sy))<.01f){out.px[i]=b->px[(size_t)lroundf(sy)*640+lroundf(sx)];continue;}} // the very dots of the old picture
    float c[3],e[3];get(A,x,y,c);if(s<255){get(B,x,y,e);const float q=s/255.f;for(int k=0;k<3;k++)c[k]=c[k]*q+e[k]*(1-q);}if(a&&P.p){const float q=a/255.f;for(int k=0;k<3;k++)c[k]+=(P.p[i*3+k]-c[k])*q;}for(int k=0;k<3;k++)w[i*3+k]=std::clamp(c[k],0.f,255.f);nw[i]=1;}
  return true; }
}
void sidesLoad(const std::function<const std::vector<u8>*(const std::string&)>&get){ strips.clear();recipes.clear();
  if(auto b=get("rec.bin")){const std::vector<u8> d=*b;for(size_t p=0;p+12<=d.size();){Recipe r;r.lib=d[p];const int n=d[p+1],ver=rd16(&d[p+2])>>12;r.w=rd16(&d[p+2])&4095;const u64 k=(u64)rd32(&d[p+4])|(u64)rd32(&d[p+8])<<32;p+=12;if(p+(size_t)n*32>d.size())break;for(int i=0;i<n;i++,p+=32){float f[8];memcpy(f,&d[p],32);r.T.push_back({(int)f[0],f[1],f[2],f[3],f[4],f[5],f[6],f[7]});}auto part=[&](const char*e,std::vector<u8>&v){char s[32];const std::vector<u8>*q=nullptr;if(ver){snprintf(s,32,"rec%d_%d%s",r.lib,ver,e);q=get(s);}if(!q){snprintf(s,32,"rec%d%s",r.lib,e);q=get(s);}if(q)v=*q;};part(".png",r.map);part("p.jpg",r.own);part("f.jpg",r.light);part("k.jpg",r.gain);part("m.png",r.open);if(!r.map.empty()&&n)recipes[k]=std::move(r);}}
  auto b=get("sides.bin");if(!b)return;const std::vector<u8> d=*b;for(size_t p=0;p+972<=d.size();p+=972){Strip s;const int lib=d[p],sd=d[p+1]&1,ver=d[p+1]>>1;s.ov=d[p+2];s.m=d[p+3];const u64 k=(u64)rd32(&d[p+4])|(u64)rd32(&d[p+8])<<32;memcpy(s.at,&d[p+12],960);char n[32];snprintf(n,32,"side%02d%c.jpg",lib,sd?'r':'l');auto j=get(n);if(!j)continue;s.jpg=*j;if(ver){snprintf(n,32,"side%02d%c%d.png",lib,sd?'r':'l',ver);if(auto o=get(n))s.over=*o;}strips[{k,sd}]=std::move(s);} }
// Which colour of the place comes nearest to this one? Four at a time; of two that are equally near the first.
#if defined(__SSE2__)||defined(_M_X64)
#include <emmintrin.h>
#endif
struct Nearest{ alignas(16) float c[3][260];int id[260],n=0;Nearest(const std::vector<int>&use,const u8 pal[256][3]){for(int q:use){for(int k=0;k<3;k++)c[k][n]=pal[q][k];id[n++]=q;}while(n&3){for(int k=0;k<3;k++)c[k][n]=c[k][0];id[n]=id[0];n++;}}
  int operator()(const float*t)const{ alignas(16) float d[260];
#if defined(__SSE2__)||defined(_M_X64)
    const __m128 a=_mm_set1_ps(t[0]),b=_mm_set1_ps(t[1]),e=_mm_set1_ps(t[2]),g=_mm_set1_ps(1.6f),h=_mm_set1_ps(.7f);__m128 lo=_mm_set1_ps(1e9f);for(int i=0;i<n;i+=4){const __m128 x=_mm_sub_ps(_mm_load_ps(c[0]+i),a),y=_mm_sub_ps(_mm_load_ps(c[1]+i),b),z=_mm_sub_ps(_mm_load_ps(c[2]+i),e),q=_mm_add_ps(_mm_add_ps(_mm_mul_ps(x,x),_mm_mul_ps(_mm_mul_ps(y,y),g)),_mm_mul_ps(_mm_mul_ps(z,z),h));_mm_store_ps(d+i,q);lo=_mm_min_ps(lo,q);}
    alignas(16) float m[4];_mm_store_ps(m,lo);const float best=std::min(std::min(m[0],m[1]),std::min(m[2],m[3]));for(int i=0;i<n;i++)if(d[i]==best)return id[i];return id[0];
#else
    int v=0;for(int i=0;i<n;i++){const float x=c[0][i]-t[0],y=c[1][i]-t[1],z=c[2][i]-t[2];d[i]=x*x+y*y*1.6f+z*z*.7f;if(d[i]<d[v])v=i;}return id[v];
#endif
  } };
BitmapP paintedScene(const BitmapP&b,u64 key,int /*lib*/,const u8 pal[256][3],int an){ const Strip*S[2]={};auto rc=recipes.find(key);const Recipe*R=rc==recipes.end()?nullptr:&rc->second;for(int s=0;s<2&&!R;s++){if(an&&(s==0)!=(an>0))continue;auto i=strips.find({key,s});if(i==strips.end())return nullptr;S[s]=&i->second;}
  const int l=R?(an<0?0:an>0?214:107):S[0]?S[0]->m:0,r=R?(an<0?214:an>0?0:107):S[1]?S[1]->m:0,W=640+l+r,H=b->h;if(!R&&H!=480)return nullptr;Pic o((size_t)640*H*3),w((size_t)W*H*3,0.f);for(size_t i=0;i<b->px.size();i++)for(int k=0;k<3;k++)o[i*3+k]=pal[b->px[i]][k];for(int y=0;y<H;y++)memcpy(&w[((size_t)y*W+l)*3],&o[(size_t)y*1920],1920*sizeof(float));
  auto out=std::make_shared<Bitmap>();out->type=b->type;out->w=W;out->h=H;out->px.assign((size_t)W*H,0);for(int y=0;y<H;y++)memcpy(&out->px[(size_t)y*W+l],&b->px[(size_t)y*640],640);std::vector<u8> nw((size_t)W*H,0);u64 h=key*31+11;
  for(int s=0;s<2;s++)if(S[s]){const Strip&q=*S[s];int sw=0,sh=0,c;u8*p=stbi_load_from_memory(q.jpg.data(),(int)q.jpg.size(),&sw,&sh,&c,3);if(!p||sw!=q.ov+q.m||sh!=480){if(p)stbi_image_free(p);return nullptr;}for(size_t i=0;i<q.jpg.size();i+=97)h=(h^q.jpg[i])*1099511628211ull;for(u8 v:q.at)h=(h^v)*1099511628211ull;
      if(!q.over.empty()){int ow=0,oh=0;u8*t=stbi_load_from_memory(q.over.data(),(int)q.over.size(),&ow,&oh,&c,4);if(t&&ow==sw&&oh==480)for(size_t i=0;i<(size_t)sw*480;i++)for(int k=0;k<3;k++)p[i*3+k]=(u8)((p[i*3+k]*(255-t[i*4+3])+t[i*4+k]*t[i*4+3]+127)/255);if(t)stbi_image_free(t);for(size_t i=0;i<q.over.size();i+=97)h=(h^q.over[i])*1099511628211ull;}
      for(int y=0;y<480;y++)for(int i=q.at[y]/2;i<sw;i++){float a=std::clamp((i+.5f-q.at[y]*.5f)/(std::max(1,(int)q.at[480+y])*.25f),0.f,1.f);a*=a*(3-2*a);if(a<.02f)continue;const int x=s?W-sw+i:sw-1-i;float*z=&w[((size_t)y*W+x)*3];const u8*t=&p[((size_t)y*sw+i)*3];for(int k=0;k<3;k++)z[k]+=(t[k]-z[k])*a;nw[(size_t)y*W+x]=1;}stbi_image_free(p);}
  if(R){if(R->w!=W||!cook(*R,b,o,w,nw,*out,l))return nullptr;for(auto*f:{&R->map,&R->own,&R->light,&R->gain})for(size_t i=0;i<f->size();i+=97)h=(h^(*f)[i])*1099511628211ull;}
  // Back to the colours of the place. What a dot is off by goes to its neighbours, as in the old pictures.
  int cnt[256]={};for(u8 v:b->px)cnt[v]++;std::vector<int> use;for(int i=1;i<255;i++)if(cnt[i]>3)use.push_back(i);if(use.empty())return nullptr;const Nearest near(use,pal);std::vector<float> er((size_t)(W+2)*3,0),nx;for(int y=0;y<H;y++){nx.assign(er.size(),0.f);const bool back=y&1;float e[3]={};for(int j=0;j<W;j++){const int x=back?W-1-j:j,dx=back?-1:1;const size_t i=(size_t)y*W+x;if(!nw[i]){e[0]=e[1]=e[2]=0;continue;}float t[3];for(int k=0;k<3;k++)t[k]=std::clamp(w[i*3+k]+std::clamp(e[k]*.42f+er[(x+1)*3+k],-26.f,26.f),0.f,255.f);const int v=near(t);out->px[i]=(u8)v;for(int k=0;k<3;k++){e[k]=t[k]-pal[v][k];nx[(x+1)*3+k]+=e[k]*.3f;nx[(x+1-dx)*3+k]+=e[k]*.18f;nx[(x+1+dx)*3+k]+=e[k]*.05f;}}er.swap(nx);}
  out->key=h?h:1;return out; }
// A sheet or a board with its painted sides, 854 columns wide; l: how many of them lie to the left of the old picture. Nothing when it has none.
BitmapP wideSheet(const BitmapP&b,int lib,const u8 pal[256][3],int&l){ l=0;if(!b||b->w!=640||!sheetPage(lib))return nullptr;const u64 k=sceneKey(b->px,b->w,b->h);if(!recipes.count(k))return nullptr;const int an=sceneAnchor(lib);l=an<0?0:an>0?214:107;
  struct Made{BitmapP of;bool in[256]={};u8 pal[256][3];};static std::mutex mx;static std::map<u64,Made> made;std::lock_guard<std::mutex> g(mx);auto&q=made[k];bool same=q.of!=nullptr;for(int i=0;i<256&&same;i++)same=!q.in[i]||!memcmp(q.pal[i],pal[i],3);if(same)return q.of; /* the pages of a scroll change only the colours of its writing */
  memcpy(q.pal,pal,768);for(u8 v:b->px)q.in[v]=true;return q.of=paintedScene(b,k,lib,pal,an); }
// The same with room for m columns on either side of it, as the panels beside a picture are kept.
std::vector<u8> paintedSheet(const BitmapP&b,int lib,const u8 pal[256][3],int m){ int l;const auto q=wideSheet(b,lib,pal,l);if(!q)return {};const int x0=std::min(l,m),x1=std::min(q->w-640-l,m),W=640+2*m;std::vector<u8> o((size_t)W*b->h,0);for(int y=0;y<b->h;y++)memcpy(&o[(size_t)y*W+m-x0],&q->px[(size_t)y*q->w+l-x0],640+x0+x1);return o; }

// Things the game lays on a narrow place are cut off where it used to end. The few that stay there get their other end from themselves: a rock its far slope, a plank its broken tip,
// the backs of two big figures their outline, a folded wing its edge, a cloud of steam its round side; mist thins out. Known by place and size, so that the store of HD pictures finds them ahead of time. dx, dy: how many columns were added on the left and rows on top.
BitmapP edgeMend(const BitmapP&b,int lib,int&dx,int&dy){ dx=dy=0;if(!b)return nullptr;const int w=b->w,h=b->h;const bool shade=lib==52&&w==194&&h==126;/* of the hero as he climbs up */if((b->type&0x7000)==0x2000&&!shade)return nullptr;enum{none,slope,plank,back,smoke,behind,wing,puff,dish,tail,thin,fall,hem}k=none;bool left=false;int add=0,up=0;
  if(lib==9&&w==226&&h==165)k=behind;else if(lib==19&&w==98&&h==117){k=slope;add=40;}else if(lib==28&&w>=190&&w<=345&&h>=284&&h<=306){k=back;left=true;add=66;}else if(lib==31&&w>=130&&w<=215&&h>=190&&h<=218){k=back;add=84;}else if(lib==48&&w==96&&h==160){k=slope;left=true;add=56;}else if(lib==48&&w==640&&h>=385&&h<=400){k=smoke;left=true;add=110;}else if(lib==40&&w==265&&h>=184&&h<=187){k=smoke;add=110;}else if(lib==9&&w>=360&&w<=412&&h>=180&&h<=315&&(h<240||w>402)){k=smoke;add=100;} /* the others end by themselves */
  else if(lib==52&&w>=330&&w<=470&&h>=315){k=wing;add=26;}else if(lib==52&&w==253&&h==385){k=hem;add=11;}else if(lib==12&&((w>=397&&w<=424&&h>=374&&h<=375)||(w>=77&&w<=88&&w!=79&&h>=84&&h<=90))){k=puff;left=true;add=20;}else if(lib==8&&w==471&&h==128){k=dish;left=true;add=70;}else if((lib==23&&w==118&&(h==84||h==99))||(lib==9&&w==98&&h==31)){k=tail;add=26;}else if(lib==42&&w>=371&&w<=372&&h>=74&&h<=94)k=thin;else if(lib==46&&w==117&&h>=112&&h<=126){k=thin;left=true;}
  if(shade){k=fall;left=true;add=14;}if(k==none)return nullptr;
  if(k==puff||k==wing||(k==back&&left)){ // some drawings end a column or two before their frame does
    auto col=[&](int d){int r=0;for(int y=0;y<h;y++){const u8 v=b->px[(size_t)y*w+(left?d:w-1-d)];r+=v&&v!=255;}return r;};int o=0;while(o<3&&col(o)*2<col(o+1))o++;
    if(o){auto t=std::make_shared<Bitmap>();t->type=b->type;t->w=w-o;t->h=h;for(int y=0;y<h;y++){auto i=b->px.begin()+(ptrdiff_t)y*w+(left?o:0);t->px.insert(t->px.end(),i,i+t->w);}auto r=edgeMend(t,lib,dx,dy);if(r&&left)dx-=o;return r;}}
  auto on=[](u8 v){return v&&v!=255;};auto at=[&](int d,int y)->u8{return d<0||d>=w||y<0||y>=h?0:b->px[(size_t)y*w+(left?d:w-1-d)];};/* d: columns inward from the cut */
  int top=h,low=-1,run=0;for(int y=0;y<h;y++)if(on(at(0,y))){top=std::min(top,y);low=y;run++;}if(run<(k==smoke||k==thin||k==fall?1:k==puff||k==tail?4:30)||(lib==28&&(run<150||low<h-24))||(k==wing&&(run<120||low<h-1)))return nullptr;auto rnd=[](int i){u32 v=(u32)i*2654435761u;v^=v>>15;v*=2246822519u;v^=v>>13;return (v&1023)/1023.f;};auto wave=[&](float x,int s){const int i=(int)floorf(x);const float f=x-i;return rnd(i+s)+(rnd(i+1+s)-rnd(i+s))*f*f*(3-2*f);};
  auto n=std::make_shared<Bitmap>();n->type=b->type;n->w=w+add;n->h=h+up;n->px.assign((size_t)n->w*n->h,0);for(int y=0;y<h;y++)memcpy(&n->px[(size_t)(y+up)*n->w+(left?add:0)],&b->px[(size_t)y*w],w);auto put=[&](int d,int y,u8 v){n->px[(size_t)(y+up)*n->w+(left?add-1-d:w+d)]=v;};
  if(k==behind){for(int y=0;y<h;y++){const int c=(int)(2+9*wave(y*.16f,5)+4*wave(y*.5f,90));for(int d=0;d<c;d++)n->px[(size_t)y*w+w-1-d]=0;}return n;} // it lies in the grass and between the stones there
  auto cloud=[&](float X,float Y,int q){const int r=(int)floorf(Y);const float g=Y-r;return wave(X,q+r*57)+(wave(X,q+r*57+57)-wave(X,q+r*57))*g*g*(3-2*g);};
  if(k==thin){const int D=72;for(int d=0;d<D&&d<w;d++){const float f=1.08f*(d+.5f)/D;for(int y=0;y<h;y++)if(f<.06f+.62f*cloud(d/21.f,y/17.f,7)+.28f*cloud(d/7.f,y/6.f,900)+.12f*cloud(d/2.5f,y/2.2f,5000))n->px[(size_t)y*w+(left?d:w-1-d)]=0;}n->fade=4|(left?1:2);return n;} // in HD its edges melt
  if(k==wing){top=low;while(top>0&&on(at(0,top-1)))top--;if(low-top<100)return nullptr;}
  u8 line=0,body=0;if(k==wing){int cnt[256]={};for(int d=1;d<90;d++)for(int y=top;y<h;y++){const u8 v=at(d,y);if(on(v)&&at(d-1,y)!=v&&at(d+1,y)!=v)cnt[v]++;}for(int i=1;i<255;i++)if(cnt[i]>cnt[line])line=(u8)i;}else if(k==back){int cnt[256]={};for(int y=0;y<h;y++)if(on(at(0,y))&&++cnt[at(0,y)]>cnt[body])body=at(0,y);}if(k==back){int cnt[256]={};for(int d=0;d<30;d++)for(int y=0;y<h;y++)if(on(at(d,y))){cnt[at(d,y)]++;break;}for(int i=1;i<255;i++)if(cnt[i]>cnt[line])line=(u8)i;}
  if(k==puff){ // every piece of the cloud that was cut gets a round side, with the darker rim of the drawing
    int all[256]={};u8 m1=0,m2=0;for(int d=0;d<26;d++)for(int y=0;y<std::min(h,110);y++)if(on(at(d,y)))all[at(d,y)]++;for(int i=1;i<255;i++)if(all[i]>all[m1]){m2=m1;m1=(u8)i;}else if(all[i]>all[m2])m2=(u8)i;
    for(int y=0;y<std::min(h,110);y++)for(int d=2;d>=0;d--)if(on(at(d,y))&&at(d,y)!=m1&&at(d,y)!=m2)n->px[(size_t)y*n->w+add+d]=n->px[(size_t)y*n->w+add+d+1]; /* no outline along the cut */
    for(int a=0;a<std::min(h,110);a++){if(!on(at(0,a))||(a&&on(at(0,a-1))))continue;int e=a;while(e+1<std::min(h,110)&&on(at(0,e+1)))e++;const int len=e-a+1;if(len<3)continue;int cnt[256]={};u8 rim=0;for(int y=a;y<=e;y++)if((at(0,y)==m1||at(0,y)==m2)&&++cnt[at(0,y)]>cnt[rim])rim=at(0,y);if(!rim)rim=m2;
      const int D=std::min(add,(int)(len*.55f)+2);for(int d=0;d<D;d++){const float u=(d+.5f)/D,q=sqrtf(1-u*u)*len*(a?.5f:1.f),m=a?(a+e)*.5f:-.5f,b=1.6f*wave(d*.45f+a,11)-.8f;for(int y=std::max(0,(int)ceilf(m-q-b));y<=(int)(m+q+b)&&y<h;y++){const float in=std::min(D-1.f-d,m+q-y);const u8 v=at(d+3,y);put(d,y,in>=4&&(v==m1||v==m2)?v:rim);}}a=e;}
    dx=add;return n;}
  if(k==hem){ // the far wing of the startled dragon: a round edge with the outline of the drawing
    int cnt[256]={};u8 ln=0;for(int d=1;d<90;d++)for(int y=top;y<low;y++){const u8 v=at(d,y);if(on(v)&&at(d-1,y)!=v&&at(d+1,y)!=v)cnt[v]++;}for(int i=1;i<255;i++)if(cnt[i]>cnt[ln])ln=(u8)i;
    int end=top;while(end<low&&on(at(0,end+1)))end++;for(int y=top;y<=end;y++){const float t=(y-top+.5f)/(end-top+1);const int q=(int)(add*powf(sinf(3.14159f*t),.7f)-.3f);for(int d=0;d<=q&&d<add;d++)put(d,y,d>=q-1?ln:at(0,y));if(q<1)n->px[(size_t)(y+up)*n->w+w-1]=ln;}return n;}
  if(k==fall){for(int d=0;d<add;d++)for(int y=0;y<h;y++)put(d,y,at(0,y-(int)lroundf(1.15f*(d+1))));dx=add;return n;}
  if(k==dish){ // the curve of its rim goes on, and under it what lies beside the cut
    auto T=[&](int d){for(int y=0;y<h;y++)if(on(at(d,y)))return (float)y;return (float)h;};const float t0=T(0),t1=(T(28)+T(29)+T(30))/3,t2=(T(58)+T(59)+T(60))/3,s=(-3*t0+4*t1-t2)/-59,c=std::max(.004f,(t0-2*t1+t2)/(2*29.5f*29.5f));for(int d=0;d<add;d++){const float t=t0+s*(d+1)+c*(d+1)*(d+1)*1.6f;const int c0=std::min(d,w-1),o=(int)T(c0);for(int y=std::max(0,(int)lroundf(t));y<h;y++){const int q=y-(int)lroundf(t)+o;put(d,y,at(c0,std::min(q,h-1)));}}
    dx=add;return n;}
  if(k==tail){ // the hull runs out towards the end; only its lower side is seen
    const u8 rim=at(0,low);for(int d=0;d<add;d++){const float t=low-(lib==9?.9f:.62f)*(d+1);for(int y=0;y<=(int)t;y++)put(d,y,y>=(int)t?rim:at(0,std::max(0,std::min(y+(int)(low-t)/2,low-1))));}return n;}
  for(int d=0;d<add;d++){ if(k==wing){const float H=(float)(h-1-top);for(int y=top;y<h;y++){const float t=(y-top+.5f)/std::max(1.f,H),q=add*(1-powf(1-std::min(1.f,t),1.9f));if(d>(int)q)continue;const u8 v=at(0,y);put(d,y,d==(int)q||((int)q>(int)(add*(1-powf(1-std::max(0.f,(y-1-top+.5f)/std::max(1.f,H)),1.9f)))&&d>=(int)q-1)?line:on(v)?v:at(0,std::min(low,y+2)));}}
    else if(k==slope){const float q=left?.58f:.42f,fall=left?d*.4f:-d*.55f;const int sx=(int)((d+.5f)/q);for(int y=0;y<h;y++){u8 v=at(sx,(int)(y-fall));if(!on(v))continue;if(!left){const int j=(int)(5*wave(y*.2f,40));if(d>=j){const u8 t=at(add+8-d,y+(int)((d-add*.5f)*.1f)+17);if(on(t))v=t;}}put(d,y,v);}}
    else if(k==plank){const int st=11,t=st*(1+d/st);for(int y=-up;y<h;y++){const float len=d-(y-top+2.43f*d)*.33f+5*wave(y*.45f,3);if(len>17)continue;const u8 v=at(st-1-d%st,(int)(y+2.43f*t));if(on(v)&&y>=top-2.43f*(d+1)&&y<=low-2.43f*d)put(d,y,v);}}
    else if(k==back){const float u=(d+.5f)/add,tuft=d/9.f,f=tuft-floorf(tuft),H=(float)(h-top);const float fall=H*(1-sqrtf(std::max(0.f,1-u*u)))+(d>5?(6*f-2)*std::min(1.f,(d-5)/12.f):0),next=H*(1-sqrtf(std::max(0.f,1-(u+1.f/add)*(u+1.f/add))));const int Y=top+(int)fall;for(int y=std::max(0,Y);y<h;y++){const int src=std::clamp(top+3+(int)((y-Y)*(H-4)/std::max(1.f,H-fall)),0,h-1);u8 v=at(0,src);if(!on(v))v=at(0,std::min(low,top+3));if(left&&v==line)v=body; /* a line that ends at the cut would be drawn out into a row of dots */put(d,y,y-Y<1+(int)std::max(0.f,next-fall)?line:v);}}
    else {const float f=1.05f-(float)d/add;for(int y=0;y<h;y++){const u8 v=at(d,y);if(on(v)){if(f>.1f+.6f*cloud(d/21.f,y/17.f,7)+.28f*cloud(d/7.f,y/6.f,900)+.12f*cloud(d/2.5f,y/2.2f,5000))put(d,y,v);}}} }
  dx=left?add:0;dy=up;return n; }
