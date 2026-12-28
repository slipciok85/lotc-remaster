// Software mixer: 48 kHz stereo, music/voice/effects/ambience buses, reverb, ducking and limiter.
#pragma once
#include <atomic>
#include "res.h"
#include <mutex>
#include <deque>
typedef std::shared_ptr<std::vector<s16>> Pcm;
// a value that the game writes and the sound thread reads
template<class T>struct Shared{std::atomic<T> v;Shared(T x):v(x){}operator T()const{return v.load(std::memory_order_relaxed);}T operator=(T x){v.store(x,std::memory_order_relaxed);return x;}T operator=(const Shared&o){return *this=(T)o;}};
using SharedF=Shared<float>;using SharedB=Shared<bool>;using SharedI=Shared<int>;
struct Audio{
  bool has(const std::string&n){return smp(n)!=nullptr;}
  SharedF vMaster=.9f,vMusic=.75f,vVoice=1,vSfx=.9f,vAmb=.5f; SharedB enhance=true,extra=true,frozen=false; /* the game is paused: its voices and sounds wait, music and menu go on */ SharedI room=0; SharedF wind=0,drip=0,fire=0,water=0,birds=0,crickets=0,rumble=0,camp=0,rain=0;  // the sound of a place
  SharedF voicePan=0,firePan=0,waterPan=0; SharedB spatial=true;  // -1 left .. 1 right
  size_t sampleCount(){std::lock_guard<std::mutex> l(m);size_t n=bank.size();for(auto&q:loops)n+=!q.empty();return n;} bool probe=false; void probeOn(){if(!dev)start();stop();probe=true;dev=this;} /* tests: no sound card; the mix is made in the time of the game, and what every sound came to in it is printed */ bool start(); void stop(); void sample(const std::string&name,const std::vector<u8>&mp3);  // recordings that take the place of the computed sounds
  void play(Blob b,int id,int ch,float pan=0,float at=0); /* at: seconds already heard */ void stopId(int id); /* music under a film that has none; it keeps to the time of the film */ void under(const std::vector<u8>&d,int id); void underAt(double sec); void underEnd(); SharedB underHold=false,hush=false,wide=true; float hushG=1; /* the tunes of the game are recorded in one channel: they get a room to stand in */ void chanVol(int ch,int v); void stopAll(); void forward(double sec); void ui(int kind);
  void tone(int kind,float vol,float freq=0,float pan=0); void fx(const std::string&name,float vol,float pan,float rate=1); void thunder(float pan,float vol); float mp3(int id,int ch,const std::vector<u8>&data,int kind,bool loop);  // built-in sounds; recordings (returns seconds)
  void videoPush(const std::vector<s16>&s,int rate); void videoClear(); void videoVol(float v){vidVol=v;} bool musicPlaying(); float voiceLevel(); /* how loud the speaker is just now, 0..1; -1: nobody speaks */ void render(float*o,int n);
 private:
  void cleanLater(Pcm p); struct Voice{bool menu=false;float fz=1; /* 0 while the game stands still */ int id=0,ch=0,kind=0;Pcm p;int chn=1;double pos=0,step=1;float g=0,tgt=1,rate=.002f,vol=1;float trim=1;bool dying=false,loop=false;float pan=0,pg=0;long hold=0;double own=0,rest=0;long len=0,at=0;}; std::vector<Voice> v; std::map<const u8*,std::pair<Pcm,int>> cache; struct Rec{Pcm p;int chn=1,rate=44100;}; std::map<const u8*,Rec> recs; std::map<int,Pcm> tones; std::mutex m; float cv[8]={1,1,1,1,1,1,1,1}; std::deque<float> vid; float vidVol=1,duck=1,lim=1; double vfrac=0; std::vector<s16> vtail; float bt=0,bp=0,bf=0,bd=0,bx=0,bn=0,cr[2]={},ab=0,ac=0,arb=0,aca=0,arn=0,rf[2][2]={},mb[3]={},ms=0,mt=0; void place(float*am); void addTone(Pcm p,int id,float vol,float pan,float rate);
  std::map<std::string,Pcm> bank; std::vector<float> loops[9]; size_t lp0[9]={}; Pcm smp(const std::string&n){std::lock_guard<std::mutex> l(m);auto i=bank.find(n);return i==bank.end()?nullptr:i->second;} bool loop(int k,float g,float pan,float*am);
  std::vector<float> rb[2][6]; int ri[2][6]={}; float lp[2][6]={}; u32 rn=1; struct Drop{Pcm p;double at=0;float rate=1,l=0,r=0;} drop[3]; float dwait=.8f; int dlast=-1; float wf[2]={},wl=0,fc=0,wa=0,wb=0,aw=0,ad=0,af=0,ar=0,sh[2][2]={}; int uiK=0; double uiT=9; long t=0; void*dev=nullptr;
};
