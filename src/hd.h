// HD pictures: the player's own game pictures, enlarged three times on the player's computer by a small neural network and kept in a cache.
#pragma once
#include "res.h"
#include <mutex>
#include <thread>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <set>
#include <array>
constexpr int HDS=3;
u64 bmpKey(Bitmap&b); int palOf(const Lib&l,std::array<u8,768>&a); /* the colours a place brings with it */ int palFor(const Lib&l,int bg,std::array<u8,768>&a); /* and those of one of its backgrounds */ int bmpCut(Bitmap&b);
struct Hd{
  bool open(const std::string&weights,const std::string&pack); bool nets(const std::string&weights); static bool enlarge(const std::string&weights,const std::vector<u8>&rgb,int w,int h,std::vector<u8>&out,const std::atomic<bool>&stop); void close(); bool ok()const{return ready;} static bool cpuOk();
  std::atomic<int> page{0}; /* the place on stage */ void want(const std::vector<std::shared_ptr<Lib>>&now,const u8 pal[256][3]);                        // libraries on stage, first priority
  void all(const std::string&root,const std::vector<std::string>&files);         // the rest of the game, in the background
  std::string missing(const Lib*l); bool libReady(const Lib*l); void rush(Bitmap&b,const u8 pal[256][3]); /* this one before all others */ float ahead(int n); /* how much of the first n libraries on the list is done, 0 to 1 */ float progress(); float sceneProgress(); float overall(); /* of all that was asked for in the background */
  bool get(Bitmap&b,const u8 pal[256][3],std::vector<u8>&rgba,int&w,int&h);      // RGBA at HDS times the size
  // The big pictures of a place are unpacked ahead of time on another thread, so that a large animation does not stutter when it first plays.
  struct Warm{std::vector<u8> R;int w=0,h=0;u64 pal=0;}; std::map<u64,Warm> warm; std::vector<std::shared_ptr<Lib>> warmLibs; std::array<u8,768> warmPal{}; std::atomic<int> warmGen{0}; std::vector<std::shared_ptr<Lib>> backLibs; void backs(const std::vector<std::shared_ptr<Lib>>&v); /* the backgrounds of the place that is just being opened: unpacked while the screen is still dark */ std::mutex wm; std::condition_variable wcv; void warmer(); bool takeWarm(u64 key,const u8 pal[256][3],std::vector<u8>&R,int&w,int&h);
  void pause(bool p){paused=p;} bool waiting(){std::lock_guard<std::mutex> g(m);return !hi.empty();}
  void show(const std::vector<BitmapP>&v,const u8 pal[256][3]); bool have(Bitmap&b){std::lock_guard<std::mutex> g(m);return idx.count(bmpKey(b))>0;}
  ~Hd(){close();}
 public:
  friend struct HdGpu; struct Net{int n=0,C=0;std::vector<float> w;struct L{int in,out;size_t w,b,a;};std::vector<L> l;}; Net net[2];
  struct Job{u64 key=0;BitmapP b;std::vector<u8> pack;/* its dots while it waits */int pal=0,x0=0,y0=0,x1=0,y1=0,net=0;std::vector<u8> src,out;std::vector<std::array<int,4>> tiles;std::atomic<int> left{0};}; typedef std::shared_ptr<Job> JobP;
  struct Tile{JobP j;int ti=0,net=0,ax=0,ay=0,W=0,H=0,x0=0,y0=0,x1=0,y1=0;std::vector<u8> in;}; bool takeTile(Tile&t); void giveTile(Tile&t,const u8*rgba); std::deque<JobP> ready_; bool pop(std::pair<JobP,int>&t); struct Ent{u64 off;u32 n;int pal;s16 x0,y0,x1,y1;};
  static void packed(Job&j); static void unpacked(Job&j); void work(); void feed(); void sidesAhead(); void run(Net&n,const float*in,int w,int h,std::vector<float>*buf); void tile(Job&j,int t,std::vector<float>*buf); void done(Job&j); void add(const std::shared_ptr<Lib>&l,bool front,bool top=false); JobP make(const BitmapP&b,int pal);
  std::unordered_map<u64,Ent> idx; /* the newest version of each picture, */ std::unordered_map<u64,std::vector<Ent>> alt; /* and those made in the colours of other places */ std::map<std::array<u64,2>,bool> offC; std::mutex om; bool off(const Bitmap&b,u64 k,int was,int now); /* these colours cannot be had by a change of tint */ bool fits(const Bitmap&b,u64 k,int pal,bool&any); int palIndex(const std::array<u8,768>&a); void keepEnt(u64 k,const Ent&e); std::set<std::pair<int,int>> sure; /* a library in the colours of a place: nothing is missing */ static u64 qk(u64 k,int pal){return (k^(u64)(pal+1))*1099511628211ull;} std::vector<std::array<u8,768>> pals; std::string packPath,root; FILE*fw=nullptr,*fr=nullptr; std::mutex m,fm; std::condition_variable cv;
  std::deque<std::pair<JobP,int>> hi,mid,lo; std::set<u64> queued; std::vector<u64> fresh; /* made anew in the right colours: the old texture goes */ std::vector<u64> takeFresh(){std::lock_guard<std::mutex> g(m);std::vector<u64> v;v.swap(fresh);return v;} std::map<int,std::vector<u64>> libKeys,topKeys; std::map<std::string,int> fileId; std::vector<int> nowLibs; std::vector<std::shared_ptr<Lib>> newLibs; std::array<u8,768> nowPal{}; std::map<int,size_t> libFirst; std::vector<std::string> files; std::set<std::string> fed[2]; /* libraries already looked through: only what shows at once, everything */ std::vector<std::thread> th; std::atomic<bool> gpuOnly{false},quit{false},paused{false}; std::atomic<bool> ready{false}; size_t fileAt=0,known=0,finished=0; int refPal=-1; int basePal=-1;
};
int softPatch(Bitmap&b,const u8*pal);
