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
void Audio::play(Blob b,int id,int ch){ if(!b)return; auto i=cache.find(b.p); if(i==cache.end()){int c;auto p=std::make_shared<std::vector<s16>>(decodeADP(b,c)); if(cache.size()>120)cache.clear(); i=cache.insert({b.p,{p,c}}).first;} std::lock_guard<std::mutex> l(m); bool cont=false; for(auto&q:v)if(q.ch==ch&&!q.dying&&ch<90){if(q.id==id&&q.kind==1)cont=true;q.dying=true;q.tgt=0;q.rate=q.kind==1?(cont?.0004f:.00006f):.004f;}
  Voice q;q.id=id;q.ch=ch;q.p=i->second.first;q.chn=i->second.second;q.step=22050.0/48000;double sec=q.p->size()/(double)q.chn/22050;q.kind=ch==3||(ch==2&&sec>5)?1:(sec>.75&&q.chn==1&&ch==0)?2:3;q.trim=ch==3?2.1f:ch==2&&sec>5?2.5f:q.kind==2?1.25f:1;q.vol=ch>=0&&ch<8?cv[ch]:1;q.g=q.kind==1&&!cont?0:.3f;q.rate=q.kind==1?(cont?.0006f:.00008f):.01f;v.push_back(q); }
void Audio::stopId(int id){std::lock_guard<std::mutex> l(m);for(auto&q:v)if(q.id==id&&!q.dying){q.dying=true;q.tgt=0;q.rate=q.kind==1?.00004f:.0015f;}}
void Audio::chanVol(int c,int x){std::lock_guard<std::mutex> l(m);if(c>=0&&c<8){cv[c]=x>=0?1:std::pow(10.f,std::max(x,-10000)/2000.f);for(auto&q:v)if(q.ch==c)q.vol=cv[c];}}
void Audio::stopAll(){std::lock_guard<std::mutex> l(m);for(auto&q:v){q.dying=true;q.tgt=0;q.rate=.0002f;}vid.clear();}
void Audio::ui(int k){std::lock_guard<std::mutex> l(m);uiK=k;uiT=0;}
bool Audio::musicPlaying(){std::lock_guard<std::mutex> l(m);for(auto&q:v)if(q.kind==1&&!q.dying)return true;return false;}
void Audio::videoClear(){std::lock_guard<std::mutex> l(m);vid.clear();}
void Audio::videoPush(const std::vector<s16>&s,int r){ if(s.empty()||r<1)return; std::lock_guard<std::mutex> l(m); if(r==48000){for(s16 x:s)vid.push_back(x/32768.f);} else {size_t n=s.size()/2;for(double p=vfrac;p<n;p+=r/48000.0){size_t i=(size_t)p,j=std::min(i+1,n-1);float f=(float)(p-i);for(int c=0;c<2;c++)vid.push_back((s[i*2+c]*(1-f)+s[j*2+c]*f)/32768.f);}} while(vid.size()>48000*2*8)vid.pop_front(); }
void Audio::render(float*o,int n){ std::lock_guard<std::mutex> l(m); static const float RT[5]={0,.45f,.68f,.78f,.84f},RW[5]={0,.10f,.18f,.26f,.32f}; float fb=RT[std::clamp(room,0,4)],wet=RW[std::clamp(room,0,4)];
  for(int i=0;i<n;i++,t++){ float mu[2]={},vo[2]={},sx[2]={}; bool talk=false;
    for(auto&q:v){ size_t N=q.p->size()/q.chn,k=(size_t)q.pos;if(q.loop&&N>4&&k+3>=N){q.pos=0;k=0;}if(k+2>=N||N<4){q.dying=true;q.g=0;continue;} q.g+=(q.tgt-q.g>0?1:-1)*std::min(q.rate,fabsf(q.tgt-q.g)); float f=(float)(q.pos-k),s[2]={}; for(int c=0;c<q.chn;c++){auto at=[&](long a){return (float)(*q.p)[(size_t)std::clamp<long>(a,0,(long)N-1)*q.chn+c];};float a=at((long)k-1),b=at(k),d=at(k+1),e=at(k+2);s[c]=(b+.5f*f*(d-a+f*(2*a-5*b+4*d-e+f*(3*(b-d)+e-a))))/32768.f;} if(q.chn==1)s[1]=s[0]; q.pos+=q.step; float g=q.g*q.vol*q.trim; float*d=q.kind==1?mu:q.kind==2?vo:sx; d[0]+=s[0]*g;d[1]+=s[1]*g; if(q.kind==2&&q.g>.1f)talk=true; }
    float dk=talk?.5f:1; duck+=(dk-duck)*(dk<duck?.0004f:.00004f); float vd[2]={}; if(vid.size()>=2){vd[0]=vid.front();vid.pop_front();vd[1]=vid.front();vid.pop_front();}
    aw+=(wind-aw)*.00002f;ad+=(drip-ad)*.00002f;af+=(fire-af)*.00002f;ar+=(water-ar)*.00002f; float am[2]={}; if(aw>.001f){wl+=(rnd(rn)*.5f+.5f-wl)*.00001f;float lfo=.45f+.55f*sinf(t*2e-5f)*sinf(t*7.3e-6f+1);for(int c=0;c<2;c++){wf[c]+=(rnd(rn)-wf[c])*(.012f+.02f*fabsf(lfo));am[c]+=wf[c]*aw*(.5f+.5f*lfo)*.9f;}}
    if(ar>.001f){wa+=(rnd(rn)-wa)*.06f;wb+=(wa-wb)*.2f;float s=(wa-wb)*ar*(.6f+.4f*sinf(t*2.1e-5f));am[0]+=s;am[1]+=s*.8f;} if(af>.001f){if((rn>>9)%2600==0)fc=.6f;fc*=.985f;float s=rnd(rn);am[0]+=s*fc*af*.4f;am[1]+=s*fc*af*.3f;}else rnd(rn);
    if(ad>.001f){if(t%131==0&&rnd(rn)>.985f){de=.5f+.4f*rnd(rn);dt=700+500*rnd(rn);dp=0;}if(de>.001f){dp+=dt*2*(float)M_PI/48000;dt*=1.00006f;de*=.9992f;float s=sinf(dp)*de*ad*.22f;am[0]+=s;am[1]+=s*.7f;}}
    float us=0; if(uiT<.4){float T=(float)uiT;us=uiK==0?sinf(T*2*(float)M_PI*180)*expf(-T*40)*.25f:sinf(T*2*(float)M_PI*(uiK==1?110:82))*expf(-T*12)*.4f+rnd(rn)*expf(-T*70)*.12f;uiT+=1/48000.0;}
    for(int c=0;c<2;c++){ float M=mu[c]*vMusic*duck,D=vo[c]*vVoice*1.15f+sx[c]*vSfx,A=am[c]*vAmb*duck; float x=M+D; if(enhance){sh[c][0]+=(x-sh[c][0])*.35f;x+=(x-sh[c][0])*.45f;} float in=D+A*.4f+M*.12f,w=0; for(int k=0;k<6;k++){auto&B=rb[c][k];int&ix=ri[c][k];float y=B[ix];lp[c][k]+=(y-lp[c][k])*.45f;B[ix]=in+lp[c][k]*fb;if(++ix>=(int)B.size())ix=0;w+=k&1?-y:y;} float s=(x+A+w*wet*.3f+vd[c]*vidVol*vVoice+us*vSfx)*vMaster; o[i*2+c]=s; }
    float pk=std::max(fabsf(o[i*2]),fabsf(o[i*2+1]))*lim; if(pk>.95f)lim*=.95f/pk;else lim+=(1-lim)*.00005f; o[i*2]*=lim;o[i*2+1]*=lim; }
  v.erase(std::remove_if(v.begin(),v.end(),[](const Voice&q){return q.dying&&q.g<=.0005f;}),v.end()); }

float Audio::mp3(int id,int ch,const std::vector<u8>&d,int kind,bool loop){ auto i=recs.find(d.data());if(i==recs.end()){Rec r;auto pcm=std::make_shared<std::vector<s16>>();static mp3dec_t dec;mp3dec_init(&dec);mp3dec_frame_info_t fi{};size_t o=0;s16 b[MINIMP3_MAX_SAMPLES_PER_FRAME];while(o<d.size()){int n=mp3dec_decode_frame(&dec,d.data()+o,(int)std::min<size_t>(d.size()-o,1<<20),b,&fi);if(fi.frame_bytes<=0)break;o+=fi.frame_bytes;if(n>0){r.chn=fi.channels;r.rate=fi.hz;pcm->insert(pcm->end(),b,b+n*fi.channels);}}r.p=pcm;if(recs.size()>24)recs.clear();i=recs.insert({d.data(),r}).first;}
  Rec&r=i->second;if(r.p->size()<16)return 0;float sec=r.p->size()/(float)r.chn/r.rate;if(!dev)return sec;std::lock_guard<std::mutex> l(m);for(auto&q:v)if(q.ch==ch&&!q.dying){q.dying=true;q.tgt=0;q.rate=q.kind==1?.00004f:.004f;}Voice q;q.id=id;q.ch=ch;q.p=r.p;q.chn=r.chn;q.step=r.rate/48000.0;q.kind=kind;q.loop=loop;q.trim=kind==1?.8f:1.05f;q.g=kind==1?0:.6f;q.rate=kind==1?.00002f:.02f;v.push_back(q);return sec; }
// Small built-in sounds, computed once: 1 drum, 3 found something, 4 wood, 5 water, 6 lock, 7 stone, 8 chain, 9 bell, 10 a note on clay or wood.
void Audio::tone(int k,float vol,float f){ if(!dev)return;int key=k*10000+(int)f;auto i=tones.find(key);if(i==tones.end()){const int R=22050;float L=k==1?1.4f:k==9?2.4f:k==3?1.1f:k==10?1.1f:k==8?1.3f:k==5?.9f:.45f;int n=(int)(L*R);auto p=std::make_shared<std::vector<s16>>(n);u32 s=k*77+5;float lp=0,lp2=0;const float P=6.2831853f;for(int j=0;j<n;j++){float t=j/(float)R,x=0,w=rnd(s);switch(k){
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
  std::lock_guard<std::mutex> l(m);Voice q;q.id=970000+k;q.ch=95;q.p=i->second;q.step=22050.0/48000;q.kind=3;q.g=.6f;q.tgt=1;q.trim=vol;q.rate=.02f;v.push_back(q); }
