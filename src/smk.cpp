#include "smk.h"
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <algorithm>
#include <cmath>
#include <complex>
static const u32 NODE=0x80000000u;
bool Smk::rdSmall(Bits&b,Small&t,int dep){ if(dep>40||b.end())return false; if(!b.bit()){t.v.push_back(~(int)b.get(8));return true;} size_t i=t.v.size();t.v.push_back(0); if(!rdSmall(b,t,dep+1))return false; t.v[i]=(int)t.v.size(); return rdSmall(b,t,dep+1); }
int Smk::walk(Bits&b,const Small&t){ if(t.v.empty())return 0; size_t i=0; while(t.v[i]>=0){ i=b.bit()?t.v[i]:i+1; if(i>=t.v.size())return 0; } return ~t.v[i]; }
int Smk::bigRec(Bits&b,Big&t,Small&lo,Small&hi,u32*esc,size_t cap,int dep){ if(dep>500||t.v.size()>=cap||b.end())return -1; if(!b.bit()){u32 v=walk(b,lo);v|=walk(b,hi)<<8;for(int k=0;k<3;k++)if(v==esc[k]){t.last[k]=(int)t.v.size();v=0;break;}t.v.push_back(v);return 1;}
  size_t i=t.v.size();t.v.push_back(0);int r=bigRec(b,t,lo,hi,esc,cap,dep+1);if(r<0)return -1;t.v[i]=NODE|r;int q=bigRec(b,t,lo,hi,esc,cap,dep+1);return q<0?-1:r+1+q; }
bool Smk::rdBig(Bits&b,Big&t,u32 size){ if(!b.bit()){t.v={0,0};t.last[0]=t.last[1]=t.last[2]=1;return true;} Small s[2]; for(int i=0;i<2;i++){if(!b.bit())continue;if(!rdSmall(b,s[i],0))return false;b.bit();} u32 e[3];for(auto&x:e)x=b.get(16); if(bigRec(b,t,s[0],s[1],e,(size+3)/4+16,0)<0)return false; b.bit(); for(int&l:t.last)if(l<0){l=(int)t.v.size();t.v.push_back(0);} return true; }
u32 Smk::code(Bits&b,Big&t){ size_t i=0; while(t.v[i]&NODE){ if(b.bit())i+=t.v[i]&~NODE; i++; if(i>=t.v.size())return 0; } u32 v=t.v[i]; if(v!=t.v[t.last[0]]){t.v[t.last[2]]=t.v[t.last[1]];t.v[t.last[1]]=t.v[t.last[0]];t.v[t.last[0]]=v;} return v; }
bool Smk::open(const std::string&f){ if(!readFile(f,d)||d.size()<104||memcmp(d.data(),"SMK",3))return false; const u8*p=d.data();v4=p[3]=='4';w=rd32(p+4);h=rd32(p+8);frames=rd32(p+12);s32 fr=(s32)rd32(p+16);fps=fr>0?1000.0/fr:fr<0?100000.0/-fr:10;bool ring=rd32(p+20)&1; if(w<1||h<1||w>4096||h>4096||frames<1||frames>100000)return false;
  u32 ts=rd32(p+52),S[4];for(int i=0;i<4;i++)S[i]=rd32(p+56+i*4);for(int i=0;i<7;i++){u32 r=rd32(p+72+i*4);aRate[i]=r&0xffffff;aFlags[i]=r>>24;} int n=frames+ring;size_t o=104; if(o+n*5+ts>d.size())return false; for(int i=0;i<n;i++)sz.push_back(rd32(p+o+i*4)&~3u);o+=n*4;ty.assign(p+o,p+o+n);o+=n; Bits b{p+o,p+o+ts}; if(!rdBig(b,mm,S[0])||!rdBig(b,mc,S[1])||!rdBig(b,fu,S[2])||!rdBig(b,tp,S[3]))return false; pos=o+ts;px.assign((size_t)w*h,0);cur=0;return true; }
bool Smk::next(){ if(cur>=frames||pos+sz[cur]>d.size()){cur=frames;return false;} const u8*p=&d[pos],*e=p+sz[cur];pos+=sz[cur];u8 t=ty[cur++];palChanged=false;audio.clear();audioTrackRate=0;
  if(t&1){ int n=*p*4;if(n>e-p)return true;const u8*q=p+1,*z=p+n;p=z;u8 old[256][3];memcpy(old,pal,768);int i=0;while(i<256&&q<z){u8 c=*q++;if(c&0x80)i+=(c&0x7f)+1;else if(c&0x40){if(q>=z)break;int o=*q++,k=(c&0x3f)+1;while(k--&&i<256&&o<256)memcpy(pal[i++],old[o++],3);}else{if(q+2>z)break;u8 v[3]={c,q[0],q[1]};q+=2;for(int k=0;k<3;k++)pal[i][k]=(u8)((v[k]&63)<<2|(v[k]&63)>>4);i++;}}palChanged=true; }
  for(int k=0;k<7;k++)if(t>>(k+1)&1){if(p+4>e)return true;u32 n=rd32(p);if(n<4||n>(u32)(e-p))return true;if(aRate[k])sound(p+4,n-4,k);p+=n;}
  if(p<e)video(Bits{p,e}); return true; }
void Smk::sound(const u8*p,u32 n,int k){ int f=aFlags[k];bool st=f&0x10,b16=f&0x20;std::vector<s16> o; if(f&0x08)return; if(f&0x04){if(!dct(p,n,k,st,o))return;} else if(f&0x80){ if(n<4)return;u32 un=rd32(p);if(un>(8u<<20))return;Bits b{p+4,p+n};if(!b.bit())return;st=b.bit();b16=b.bit();Small t[4];for(int i=0;i<1<<((int)b16+(int)st);i++){b.bit();if(!rdSmall(b,t[i],0))return;b.bit();} int pr[2]={};
    if(b16){for(int i=st;i>=0;i--){int v=b.get(16);pr[i]=(s16)((v&255)<<8|v>>8);}for(int i=0;i<=(int)st;i++)o.push_back((s16)pr[i]);for(u32 i=st+1;i<un/2;i++){int c=st?i&1:0;int v=walk(b,t[c*2]);v|=walk(b,t[c*2+1])<<8;pr[c]=(s16)(pr[c]+(s16)v);o.push_back((s16)pr[c]);}}
    else{for(int i=st;i>=0;i--)pr[i]=b.get(8);for(int i=0;i<=(int)st;i++)o.push_back((s16)((pr[i]-128)*256));for(u32 i=st+1;i<un;i++){int c=st?i&1:0;pr[c]=(pr[c]+walk(b,t[c]))&255;o.push_back((s16)((pr[c]-128)*256));}} }
  else if(b16)for(u32 i=0;i+1<n;i+=2)o.push_back(rs16(p+i)); else for(u32 i=0;i<n;i++)o.push_back((s16)((p[i]-128)*256));
  if(!st){std::vector<s16> q;for(s16 v:o){q.push_back(v);q.push_back(v);}o.swap(q);} if(audio.empty()){audio.swap(o);audioTrackRate=aRate[k];} else if(aRate[k]==audioTrackRate)for(size_t i=0;i<audio.size()&&i<o.size();i++)audio[i]=(s16)std::clamp(audio[i]+o[i],-32768,32767); }
void Smk::video(Bits b){ for(Big*t:{&mm,&mc,&fu,&tp})for(int l:t->last)t->v[l]=0; int bw=w/4,bh=h/4,n=bw*bh,k=0; auto at=[&](int i){return &px[(size_t)(i/bw*4)*w+i%bw*4];};
  while(k<n&&!b.end()){ u32 t=code(b,tp);int r=(t>>2)&63;r=r<59?r+1:128<<(r-59); switch(t&3){
    case 0:while(r--&&k<n){u32 c=code(b,mc),m=code(b,mm);u8*o=at(k++);for(int y=0;y<4;y++,o+=w)for(int x=0;x<4;x++,m>>=1)o[x]=m&1?c>>8:c&255;}break;
    case 1:{int md=0;if(v4){if(b.bit())md=1;else if(b.bit())md=2;}while(r--&&k<n){u8*o=at(k++);if(md==0)for(int y=0;y<4;y++,o+=w){u32 a=code(b,fu);o[2]=a;o[3]=a>>8;a=code(b,fu);o[0]=a;o[1]=a>>8;}else if(md==1)for(int y=0;y<2;y++,o+=2*w){u32 a=code(b,fu);for(int q=0;q<2;q++){o[q*w]=o[q*w+1]=a;o[q*w+2]=o[q*w+3]=a>>8;}}else for(int y=0;y<2;y++,o+=2*w){u32 a=code(b,fu),c=code(b,fu);for(int q=0;q<2;q++){o[q*w]=c;o[q*w+1]=c>>8;o[q*w+2]=a;o[q*w+3]=a>>8;}}}}break;
    case 2:k+=r;break; case 3:while(r--&&k<n){u8*o=at(k++);for(int y=0;y<4;y++,o+=w)memset(o,t>>8,4);}break; } } }

// Transform-coded audio (DCT variant): critical-band quantisers, run-length coded widths, DCT-III, short overlap.
static void fft(std::vector<std::complex<float>>&a){ size_t n=a.size(); for(size_t i=1,j=0;i<n;i++){size_t b=n>>1;for(;j&b;b>>=1)j^=b;j^=b;if(i<j)std::swap(a[i],a[j]);}
  static std::vector<std::complex<float>> tw; if(tw.size()!=n/2){tw.resize(n/2);for(size_t i=0;i<n/2;i++)tw[i]=std::polar(1.f,(float)(2*M_PI*i/n));}
  for(size_t l=2;l<=n;l<<=1)for(size_t i=0;i<n;i+=l)for(size_t k=0;k<l/2;k++){auto u=a[i+k],v=a[i+k+l/2]*tw[k*(n/l)];a[i+k]=u+v;a[i+k+l/2]=u-v;} }
bool Smk::dct(const u8*p,u32 n,int k,bool st,std::vector<s16>&out){ int sr=aRate[k],bits=sr<22050?9:sr<44100?10:11,N=1<<bits,ov=N/16,ch=st?2:1,half=(sr+1)/2; float root=N/(sqrtf((float)N)*32768.f);
  static const int cf[25]={100,200,300,400,510,630,770,920,1080,1270,1480,1720,2000,2320,2700,3150,3700,4400,5300,6400,7700,9500,12000,15500,24500}; static const int rl[16]={2,3,4,5,6,8,9,10,11,12,13,14,15,16,32,64};
  int nb=1;while(nb<25&&half>cf[nb-1])nb++; std::vector<int> bd(nb+1);bd[0]=2;for(int i=1;i<nb;i++)bd[i]=(int)((long long)cf[i-1]*N/half)&~1;bd[nb]=N; if(n<8)return false; Bits b{p+4,p+n};
  auto fl=[&](){int e=b.get(5);float f=ldexpf((float)b.get(23),e-23);return b.bit()?-f:f;}; std::vector<float> c[2]; std::vector<std::complex<float>> z(2*N);
  while(b.e-b.p>4){ b.get(2); for(int q=0;q<ch;q++){ auto&co=c[q];co.assign(N,0);co[0]=fl()*root;co[1]=fl()*root; std::vector<float> qu(nb);for(auto&v:qu)v=expf(std::min<int>(b.get(8),95)*0.15289164787221953823f)*root; int kk=0;float s=qu[0];int i=2;
      while(i<N){ int j=b.bit()?i+rl[b.get(4)]*8:i+8;j=std::min(j,N);int w=b.get(4); if(!w){i=j;while(kk<nb&&bd[kk]<i)s=qu[kk++];} else while(i<j){if(kk<nb&&bd[kk]==i)s=qu[kk++];u32 v=b.get(w);if(v)co[i]=b.bit()?-s*v:s*v;i++;} }
      for(int m=0;m<N;m++)z[m]=std::polar(co[m],(float)(M_PI*m/(2.0*N)));for(int m=N;m<2*N;m++)z[m]=0;fft(z);for(int m=0;m<N;m++)co[m]=z[m].real(); }
    if(b.b){b.b=0;b.p++;} while((b.p-p)&3)b.p++;
    for(int q=0;q<ch;q++){ if(!dctFirst&&(int)prev[q].size()==ov)for(int i=0;i<ov;i++){float t=(float)(i*ch+q)/(ov*ch);c[q][i]=prev[q][i]*(1-t)+c[q][i]*t;} prev[q].assign(c[q].end()-ov,c[q].end()); } dctFirst=false;
    for(int i=0;i<N-ov;i++)for(int q=0;q<ch;q++)out.push_back((s16)std::clamp((int)lrintf(c[q][i]*32768.f*(1.f/N*2)),-32768,32767)); }
  return true; }
