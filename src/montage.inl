// The opening as one film made of two, included inside struct App. The player's files hold two openings: the finished one, and an
// earlier one made from the first screenplay. The finished one tells the story; at the moment when the door of the cell opens, what
// the other one has and it has not comes in as a memory: the camps, the stones, the arena. Nothing is stored: both films are read
// from the player's files while they run and cut here. Numbers are frames, 12 a second in the finished film and 8 in the early one.
struct Shot{int film,a,b;bool in,out;}; static constexpr Shot SHOTS[]={{1,0,1237,false,true},{51,629,756,true,true},{51,921,1470,true,true},{51,1608,2141,true,true},{1,1238,1<<30,true,false}};
struct Reel{std::shared_ptr<Smk> s;std::vector<s16> keep;double from=0;}; // keep: sound that came ahead of its picture, beginning at this second
struct Montage{Reel r[2];int n=0;bool wait=false,newPal=false; /* the other film has colours of its own: they are set with the first picture of a shot */
  // The early film gets pictures between its drawings, so that the memory moves at the pace of the rest: 12 a second.
  std::future<bool> job;std::vector<u8> a,b,mid,last;bool midOk=false,lastOk=false;int at=-1,made=0,asked=0;
  ~Montage(){if(job.valid())job.wait();if(getenv("MONLOG"))printf("in-between pictures: %d of %d\n",made,asked);}
  void settle(){if(job.valid()){midOk=job.get();made+=midOk;asked++;}}
  void drawn(const Interp&p,int cur,bool fresh){settle();if(fresh){lastOk=midOk=false;at=-1;return;}last.swap(mid);lastOk=midOk;midOk=false;at=cur-2;if(p.have<2)return;a=p.a;b=p.b;const float t=at&1?1/3.f:2/3.f;job=std::async(std::launch::async,[this,t]{return Tween::make(a.data(),b.data(),t,mid);});}
  // The picture to be shown at t (0 to 1) after the drawing, or null for the drawing itself.
  const u8*picture(float t){const float p=at&1?1/3.f:2/3.f;if(at<0)return nullptr;if(t>=p-.02f){settle();return midOk?mid.data():nullptr;}return at&1&&lastOk?last.data():nullptr;}
}; std::unique_ptr<Montage> mon; float monDark=0;
bool montage(const S&first,const S&early){ auto m=std::make_unique<Montage>();for(int i=0;i<2;i++){m->r[i].s=std::make_shared<Smk>();if(!m->r[i].s->open(i?early:first))return false;}if(m->r[0].s->frames<1300||m->r[1].s->frames<2141||m->r[0].s->fps<11||m->r[1].s->fps>9)return false;mon=std::move(m);monDark=0;return true; }
Reel&reel(int k){return mon->r[SHOTS[k].film==51];}
void reelNext(Reel&r){ r.s->next();r.keep.insert(r.keep.end(),r.s->audio.begin(),r.s->audio.end()); }
// The sound of the running shot up to its end, as far as it has been read; what lies before the shot is dropped.
std::vector<s16> reelSound(){ Reel&r=reel(mon->n);const Shot&q=SHOTS[mon->n];const int R=r.s->audioTrackRate;std::vector<s16> o;if(R<1||r.keep.empty())return o;const double a=q.a/r.s->fps,b=q.b/r.s->fps;size_t n=r.keep.size()/2,k0=(size_t)std::clamp((a-r.from)*R,0.,(double)n),k1=(size_t)std::clamp((b-r.from)*R,0.,(double)n);
  if(k1>k0){o.assign(r.keep.begin()+k0*2,r.keep.begin()+k1*2);const double t0=r.from+k0/(double)R;for(size_t i=0;i<k1-k0;i++){const double t=t0+i/(double)R;double g=1;if(q.in)g=std::min(g,(t-a)/.12);if(q.out)g=std::min(g,(b-t)/.35);if(g<1)for(int c=0;c<2;c++)o[i*2+c]=(s16)(o[i*2+c]*std::max(0.,g));}}
  r.keep.erase(r.keep.begin(),r.keep.begin()+std::max(k0,k1)*2);r.from+=std::max(k0,k1)/(double)R;return o; }
// Called before every picture. False: not yet, the next shot is being looked up and the screen stays dark. The film that does not run is read on meanwhile.
bool montageStep(Vid&v,bool&end){ end=false;Montage&m=*mon;const Shot&q=SHOTS[m.n];Reel&r=reel(m.n);
  if(r.s->cur>=std::min(q.b,r.s->frames)){if(m.n+1>=(int)std::size(SHOTS)){end=true;return true;}const int was=SHOTS[m.n].film;m.n++;m.wait=true;if(SHOTS[m.n].film!=was){filmOpen(SHOTS[m.n].film,reel(m.n).s->fps);}}
  Reel&w=reel(m.n);const int a=SHOTS[m.n].a;if(m.wait){for(int k=0;k<14&&w.s->cur<a;k++)reelNext(w);if(w.s->cur<a){monDark=1;return false;}m.wait=false;m.drawn(ip,0,true);v.held.clear();m.newPal=true;ip.reset();if(testing)printf("montage shot %d film %d frame %d\n",m.n,SHOTS[m.n].film,w.s->cur);}
  return true; }
void montageAhead(){ if(!mon)return;for(int k=mon->n+1;k<(int)std::size(SHOTS);k++)if(SHOTS[k].film!=SHOTS[mon->n].film){Reel&r=reel(k);if(r.s->cur<SHOTS[k].a)reelNext(r);
  if(r.s->audioTrackRate>0){const size_t n=r.keep.size()/2;const double lead=SHOTS[k].a/r.s->fps-r.from;const size_t c=(size_t)std::clamp(lead*r.s->audioTrackRate,0.,(double)n);r.keep.erase(r.keep.begin(),r.keep.begin()+c*2);r.from+=c/(double)r.s->audioTrackRate;}break;} }
void montageDark(double into){ if(!mon)return;const Shot&q=SHOTS[mon->n];Reel&r=reel(mon->n);if(mon->wait){monDark=1;return;}const double t=r.s->cur/r.s->fps+into;float d=0;if(q.in)d=std::max(d,1-(float)((t-q.a/r.s->fps)/.7));if(q.out)d=std::max(d,1-(float)((q.b/r.s->fps-t)/.6));monDark=std::clamp(d,0.f,1.f); }
