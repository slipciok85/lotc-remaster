// Comfort of playing, included inside struct App: the next line of a conversation at a click, the whole game from the keyboard, films that a careless
// press does not take away, a brisker pace, a hint for hands that hold no keyboard.

// ---- the next line. While somebody speaks and nothing else can be done, a click goes on to the end of the sentence. The game itself runs on as always,
// only faster than the eye; what would have been heard meanwhile is left out, and what still sounds is joined where it would be by then.
struct Late{int id,ch;u32 at;std::function<void(float)> go;}; std::vector<Late> late; bool hasty=false; int nextTold=0; S lineWas; double lineT=0;
S lineNow(){ S t;if(e)for(auto&s:e->sprites)if(s.textOnly&&spoken(s)&&s.id!=gm(256)&&!hiddenSprite(s)){auto i=e->spriteText.find(s.id);if(i!=e->spriteText.end())for(auto&l:i->second)t+=l.text+" ";}while(!t.empty()&&(u8)t.back()<=32)t.pop_back();return t; }
void lineStep(){ S t=lineNow();if(t!=lineWas){if(!t.empty()&&!e->cursorShown&&nextTold<12)nextTold++;lineWas=std::move(t);lineT=T;static const bool TL=testing&&getenv("TALKLOG");if(TL&&!lineWas.empty())printf("TALK\t%d\t%s\n",e->pageLib(),lineWas.c_str());} }
bool talking(){return e&&state==1&&!plusOn&&stack.empty()&&vids.empty()&&!trip.on&&!mapOn&&!credOn&&ans.empty()&&!e->cursorShown&&e->pageLib()>0&&!lineWas.empty();}
void lateSound(int id,int ch,std::function<void(float)> go){late.erase(std::remove_if(late.begin(),late.end(),[&](const Late&q){return q.ch==ch;}),late.end());late.push_back({id,ch,e->now,std::move(go)});}
bool nextLine(){ if(!talking())return false;if(T-lineT<.3)return true; /* the second half of a double click is no wish */ const S was=lineWas;const int pg=e->pageLib();const u32 from=e->now;late.clear();hasty=true;
  for(int n=0;n<2400;n++){stepOne(.025);if(!e||state!=1||!vids.empty()||!stack.empty()||mapOn||credOn||e->pageLib()!=pg||e->cursorShown||lineNow()!=was)break;}
  hasty=false;nextTold=99;if(!e)return true;const u32 now=e->now;au.forward((now-from)*.001);for(auto&q:late)q.go((now-q.at)*.001f);late.clear();lineStep();if(testing)printf("next line after %u ms on %d: %s\n",now-from,pg,lineWas.c_str());return true; }

// ---- films: one that was never seen to its end is left only by a second press
std::set<int> filmSeen; double filmAsk=-99;
void filmSkip(){ if(vids.empty())return;const int f=vids[0].h;if(!testing&&!filmSeen.count(f)&&T-filmAsk>3){filmAsk=T;au.ui(0);return;}filmAsk=-99;filmSeen.insert(f);skip(); }
void easeDraw(){ const S b=padOn&&!keyOn?(padKind?"Cross":"A"):"";if(!vids.empty()){const bool ask=T-filmAsk<3;const float a=ask?1.f:std::clamp(4.6f-(float)filmT,0.f,1.f);if(a>0){const S t=ask?S("Press again to skip the film"):(b.empty()?S("Esc"):b)+" - skip";g.text(1,28,g.uw()-38,1028,t,mixc(0x000000c0,a),2);g.text(1,28,g.uw()-40,1026,t,mixc(ask?0xffe0a8ff:0xffffff90,a),2);}return;}
  if(nextTold<6&&talking()&&T-lineT>.5){const S t=(b.empty()?S("Click"):b)+" - next line";g.text(1,28,g.uw()-38,1028,t,0x000000a0,2);g.text(1,28,g.uw()-40,1026,t,0xffffff90,2);} }
double filmT=0; // how long the film has been running

// ---- the keyboard walks like the left stick (W A S D or the arrows); E, Q and R are the buttons A, B and X
bool keyOn=false; float kX=0,kY=0;
void keyRead(){ kX=kY=0;if(state!=1||!e||!stack.empty()||!vids.empty()||credOn||mapOn||trip.on||!ans.empty())return;if(plusOn&&(puz.on||pMenu||pTrav||pFilm||!pCard.empty()||!pSay.empty()))return;if(SDL_GetModState()&(KMOD_CTRL|KMOD_ALT|KMOD_GUI))return;const Uint8*k=SDL_GetKeyboardState(nullptr);auto K=[&](int a,int b){return k[a]||k[b]?1.f:0.f;};kX=K(SDL_SCANCODE_D,SDL_SCANCODE_RIGHT)-K(SDL_SCANCODE_A,SDL_SCANCODE_LEFT);kY=K(SDL_SCANCODE_S,SDL_SCANCODE_DOWN)-K(SDL_SCANCODE_W,SDL_SCANCODE_UP);const float l=hypotf(kX,kY);if(l>1)kX/=l,kY/=l; }
bool keyHand(SDL_Keycode k,bool dn){ const int b=k==SDLK_e?SDL_CONTROLLER_BUTTON_A:k==SDLK_q?SDL_CONTROLLER_BUTTON_B:k==SDLK_r?SDL_CONTROLLER_BUTTON_X:-1;if(b<0||!stack.empty()||state!=1||!e)return false;const bool was=padOn;keyOn=true;padBtn(b,dn);padOn=was;keyOn=was;return true; } // with the mouse in the other hand the pointer stays

// ---- a thought of the hero for whoever plays with the mouse or the pad alone
bool hintable()const{return !hard&&e&&(plusOn||ngp||revised);}
void hintNow(){ stack.clear();if(plusOn){showHint();return;}if(ngp)if(auto h=curHint()){say(h->t[0]);return;}if(revised&&playing()&&pSay.empty()&&rvQ.empty())rvTip(true);else say("No hint is needed now"); }

// ---- a saved game is written over only by a second click
int overAt=-1; double overT=-99;
bool overOk(int i){ if(!slots[i].ok||testing||(overAt==i&&T-overT<4)){overAt=-1;return true;}overAt=i;overT=T;au.ui(0);say("Click again to write over this saved game");toastT=4;return false; }

// ---- how briskly he walks: only while he walks and nobody speaks, so that nothing that was timed comes out of step
float pace=1;

// ---- what can be done here, while Space is held: every thing with the sign that the pointer would show on it, every way out with an arrow and, once he has been there, the name
// of the place it leads to. What was looked at already is paler.
S exitTo(int ob,int ex){const int pg=e->pageLib();for(auto&w:WAYS)if(w[0]==pg&&w[1]&&w[2]!=14&&(ex==w[1]||ex==w[2]||ob==w[1])&&rvBeen.count(w[2]))return place(w[2]);return S();}
void signPic(int k,float x,float y,float s,float a,int dir=0){ const u32 c=mixc(0xffffffff,a);if(k==UI_GO&&curOk){const float z=s/.84f,h=z/2;if(dir>=2){float a0=.5f/128,a1=1-.5f/128;if(dir==3)std::swap(a0,a1);g.imageUV(156,x-h,y-h,z,z,.5f/1024,a0,.125f-.5f/1024,a1,c);}else{float u0=.5f/1024,u1=.125f-.5f/1024;if(dir==1)std::swap(u0,u1);g.imageUV(154,x-h,y-h,z,z,u0,5/11.f+.5f/1408,u1,6/11.f-.5f/1408,c);}return;}if(k==UI_GO&&dir==1){g.imageUV(52+k,x-s/2,y-s/2,s,s,1,0,0,1,c);return;}pic(k,x,y,s,a); }
void hotMark(int id,float wx,float wy,float x,float y,std::vector<int>&shown){ int ob,ex;S nm;if(!info(id,ob,ex,nm))return;while(!nm.empty()&&(u8)nm.back()<=32)nm.pop_back();if(std::find(shown.begin(),shown.end(),ob)!=shown.end())return;shown.push_back(ob);if(!artReady)loadArt();const bool way=ex>1&&(ex<100||nm.empty()),old=!way&&seen.count({e->pageLib(),ob})>0;if(way&&nm.empty())nm=exitTo(ob,ex);
  const float b=1+.06f*sinf((float)T*5+id),a=old?.62f:1;x=std::clamp(x,40.f,g.uw()-40);y=std::clamp(y,40.f,1010.f);g.glow(x,y,(old?44:66)*b,mixc(0xffb84aff,old?.35f:.75f));signPic(way?UI_GO:nameIcon(nm),x,y,54*b,a,way?wayDir(wx,wy,true):0);
  if(!nm.empty()){const float w=g.textW(1,26,nm),X=std::clamp(x,w/2+16,g.uw()-w/2-16);g.rect(X-w/2-10,y+30,w+20,34,old?0x0a070b80:0x0a070bB0,10);g.text(1,26,X,y+30,nm,old?0xb8a890ff:0xffe6c0ff,1);} }
