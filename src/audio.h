// Software mixer: 48 kHz stereo, music/voice/effects/ambience buses, reverb, ducking and limiter.
#pragma once
#include "res.h"
#include <mutex>
#include <deque>
typedef std::shared_ptr<std::vector<s16>> Pcm;
struct Audio{
  float vMaster=.9f,vMusic=.75f,vVoice=1,vSfx=.9f,vAmb=.5f; bool enhance=true; int room=0; float wind=0,drip=0,fire=0,water=0;
  bool start(); void stop(); void play(Blob b,int id,int ch); void stopId(int id); void chanVol(int ch,int v); void stopAll(); void ui(int kind);
  void tone(int kind,float vol,float freq=0); float mp3(int id,int ch,const std::vector<u8>&data,int kind,bool loop);  // built-in sounds; recordings (returns seconds)
  void videoPush(const std::vector<s16>&s,int rate); void videoClear(); void videoVol(float v){vidVol=v;} bool musicPlaying(); void render(float*o,int n);
 private:
  struct Voice{int id=0,ch=0,kind=0;Pcm p;int chn=1;double pos=0,step=1;float g=0,tgt=1,rate=.002f,vol=1;float trim=1;bool dying=false,loop=false;}; std::vector<Voice> v; std::map<const u8*,std::pair<Pcm,int>> cache; struct Rec{Pcm p;int chn=1,rate=44100;}; std::map<const u8*,Rec> recs; std::map<int,Pcm> tones; std::mutex m; float cv[8]={1,1,1,1,1,1,1,1}; std::deque<float> vid; float vidVol=1,duck=1,lim=1; double vfrac=0;
  std::vector<float> rb[2][6]; int ri[2][6]={}; float lp[2][6]={}; u32 rn=1; float wf[2]={},wl=0,dp=0,de=0,dt=0,fc=0,wa=0,wb=0,aw=0,ad=0,af=0,ar=0,sh[2][2]={}; int uiK=0; double uiT=9; long t=0; void*dev=nullptr;
};
