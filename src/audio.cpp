#include "audio.h"
#define MINIMP3_IMPLEMENTATION
#include "../third_party/minimp3.h"
#include <SDL.h>
#include <cmath>
#include <algorithm>
static float rnd(u32&s){s=s*1664525u+1013904223u;return (float)(s>>8)/8388608.f-1;}
bool Audio::start(){ SDL_AudioSpec w{},h{};w.freq=48000;w.format=AUDIO_F32SYS;w.channels=2;w.samples=1024;w.userdata=this;w.callback=[](void*u,Uint8*s,int n){((Audio*)u)->render((float*)s,n/8);}; static const int L[6]={1687,1931,2293,2647,3191,3701}; for(int c=0;c<2;c++)for(int i=0;i<6;i++)rb[c][i].assign(L[i]+c*37,0);
  SDL_AudioDeviceID d=SDL_OpenAudioDevice(nullptr,0,&w,&h,0); if(!d)return false; dev=(void*)(intptr_t)d;SDL_PauseAudioDevice(d,0);return true; }
void Audio::stop(){if(dev)SDL_CloseAudioDevice((SDL_AudioDeviceID)(intptr_t)dev);dev=nullptr;}
// Old recordings: steady hiss is measured in the quiet parts and taken away band by band, then speech is brought to one level.
static void fft(std::vector<float>&a,std::vector<float>&b,bool inv){int n=(int)a.size();for(int i=1,j=0;i<n;i++){int k=n>>1;for(;j&k;k>>=1)j^=k;j^=k;if(i<j){std::swap(a[i],a[j]);std::swap(b[i],b[j]);}}for(int l=2;l<=n;l<<=1){float an=6.2831853f/l*(inv?1:-1);float wr=cosf(an),wi=sinf(an);for(int i=0;i<n;i+=l){float cr=1,ci=0;for(int k=0;k<l/2;k++){int p=i+k,q=p+l/2;float x=a[q]*cr-b[q]*ci,y=a[q]*ci+b[q]*cr;a[q]=a[p]-x;b[q]=b[p]-y;a[p]+=x;b[p]+=y;float t=cr*wr-ci*wi;ci=cr*wi+ci*wr;cr=t;}}}if(inv)for(int i=0;i<n;i++){a[i]/=n;b[i]/=n;}}
static void cleanSpeech(std::vector<s16>&v){ const int N=512,H=192,B=N/2+1;int n=(int)v.size();if(n<N*4)return;int F=(n-N)/H+1;static std::vector<float> w;if(w.empty()){w.resize(N);for(int i=0;i<N;i++)w[i]=.5f-.5f*cosf(6.2831853f*i/N);}
  std::vector<float> mag((size_t)F*B),re(N),im(N);std::vector<float> R((size_t)F*B),I((size_t)F*B);for(int f=0;f<F;f++){for(int i=0;i<N;i++){re[i]=v[f*H+i]*w[i];im[i]=0;}fft(re,im,false);for(int k=0;k<B;k++){size_t q=(size_t)f*B+k;R[q]=re[k];I[q]=im[k];mag[q]=hypotf(re[k],im[k]);}}
  std::vector<float> noise(B),t(F);for(int k=0;k<B;k++){for(int f=0;f<F;f++)t[f]=mag[(size_t)f*B+k];auto m=t.begin()+F/12;std::nth_element(t.begin(),m,t.end());noise[k]=*m*1.35f;}
  std::vector<float> out(n,0),sum(n,0),g(B,1),sm(B);for(int f=0;f<F;f++){for(int k=0;k<B;k++){float m=mag[(size_t)f*B+k],x=m>1?std::max(.22f,1-noise[k]*1.6f/m):.22f;g[k]=x>g[k]?x*.7f+g[k]*.3f:x*.25f+g[k]*.75f;}for(int k=0;k<B;k++)sm[k]=(g[std::max(0,k-1)]+2*g[k]+g[std::min(B-1,k+1)])*.25f;
    for(int k=0;k<N;k++){int q=k<B?k:N-k;float s=sm[q];re[k]=R[(size_t)f*B+q]*s;im[k]=(k<B?1:-1)*I[(size_t)f*B+q]*s;}fft(re,im,true);for(int i=0;i<N;i++){out[f*H+i]+=re[i]*w[i];sum[f*H+i]+=w[i]*w[i];}}
  double e=0;long c=0;float pk=1;for(int i=0;i<n;i++){float x=sum[i]>.05f?out[i]/sum[i]:v[i];out[i]=x;}for(int i=0;i+2205<=n;i+=2205){double q=0;for(int j=0;j<2205;j++)q+=out[i+j]*(double)out[i+j];q/=2205;if(q>250000){e+=q;c++;}}for(float x:out)pk=std::max(pk,fabsf(x));float gain=c?std::clamp(3400.f/(float)sqrt(e/c),.5f,2.4f):1;gain=std::min(gain,31000/pk);int last=(F-1)*H+N;for(int i=0;i<n;i++)v[i]=(s16)std::clamp(out[i]*gain*(i<last?1:0),-32767.f,32767.f);}
void Audio::play(Blob b,int id,int ch,float pan){ if(!b)return; auto i=cache.find(b.p); if(i==cache.end()){int c;auto p=std::make_shared<std::vector<s16>>(decodeADP(b,c));if(enhance&&c==1&&ch==0&&p->size()>16500&&p->size()<22050*60)cleanSpeech(*p); if(cache.size()>120)cache.clear(); i=cache.insert({b.p,{p,c}}).first;}
  if(ch==3){std::lock_guard<std::mutex> l(m);for(auto&q:v)if(q.ch==ch&&q.id==id&&q.kind==1&&q.dying&&q.g>.02f&&q.pos<q.p->size()/(double)q.chn*.9){q.dying=false;q.hold=0;q.tgt=1;q.rate=.00002f;return;}} // the same tune goes on in the next place
  std::lock_guard<std::mutex> l(m); bool cont=false; for(auto&q:v)if(q.ch==ch&&!q.dying&&ch<90){if(q.id==id&&q.kind==1)cont=true;q.dying=true;q.tgt=0;q.hold=0;q.rate=q.kind==1?(cont?.0004f:.00001f):.004f;}
  Voice q;q.id=id;q.ch=ch;q.p=i->second.first;q.chn=i->second.second;q.step=22050.0/48000;double sec=q.p->size()/(double)q.chn/22050;q.kind=ch==3||(ch==2&&sec>5)?1:(sec>.75&&q.chn==1&&ch==0)?2:3;q.trim=ch==3?2.1f:ch==2&&sec>5?2.5f:q.kind==2?1.25f:1;q.vol=ch>=0&&ch<8?cv[ch]:1;q.g=q.kind==1&&!cont?0:.3f;q.rate=q.kind==1?(cont?.0006f:.00002f):.01f;q.pan=q.pg=pan;v.push_back(q); }
void Audio::stopId(int id){std::lock_guard<std::mutex> l(m);for(auto&q:v)if(q.id==id&&!q.dying){q.dying=true;q.tgt=0;q.rate=q.kind==1?.0000095f:.0015f;if(q.kind==1)q.hold=t+24000;}}
void Audio::chanVol(int c,int x){std::lock_guard<std::mutex> l(m);if(c>=0&&c<8){cv[c]=x>=0?1:std::pow(10.f,std::max(x,-10000)/2000.f);for(auto&q:v)if(q.ch==c)q.vol=cv[c];}}
void Audio::stopAll(){std::lock_guard<std::mutex> l(m);for(auto&q:v){q.dying=true;q.tgt=0;q.rate=.0002f;}vid.clear();}
void Audio::ui(int k){std::lock_guard<std::mutex> l(m);uiK=k;uiT=0;}
bool Audio::musicPlaying(){std::lock_guard<std::mutex> l(m);for(auto&q:v)if(q.kind==1&&!q.dying)return true;return false;}
void Audio::videoClear(){std::lock_guard<std::mutex> l(m);vid.clear();}
void Audio::videoPush(const std::vector<s16>&s,int r){ if(s.empty()||r<1)return; std::lock_guard<std::mutex> l(m); if(r==48000){for(s16 x:s)vid.push_back(x/32768.f);} else {size_t n=s.size()/2;for(double p=vfrac;p<n;p+=r/48000.0){size_t i=(size_t)p,j=std::min(i+1,n-1);float f=(float)(p-i);for(int c=0;c<2;c++)vid.push_back((s[i*2+c]*(1-f)+s[j*2+c]*f)/32768.f);}} while(vid.size()>48000*2*8)vid.pop_front(); }
// Birds, crickets, the deep rumble of lava and the murmur of a camp far away, all computed.
void Audio::place(float*am){ const float W=6.2831853f/48000;ab+=(birds-ab)*.00002f;ac+=(crickets-ac)*.00002f;arb+=(rumble-arb)*.00002f;aca+=(camp-aca)*.00002f;
  if(ab>.001f){bt-=1/48000.f;if(bt<=0){if(bn<=0){bn=2+(int)((rnd(rn)*.5f+.5f)*5);bf=2300+1500*(rnd(rn)*.5f+.5f);bx=rnd(rn)*.8f;bt=.8f+3.6f*(rnd(rn)*.5f+.5f)/std::max(ab,.2f)*.5f;bd=0;}else{bn--;bd=1;bt=.09f+.1f*(rnd(rn)*.5f+.5f);bf*=1+rnd(rn)*.12f;}}if(bd>.001f){float u=1-bd;bp+=W*bf*(1+.25f*sinf(u*9)-.18f*u);bd-=1/48000.f/.085f;float s=sinf(bp)*sinf(3.14159f*std::clamp(u,0.f,1.f))*ab*.055f;am[0]+=s*(1-std::max(0.f,bx)*.8f);am[1]+=s*(1+std::min(0.f,bx)*.8f);}}
  if(ac>.001f){for(int c=0;c<2;c++){float f=c?4350.f:4720.f,r=c?17.f:21.f,tt=(float)fmod(t/48000.0+c*.37,2.6+c*.9);float e=tt<1.5f?std::max(0.f,sinf(6.2831853f*r*tt)):0;cr[c]+=W*f;if(cr[c]>6.2831853f)cr[c]-=6.2831853f;am[c]+=sinf(cr[c])*e*e*ac*.016f;am[1-c]+=sinf(cr[c])*e*e*ac*.005f;}}
  if(arb>.001f){mb[0]+=(rnd(rn)-mb[0])*.006f;mb[1]+=(mb[0]-mb[1])*.01f;float s=mb[1]*arb*2.6f*(.7f+.3f*sinf(t*3.1e-5f));am[0]+=s;am[1]+=s;if(rnd(rn)>.99997f)mt=1;if(mt>.001f){mt*=.9994f;float b=sinf(t*W*(90+60*mt))*mt*mt*arb*.12f;am[0]+=b;am[1]+=b*.8f;}}
  arn+=(rain-arn)*.00002f;if(arn>.001f)for(int c=0;c<2;c++){float x=rnd(rn);rf[c][0]+=(x-rf[c][0])*.45f;rf[c][1]+=(rf[c][0]-rf[c][1])*.06f;float s=(rf[c][0]-rf[c][1])*.05f;if(rnd(rn)>.9994f)s+=rnd(rn)*.12f;am[c]+=s*arn;}
  if(aca>.001f){float x=rnd(rn);ms+=(x-ms)*.05f;mb[2]+=(ms-mb[2])*.018f;float y=(ms-mb[2])*(.35f+.65f*powf(.5f+.5f*sinf(t*W*3.1f+2*sinf(t*W*.7f)),2.f));am[0]+=y*aca*.22f;am[1]+=y*aca*.17f;} }
void Audio::render(float*o,int n){ std::lock_guard<std::mutex> l(m); static const float RT[5]={0,.45f,.68f,.78f,.84f},RW[5]={0,.10f,.18f,.26f,.32f}; float fb=RT[std::clamp(room,0,4)],wet=RW[std::clamp(room,0,4)];
  for(int i=0;i<n;i++,t++){ float mu[2]={},vo[2]={},sx[2]={}; bool talk=false;
    for(auto&q:v){ size_t N=q.p->size()/q.chn,k=(size_t)q.pos;if(q.loop&&N>4&&k+3>=N){q.pos=0;k=0;}if(k+2>=N||N<4){q.dying=true;q.g=0;continue;} if(!q.hold||t>q.hold)q.g+=(q.tgt-q.g>0?1:-1)*std::min(q.rate,fabsf(q.tgt-q.g)); float f=(float)(q.pos-k),s[2]={}; for(int c=0;c<q.chn;c++){auto at=[&](long a){return (float)(*q.p)[(size_t)std::clamp<long>(a,0,(long)N-1)*q.chn+c];};float a=at((long)k-1),b=at(k),d=at(k+1),e=at(k+2);s[c]=(b+.5f*f*(d-a+f*(2*a-5*b+4*d-e+f*(3*(b-d)+e-a))))/32768.f;} if(q.chn==1)s[1]=s[0]; q.pos+=q.step; float g=q.g*q.vol*q.trim; float*d=q.kind==1?mu:q.kind==2?vo:sx;float P=!spatial||q.kind==1?0:q.kind==2?voicePan:q.pan;q.pg+=(P-q.pg)*.0006f;float pl=1-std::max(0.f,q.pg)*.62f,pr=1+std::min(0.f,q.pg)*.62f; d[0]+=s[0]*g*pl;d[1]+=s[1]*g*pr; if(q.kind==2&&q.g>.1f)talk=true; }
    float dk=talk?.5f:1; duck+=(dk-duck)*(dk<duck?.0004f:.00004f); float vd[2]={}; if(vid.size()>=2){vd[0]=vid.front();vid.pop_front();vd[1]=vid.front();vid.pop_front();}
    aw+=(wind-aw)*.00002f;ad+=(drip-ad)*.00002f;af+=(fire-af)*.00002f;ar+=(water-ar)*.00002f; float am[2]={}; if(aw>.001f){wl+=(rnd(rn)*.5f+.5f-wl)*.00001f;float lfo=.45f+.55f*sinf(t*2e-5f)*sinf(t*7.3e-6f+1);for(int c=0;c<2;c++){wf[c]+=(rnd(rn)-wf[c])*(.012f+.02f*fabsf(lfo));am[c]+=wf[c]*aw*(.5f+.5f*lfo)*.9f;}}
    if(ar>.001f){wa+=(rnd(rn)-wa)*.06f;wb+=(wa-wb)*.2f;float s=(wa-wb)*ar*(.6f+.4f*sinf(t*2.1e-5f)),p=spatial?waterPan:0;am[0]+=s*(1-std::max(0.f,p)*.6f);am[1]+=s*(1+std::min(0.f,p)*.6f);} if(af>.001f){if((rn>>9)%2600==0)fc=.6f;fc*=.985f;float s=rnd(rn),p=spatial?firePan:0;am[0]+=s*fc*af*.38f*(1-std::max(0.f,p)*.7f);am[1]+=s*fc*af*.38f*(1+std::min(0.f,p)*.7f);}else rnd(rn);
    place(am);
    if(ad>.001f){if(t%131==0&&rnd(rn)>.985f){de=.5f+.4f*rnd(rn);dt=700+500*rnd(rn);dp=0;}if(de>.001f){dp+=dt*2*(float)M_PI/48000;dt*=1.00006f;de*=.9992f;float s=sinf(dp)*de*ad*.22f;am[0]+=s;am[1]+=s*.7f;}}
    float us=0; if(uiT<.4){float T=(float)uiT;us=uiK==0?sinf(T*2*(float)M_PI*180)*expf(-T*40)*.25f:sinf(T*2*(float)M_PI*(uiK==1?110:82))*expf(-T*12)*.4f+rnd(rn)*expf(-T*70)*.12f;uiT+=1/48000.0;}
    for(int c=0;c<2;c++){ float M=mu[c]*vMusic*duck,D=vo[c]*vVoice*1.15f+sx[c]*vSfx,A=am[c]*vAmb*duck; float x=M+D; if(enhance){sh[c][0]+=(x-sh[c][0])*.35f;x+=(x-sh[c][0])*.45f;} float in=D+A*.4f+M*.12f,w=0; for(int k=0;k<6;k++){auto&B=rb[c][k];int&ix=ri[c][k];float y=B[ix];lp[c][k]+=(y-lp[c][k])*.45f;B[ix]=in+lp[c][k]*fb;if(++ix>=(int)B.size())ix=0;w+=k&1?-y:y;} float s=(x+A+w*wet*.3f+vd[c]*vidVol*vVoice+us*vSfx)*vMaster; o[i*2+c]=s; }
    float pk=std::max(fabsf(o[i*2]),fabsf(o[i*2+1]))*lim; if(pk>.95f)lim*=.95f/pk;else lim+=(1-lim)*.00005f; o[i*2]*=lim;o[i*2+1]*=lim; }
  v.erase(std::remove_if(v.begin(),v.end(),[](const Voice&q){return q.dying&&q.g<=.0005f;}),v.end()); }

float Audio::mp3(int id,int ch,const std::vector<u8>&d,int kind,bool loop){ auto i=recs.find(d.data());if(i==recs.end()){Rec r;auto pcm=std::make_shared<std::vector<s16>>();static mp3dec_t dec;mp3dec_init(&dec);mp3dec_frame_info_t fi{};size_t o=0;s16 b[MINIMP3_MAX_SAMPLES_PER_FRAME];while(o<d.size()){int n=mp3dec_decode_frame(&dec,d.data()+o,(int)std::min<size_t>(d.size()-o,1<<20),b,&fi);if(fi.frame_bytes<=0)break;o+=fi.frame_bytes;if(n>0){r.chn=fi.channels;r.rate=fi.hz;pcm->insert(pcm->end(),b,b+n*fi.channels);}}r.p=pcm;if(recs.size()>24)recs.clear();i=recs.insert({d.data(),r}).first;}
  Rec&r=i->second;if(r.p->size()<16)return 0;float sec=r.p->size()/(float)r.chn/r.rate;if(!dev)return sec;std::lock_guard<std::mutex> l(m);for(auto&q:v)if(q.ch==ch&&!q.dying){q.dying=true;q.tgt=0;q.rate=q.kind==1?.00004f:.004f;}Voice q;q.id=id;q.ch=ch;q.p=r.p;q.chn=r.chn;q.step=r.rate/48000.0;q.kind=kind;q.loop=loop;q.trim=kind==1?.8f:1.05f;q.g=kind==1?0:.6f;q.rate=kind==1?.00002f:.02f;v.push_back(q);return sec; }
// Small built-in sounds, computed once: 1 drum, 3 found something, 4 wood, 5 water, 6 lock, 7 stone, 8 chain, 9 bell, 10 a note on clay or wood.
void Audio::addTone(Pcm p,int id,float vol,float pan,float rate){std::lock_guard<std::mutex> l(m);Voice q;q.id=id;q.ch=95;q.p=p;q.step=22050.0/48000*rate;q.kind=3;q.g=.6f;q.tgt=1;q.trim=vol;q.rate=.02f;q.pan=q.pg=pan;v.push_back(q);}
// Thunder: a dull crack far away and a long roll, computed once.
void Audio::thunder(float pan,float vol){ if(!dev)return;auto&p=tones[900060];if(!p){const int R=22050,n=(int)(R*5.2f);auto q=std::make_shared<std::vector<s16>>(n);u32 s=77;float a=0,b=0,c=0,d=0;for(int j=0;j<n;j++){float t=j/(float)R,w=rnd(s);float cut=.02f+.16f*expf(-t*5);a+=(w-a)*cut;b+=(a-b)*cut;c+=(b-c)*.05f;d+=(b-d)*.002f;float roll=.55f+.45f*sinf(t*5.1f+1.7f*sinf(t*2.3f)),e=std::min(1.f,t*22)*expf(-t*.85f)*std::min(1.f,(5.2f-t)*1.5f);(*q)[j]=(s16)(std::clamp(((b-d)*3.4f*expf(-t*3.2f)+c*5.2f*roll)*e,-1.f,1.f)*30000);}p=q;}
  addTone(p,900060,vol,std::clamp(pan,-.7f,.7f),1); }
// Ground: 0 stone, 1 grass, 2 gravel, 3 wood, 4 snow, 5 ice, 6 water, 7 coins. The game's own step stays; this is what the foot meets.
void Audio::step(int k,float pan,float vol){ if(!dev)return;int key=900000+k;auto i=tones.find(key);if(i==tones.end()){const int R=22050,n=(int)(R*(k==6?.5f:k==7?.55f:.3f));auto p=std::make_shared<std::vector<s16>>(n);u32 s=k*131+9;float a=0,b=0,c=0;for(int j=0;j<n;j++){float t=j/(float)R,w=rnd(s),x=0;switch(k){
      case 0:a+=(w-a)*.5f;x=(w-a)*expf(-t*95)*.5f+a*expf(-t*60)*.4f;break;
      case 1:a+=(w-a)*.35f;b+=(a-b)*.08f;x=(a-b)*sinf(3.14159f*std::min(1.f,t/.22f))*(.6f+.4f*sinf(t*190))*.75f;break;
      case 2:a+=(w-a)*.6f;if((s>>7)%90==0)c=1;c*=.985f;x=(w-a*.6f)*(c*.7f+.12f)*expf(-t*13)*.8f;break;
      case 3:a+=(w-a)*.2f;x=sinf(6.28f*155*t)*expf(-t*32)*.55f+sinf(6.28f*318*t)*expf(-t*46)*.25f+a*expf(-t*70)*.5f;break;
      case 4:a+=(w-a)*.3f;b+=(a-b)*.05f;if((s>>9)%42==0)c=1;c*=.975f;x=(a-b)*(.3f+c)*sinf(3.14159f*std::min(1.f,t/.27f))*.85f;break;
      case 5:a+=(w-a)*.5f;x=(w-a)*expf(-t*110)*.4f+sinf(6.28f*2100*t)*expf(-t*60)*.13f+sinf(6.28f*3370*t)*expf(-t*85)*.08f;break;
      case 6:{float q=.04f+.22f*expf(-t*9);a+=(w-a)*q;b+=(a-b)*q;x=(a-b*.5f)*std::min(1.f,t*50)*expf(-t*6)*1.7f+sinf(6.28f*(260+420*t)*t)*expf(-t*11)*.12f;break;}
      default:for(int q=0;q<6;q++){float d=q*.045f+(q*q%4)*.013f;if(t>=d){float u=t-d;x+=(sinf(6.28f*(3100+q*370)*u)+.6f*sinf(6.28f*(4700+q*510)*u))*expf(-u*(26+q*4))*.12f;}}break;}
      float e=std::min(1.f,j/30.f)*std::min(1.f,(n-j)/400.f);(*p)[j]=(s16)(std::clamp(x*e,-1.f,1.f)*30000);}i=tones.insert({key,p}).first;}
  static u32 q=5;addTone(i->second,970900,vol*(.85f+.15f*rnd(q)),pan,1+.11f*rnd(q)); }
void Audio::tone(int k,float vol,float f,float pan){ if(!dev)return;int key=k*10000+(int)f;auto i=tones.find(key);if(i==tones.end()){const int R=22050;float L=k==1?1.4f:k==9?2.4f:k==3?1.1f:k==10?1.1f:k==8?1.3f:k==5?.9f:.45f;int n=(int)(L*R);auto p=std::make_shared<std::vector<s16>>(n);u32 s=k*77+5;float lp=0,lp2=0;const float P=6.2831853f;for(int j=0;j<n;j++){float t=j/(float)R,x=0,w=rnd(s);switch(k){
      case 1:{float ph=P*(62*t+34*(1-expf(-t*22))/22*1.0f*22/22);x=sinf(ph)*expf(-t*4.2f)*.95f+sinf(P*118*t)*expf(-t*9)*.35f;lp+=(w-lp)*.12f;x+=lp*expf(-t*48)*1.6f;break;}
      case 3:x=(sinf(P*523*t)*expf(-t*5)+(t>.11f?sinf(P*784*(t-.11f))*expf(-(t-.11f)*4.5f):0))*.32f;break;
      case 4:lp+=(w-lp)*.35f;x=lp*expf(-t*60)*1.1f+sinf(P*310*t)*expf(-t*42)*.5f+sinf(P*690*t)*expf(-t*70)*.25f;break;
      case 5:{float c=.05f+.3f*expf(-t*7);lp+=(w-lp)*c;lp2+=(lp-lp2)*c;x=(lp-lp2*.4f)*std::min(1.f,t*40)*expf(-t*5)*1.8f+sinf(P*(300+500*t)*t)*expf(-t*12)*.1f;break;}
      case 6:for(float d:{0.f,.12f,.2f})if(t>=d){float u=t-d;x+=(sinf(P*1450*u)*.3f+w*.4f+sinf(P*420*u)*.5f)*expf(-u*70);}x*=.8f;break;
      case 7:for(float d:{0.f,.07f,.16f,.21f})if(t>=d){float u=t-d;x+=(sinf(P*(760+d*1900)*u)*.45f+w*.18f)*expf(-u*62);}break;
      case 8:for(int q=0;q<9;q++){float d=q*.115f+(q*q%3)*.018f;if(t>=d){float u=t-d;x+=(sinf(P*(1900+q*130)*u)*.2f+sinf(P*(2750+q*90)*u)*.13f+w*.12f)*expf(-u*48);}}lp+=(x-lp)*.5f;x=lp+sinf(P*70*t)*.12f*expf(-t*2);break;
      case 9:for(int q=0;q<5;q++){static const float F[5]={440,882,1190,1770,2390},A[5]={.32f,.2f,.13f,.09f,.05f};x+=sinf(P*F[q]*t)*A[q]*expf(-t*(1.6f+q*1.1f));}break;
      default:x=(sinf(P*f*t)*.6f+sinf(P*f*2.76f*t)*.16f*expf(-t*9)+sinf(P*f*5.4f*t)*.07f*expf(-t*22))*expf(-t*4.4f);lp+=(w-lp)*.3f;x+=lp*expf(-t*90)*.5f;break;}
      float e=std::min(1.f,j/40.f)*std::min(1.f,(n-j)/600.f);(*p)[j]=(s16)(std::clamp(x*e*.8f,-1.f,1.f)*32000);}i=tones.insert({key,p}).first;}
  addTone(i->second,970000+k,vol,pan,1); }
