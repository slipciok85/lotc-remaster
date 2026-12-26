// The blasts in the cave of the ogres. The game has them as small filmed clouds, white spots without anything in them. In HD a painted explosion takes their place:
// 69 drawings (assets/plus/boom_NN.jpg, colours on the left, coverage on the right), three for each moment of the game, on the same ground and in the same time.
struct Boom{int t=-1,scorch=0,sx=0,sy=0;bool keep=false;}; double boomT=0; int boomId=0;
Boom boomOf(const Sprite&s){ Boom b;if(!hdOn||plusOn||e->pageLib()!=17||!s.bmp)return b;const int i=s.id&0xffff,o=(int)(s.owner&0xffff);
  if(o&&i>=3744&&i<=3779)b={i-3744,3779,263,245,i==3744};else if(o&&i>=3806&&i<=3842)b={i-3806,3841,263,245,i==3806};else if(o&&i>=3958&&i<=3991)b={i-3958,4009,241,238,i<3964};/* the ogre himself is in the first ones */
  if(b.t>=0&&!pGet("boom_00.jpg"))b.t=-1;return b; }
// The mark that stays on the ground, instead of the drawing with the old cloud.
bool boomGround(const Sprite&s,const Boom&b,Sprite&q){ auto m=e->bitmap(b.scorch);if(!m)return false;q=s;q.id=b.scorch;q.bmp=m;q.x=b.sx;q.y=b.sy;q.w=m->w;q.h=m->h;return true; }
void boomOp(const Sprite&s,const Boom&b){ if(s.id!=boomId){boomId=s.id;boomT=T;}const int k=b.t*3+std::clamp((int)((T-boomT)*24),0,2);char n[24];snprintf(n,24,"boom_%02d.jpg",k);const u64 key=0xb0030000ull+(u64)k;
  if(!g.hasTex(key)){auto d=pGet(n);int w,h,c;u8*p=d?stbi_load_from_memory(d->data(),(int)d->size(),&w,&h,&c,3):nullptr;if(!p)return;const int W=w/2;std::vector<u8> R((size_t)W*h*4);for(int y=0;y<h;y++)for(int x=0;x<W;x++){const u8*q=p+((size_t)y*w+x)*3;u8*r=&R[((size_t)y*W+x)*4];r[0]=q[0];r[1]=q[1];r[2]=q[2];r[3]=q[W*3+1];if(r[3]<6)r[3]=0;}stbi_image_free(p);g.putTex(key,W,h,R.data());}
  // the first moments need more of it than one cloud: a second one looks out behind it
  auto put=[&](float x,float y,float S){fr.ops.push_back({key,x-S/2-fr.left,y-S*456/512-e->scrollY,S,S,0,160/255.f});};if(b.t>=1&&b.t<=6)b.t<2?put(283,226,170):put(266,212,186);if(b.t>=1&&b.t<=6)put(330,238,160);put(302,258,240); }
