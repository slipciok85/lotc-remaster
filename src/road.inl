// The people met on the road move: a small film made of single poses, twelve in a second, there and back again, so that
// it can be played without end. Its first pose is the painted picture itself. Whoever speaks goes back to that pose first
// and then opens and closes the mouth with the sound of the voice.
struct RoadCue{int at;const char*fx;float vol;}; struct RoadWho{int n;float pan;float wind,water,fire,drip,birds,night;int room,mx,my; /* where the open mouth is painted */ std::vector<RoadCue> cue;};
static const RoadWho*roadWho(const S&id){ static const std::map<S,RoadWho> M={
  {"pedlar",{80,.3f,.5f,0,0,0,0,0,0,912,288,{{8,"pots",.55f},{32,"pots",.4f},{58,"pots",.5f}}}}, {"singer",{72,.35f,.3f,.15f,0,0,.35f,0,0,0,0,{{0,"crows",.4f}}}},
  {"soldier",{77,.6f,.5f,0,0,.25f,0,0,0,960,176,{{3,"shiver",.9f},{42,"shiver",.7f}}}}, {"child",{75,.4f,.6f,0,0,0,0,0,0,688,192,{{2,"hooves",.9f},{12,"goat",.22f},{44,"hooves",.8f}}}},
  {"priest",{66,.4f,.2f,0,0,.35f,0,0,2,896,304,{{4,"broom",.8f},{14,"broom",.55f},{24,"broom",.8f},{35,"broom",.55f},{45,"broom",.7f},{54,"broom",.55f}}}},
  {"widow",{78,.6f,.6f,.25f,0,0,0,0,0,1008,144,{{6,"lamp",.4f},{50,"lamp",.3f}}}}, {"ogre",{82,.35f,.9f,0,0,0,0,0,0,736,144,{{2,"giant",.42f},{46,"giant",.36f}}}},
  {"hunter",{42,.4f,.15f,0,.6f,0,0,.6f,0,912,160,{{1,"tea",.6f}}}}, {"digger",{29,.4f,.2f,.15f,0,.3f,0,.6f,0,864,128,{{5,"spade",.6f}}}},
  {"twin",{74,.2f,.4f,.9f,0,0,0,0,0,0,0,{{6,"boat",.55f},{10,"heave",.3f},{24,"boat",.5f},{42,"boat",.5f},{46,"heave",.25f},{58,"boat",.45f}}}}};auto i=M.find(id);return i==M.end()?nullptr:&i->second; }
struct RoadFilm{plm_t*v=nullptr;const RoadWho*w=nullptr;S id;int i=0,loops=0,shown=-1;float t=0,rest=.3f,mt=0;bool own=false,mouth=false,open=false,tune=false;std::vector<u8> px,talk;} rf;
void roadClose(){if(rf.v)plm_destroy(rf.v);rf=RoadFilm();}
void roadTune(){if(rf.tune)return;rf.tune=true;if(auto d=pGet("r_"+pRoadId+".mp3"))au.mp3(990010,3,*d,1,true);else plusMusic();}
void roadOpen(){ roadClose();rf.id=pRoadId;rf.w=roadWho(pRoadId);rf.own=pGet("road_"+pRoadId+".jpg")!=nullptr;if(rf.w&&rf.own){auto&P=art("road_"+pRoadId);auto&t=art("road_"+pRoadId+"_t");if(t.ok&&P.w==1280&&P.h==720&&rf.w->mx+t.w<=1280&&rf.w->my+t.h<=720){rf.mouth=true;rf.talk=P.px;for(int y=0;y<t.h;y++)memcpy(&rf.talk[((size_t)(rf.w->my+y)*1280+rf.w->mx)*4],&t.px[(size_t)y*t.w*4],(size_t)t.w*4);}}auto d=pGet("road_"+pRoadId+".mpg");
  if(d&&rf.w){rf.v=plm_create_with_memory((u8*)d->data(),d->size(),0);if(rf.v&&(!plm_has_headers(rf.v)||plm_get_width(rf.v)!=1280||plm_get_height(rf.v)!=720)){plm_destroy(rf.v);rf.v=nullptr;}if(rf.v){plm_set_audio_enabled(rf.v,0);plm_set_loop(rf.v,1);plm_decode_video(rf.v);rf.px.assign(1280*720*4,255);}}
  if(pRoadId!="singer")roadTune(); /* he has a song of his own first */ }
void roadPose(bool show){ if(!rf.v)return;plm_frame_t*q=plm_decode_video(rf.v);if(!q){q=plm_decode_video(rf.v);rf.i=-1;}if(!q){plm_destroy(rf.v);rf.v=nullptr;rf.i=0;return;}
  if(++rf.i>=rf.w->n)rf.i=0;if(!rf.i){rf.loops++;rf.t=0;rf.rest=.35f+1.3f*nRnd();}if(show){if(rf.i)plm_frame_to_rgba(q,rf.px.data(),1280*4);float k=std::max(.4f,1-.2f*rf.loops)*(pSay.empty()?1.f:.6f);for(auto&c:rf.w->cue)if(c.at==rf.i&&!(rf.id=="singer"&&rf.loops%3))au.fx(S("road_")+c.fx,c.vol*k,rf.w->pan);} }
void roadStep(float dt){ if(!rf.w)return;bool own=!pSay.empty()&&pWho==pRoadId;if(own&&!rf.tune&&pSay.compare(0,4,"Oh, "))roadTune();bool tk=own&&rf.mouth&&pSayT<pSayL-.3f;
  if(tk&&!rf.i){float lv=au.voiceLevel();if(lv<0)lv=.34f+.34f*sinf(pSayT*17+sinf(pSayT*5.3f)*2);rf.mt+=dt;if(rf.mt>1/12.f){rf.mt=0;rf.open=lv>(rf.open?.2f:.27f);}}else rf.open=false;
  if(!rf.v)return;if(!rf.i){if(tk)return;if(rf.mouth&&(rf.rest-=dt)>0)return;roadPose(true);rf.t=0;return;}
  if(tk&&rf.w->n-rf.i>rf.i){int k=rf.w->n-rf.i;for(int j=0;j<4&&rf.v&&rf.i&&rf.i<k;j++)roadPose(rf.i+1==k);return;} /* the same pose on the way back */
  rf.t+=dt;const float per=tk?1/30.f:1/12.f;for(int j=0;j<2&&rf.t>=per&&rf.v;j++){rf.t-=per;roadPose(true);if(!rf.i)break;}if(rf.t>per)rf.t=0; }
void roadAmb(){auto w=rf.w;if(!w)return;au.wind=w->wind;au.water=w->water;au.fire=w->fire;au.drip=w->drip;au.room=w->room;au.birds=w->birds;au.crickets=w->night;au.rumble=au.camp=0;au.waterPan=0;au.firePan=.25f;}
