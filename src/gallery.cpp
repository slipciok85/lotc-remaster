// Every background as it is seen on a 16:9 screen, written as pictures beside a page that shows them all. The places of the campaign are read from the player's own copy of
// the game and stay on his computer; those that are only 640 columns wide are saved a second time as they are in the game, so that old and new can be compared.
#include "gallery.h"
#include "hd.h"
#include "scenes.h"
#include "widen.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <sstream>
#include "../third_party/stb_image_write.h"
extern "C" unsigned char*stbi_zlib_compress(unsigned char*data,int n,int*outN,int quality); // made in main.cpp, but not named by the header
namespace fs=std::filesystem; typedef std::string S; typedef const u8(*Pal)[3];
namespace {
constexpr int VIEW=854; // columns of a 16:9 screen, 480 rows high
struct Rgb{int w=0,h=0;std::vector<u8> p;};
void append(void*to,void*d,int n){auto&v=*(std::vector<u8>*)to;v.insert(v.end(),(u8*)d,(u8*)d+n);}
bool put(const fs::path&p,const std::vector<u8>&d){std::ofstream f(p,std::ios::binary);f.write((const char*)d.data(),(std::streamsize)d.size());return f.good();}
bool jpg(const fs::path&p,const Rgb&r){std::vector<u8> d;return stbi_write_jpg_to_func(append,&d,r.w,r.h,3,r.p.data(),95)&&put(p,d);}
// The game's own picture, dot for dot with its 256 colours.
bool png8(const fs::path&p,const Bitmap&b,Pal pal){ std::vector<u8> raw,o={0x89,'P','N','G','\r','\n',0x1a,'\n'};raw.reserve((size_t)(b.w+1)*b.h);for(int y=0;y<b.h;y++){raw.push_back(0);raw.insert(raw.end(),b.px.begin()+(ptrdiff_t)y*b.w,b.px.begin()+(ptrdiff_t)(y+1)*b.w);}
  auto be=[](std::vector<u8>&v,u32 n){for(int s=24;s>=0;s-=8)v.push_back((u8)(n>>s));};auto chunk=[&](const char*t,const std::vector<u8>&d){be(o,(u32)d.size());const size_t at=o.size();o.insert(o.end(),t,t+4);o.insert(o.end(),d.begin(),d.end());u32 c=~0u;for(size_t i=at;i<o.size();i++){c^=o[i];for(int k=0;k<8;k++)c=c>>1^(c&1?0xedb88320u:0);}be(o,~c);};
  std::vector<u8> head;be(head,(u32)b.w);be(head,(u32)b.h);for(u8 v:{8,3,0,0,0})head.push_back(v);int n=0;u8*z=stbi_zlib_compress(raw.data(),(int)raw.size(),&n,8);if(!z)return false;
  chunk("IHDR",head);chunk("PLTE",std::vector<u8>(&pal[0][0],&pal[0][0]+768));chunk("IDAT",std::vector<u8>(z,z+n));chunk("IEND",{});free(z);return put(p,o); }
Rgb coloured(const Bitmap&b,Pal pal){Rgb r;r.w=b.w;r.h=b.h;r.p.resize(b.px.size()*3);for(size_t i=0;i<b.px.size();i++)memcpy(&r.p[i*3],pal[b.px[i]],3);return r;}
// What the program shows beside a picture that has no painted sides and is narrower than the screen: the same steps as App::panel and App::composeOnce.
Rgb besides(const BitmapP&b,int lib,Pal pal,const Lib&L){ const int w=b->w,h=b->h,an=sceneAnchor(lib),m=an?VIEW-w:(VIEW-w+1)/2,left=an<0?0:an>0?w-VIEW:(w-VIEW)/2;const u64 k=sceneKey(b->px,w,h);Rgb r;r.w=VIEW;r.h=h;r.p.assign((size_t)VIEW*h*3,0);
  auto inside=[&](int x){return x+left>=0&&x+left<w;};for(int y=0;y<h;y++)for(int x=0;x<VIEW;x++)if(inside(x))memcpy(&r.p[((size_t)y*VIEW+x)*3],pal[b->px[(size_t)y*w+x+left]],3);
  if((lib>=100||lib==14)&&!sheetPage(lib)&&!storedPanel(k,0)){ // like a film: its own edge, turned over, out of focus and dimmed
    std::vector<float> c((size_t)w*h*3),t(c.size());for(size_t i=0;i<b->px.size();i++)for(int q=0;q<3;q++)c[i*3+q]=pal[b->px[i]][q];
    for(int n=0;n<4;n++){t=c;const bool d=n&1;const int R=9,N=d?h:w,O=d?w:h;for(int o=0;o<O;o++)for(int q=0;q<3;q++){auto at=[&](int i){i=std::clamp(i,0,N-1);return (d?(size_t)i*w+o:(size_t)o*w+i)*3+q;};float s=0;for(int i=-R;i<=R;i++)s+=t[at(i)];for(int i=0;i<N;i++){c[at(i)]=s/(2*R+1);s+=t[at(i+R+1)]-t[at(i-R)];}}}
    for(int y=0;y<h;y++)for(int x=0;x<VIEW;x++)if(!inside(x)){const int X=x+left;const float d=(float)(X<0?-X:X-w+1),f=.55f-.45f*std::min(1.f,d/std::max(m,1));const int from=std::clamp((int)(X<0?d*.8f:w-1-d*.8f),0,w-1);for(int q=0;q<3;q++)r.p[((size_t)y*VIEW+x)*3+q]=(u8)std::clamp(c[((size_t)y*w+from)*3+q]*f,0.f,255.f);}
    return r;}
  std::vector<u8> p;if(sheetPage(lib)&&sheetPlain(lib))p=sheetSides(b->px,w,h,m,pal,lib==14||lib==106);else{const PanelMap*pm[2]={};PanelMap made[2];BitmapP donor;for(int s=0;s<2;s++){if(an&&s==(an>0))continue;pm[s]=storedPanel(k,s);if(pm[s]&&pm[s]->donor)donor=decodeBitmap(L.get(T_BMAP,pm[s]->donor));if(!pm[s]||pm[s]->h*2!=h){const int st=panelStyle(lib);made[s]=planPanel(b->px,w,h,pal,std::min(m,140),s,s?st/10:st%10);pm[s]=&made[s];}}p=paintPanels(b->px,w,h,pal,m,pm,donor?&donor->px:nullptr);}
  const bool sheet=sheetPage(lib);for(int y=0;y<h;y++)for(int x=0;x<VIEW;x++)if(!inside(x)){const int X=x+left,d=X<0?-X:X-w+1,v=sheet?256:256-std::min(96,d*110/std::max(m,1));const u8*c=pal[p[(size_t)y*(w+2*m)+X+m]];for(int q=0;q<3;q++)r.p[((size_t)y*VIEW+x)*3+q]=(u8)(c[q]*v>>8);}
  return r; }
// A full-size picture that is mostly see-through is something laid over a place, not a place.
bool solid(const Bitmap&b){size_t n=0;for(u8 v:b.px)n+=!v||v==255;return n*5<b.px.size();}
// Some libraries still hold an earlier draft of their place. No script of theirs ever names it.
bool named(const Lib&L,int id){auto i=L.types.find(T_SCRP);if(i==L.types.end())return true;for(auto&e:i->second)for(u32 k=16;k+5<=e.second.n;k++)if(e.second.p[k]==1&&(int)rd32(e.second.p+k+1)==id)return true;return false;}
S plain(const S&s){S r;for(char c:s)if(isalnum((u8)c)||c==' '||c=='-')r+=c;return r;}
S html(const S&s){S r;for(char c:s){if(c=='&')r+="&amp;";else if(c=='<')r+="&lt;";else if(c=='"')r+="&quot;";else r+=c;}return r;}
struct Card{S img,old,name;int w=0;};
const char*const PAGE=R"(<!doctype html><html lang="%L"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>%T</title><style>
body{margin:0;background:#14100e;color:#e8d5b8;font:16px/1.5 Georgia,serif}header,section{max-width:1760px;margin:auto;padding:28px 24px 0}h1{margin:0;font-size:32px;font-weight:400;color:#ffcf8a}h2{margin:12px 0;font-size:24px;font-weight:400;color:#ffcf8a}p{margin:6px 0;max-width:70ch}
.g{display:grid;grid-template-columns:repeat(auto-fill,minmax(min(100%,520px),1fr));gap:18px}.g .wide{grid-column:1/-1}figure{margin:0}img{display:block;width:100%;background:#000}button{display:block;width:100%;padding:0;border:0;background:none;color:inherit;font:inherit;text-align:left;cursor:pointer}button:focus-visible{outline:3px solid #ffb060}
figcaption{padding:6px 2px;color:#c9b08d}dialog{border:0;padding:0;margin:auto;background:#000;max-width:100vw;max-height:100vh}dialog img{width:auto;height:min(100vh,56.25vw);max-width:none}dialog.wide{overflow-x:auto}dialog::backdrop{background:#000d}</style>
)";
void page(std::ostream&o,const std::vector<std::pair<S,std::vector<Card>>>&parts,const std::function<S(const S&)>&tr,bool english){ S head=PAGE;auto fill=[&](const char*k,const S&v){for(size_t p;(p=head.find(k))!=S::npos;)head.replace(p,2,v);};fill("%L",english?"en":"pl");fill("%T",html(tr("All backgrounds")));
  o<<head<<"<header><h1>"<<html(tr("All backgrounds"))<<"</h1><p>"<<html(tr("Every place as it looks in 16:9. Click a picture to see it large. Hold a picture that has painted sides, or press the space bar, to compare it with the original 4:3."))<<"</p></header>";
  for(auto&g:parts){if(g.second.empty())continue;o<<"<section><h2>"<<html(tr(g.first))<<"</h2><div class=g>";for(auto&c:g.second)o<<"<figure"<<(c.w>VIEW?" class=wide":"")<<"><button data-img=\""<<c.img<<"\""<<(c.old.empty()?S():" data-old=\""+c.old+"\"")<<"><img loading=lazy src=\""<<c.img<<"\" alt=\""<<html(c.name)<<"\"></button><figcaption>"<<html(c.name)<<"</figcaption></figure>\n";o<<"</div></section>";}
  o<<R"(<dialog><img alt=""></dialog><script>
const d=document.querySelector('dialog'),i=d.firstChild;let c;const old=v=>{if(c&&c.dataset.old)i.src=v?c.dataset.old:c.dataset.img};
document.querySelectorAll('button').forEach(b=>b.onclick=()=>{c=b;i.src=b.dataset.img;i.alt=b.firstChild.alt;d.classList.toggle('wide',!!b.closest('.wide'));d.showModal()});
i.onpointerdown=e=>{if(c.dataset.old){e.preventDefault();old(1)}else d.close()};addEventListener('pointerup',()=>old(0));d.onclick=e=>{if(e.target===d)d.close()};
addEventListener('keydown',e=>{if(!d.open)return;if(e.key===' '){e.preventDefault();old(1)}const a=[...document.querySelectorAll('button')],n=a.indexOf(c)+(e.key==='ArrowRight')-(e.key==='ArrowLeft');if(e.key.startsWith('Arrow')&&a[n]&&a[n]!==c){d.close();a[n].click()}});addEventListener('keyup',e=>{if(e.key===' ')old(0)});
</script></html>
)"; }
}
GallerySum saveBackgrounds(const S&game,const S&out,const std::vector<GalleryOwn>&own,const std::function<const std::vector<u8>*(const S&)>&get,const std::function<S(const S&)>&tr,const std::function<void(const S&)>&told){ GallerySum sum;const fs::path dir=fs::u8path(out);std::error_code ec;for(const char*n:{"16x9","4x3","new-game-plus"})fs::create_directories(dir/n,ec);if(!fs::is_directory(dir/"16x9",ec))return sum;
  std::map<int,S> libs;{std::vector<u8> d;if(!game.empty()&&readFile(findNoCase(game,"BOOK.INI"),d)){std::istringstream is(S(d.begin(),d.end()));S l;bool in=false;while(std::getline(is,l)){while(!l.empty()&&(u8)l.back()<=32)l.pop_back();if(!l.empty()&&l[0]=='['){S t;for(char c:l)t+=(char)tolower((u8)c);in=t=="[libs]";continue;}const size_t q=l.find('=');const int id=in&&q!=S::npos&&l[0]!=';'?atoi(l.c_str()):0;if(id>0&&id<200){size_t a=q+1;while(a<l.size()&&(u8)l[a]<=32)a++;libs.insert({id,l.substr(a)});}}}}
  std::vector<std::pair<S,std::vector<Card>>> parts={{"The campaign",{}},{"Close-ups",{}}},drafts={{"Drafts that the game never shows",{}}};bool ok=true;
  for(auto&q:libs){ const int id=q.first;Lib L;const S f=findNoCase(game,q.second);if(f.empty()||!L.load(f,id))continue;std::array<u8,768> a;if(!palOf(L,a))continue;const Pal pal=(Pal)a.data();int n=0;const bool place=id<58;int found=0;for(auto&e:L.types[T_BMAP])found+=e.second.n>=11&&rs16(e.second.p+2)>=480&&rs16(e.second.p+4)>=600;
    for(auto&e:L.types[T_BMAP]){ if(e.second.n<11||rs16(e.second.p+2)<480||rs16(e.second.p+4)<600)continue;auto b=decodeBitmap(e.second);if(!b||(b->type&0x7000)==0x2000||!solid(*b))continue;
      char num[16];snprintf(num,sizeof num,n?"%02d-%d":"%02d",id,n+1);n++;const S title=place?tr(sceneName(id)):tr("Close-up"),file=S(num)+(place?" "+plain(sceneName(id)):S());int l=0,r=0;Rgb pic;const BitmapP w=wideScene(b,id,pal,l,r);if(w)pic=coloured(*w,pal);else if(b->w<VIEW)pic=besides(b,id,pal,L);else pic=coloured(*b,pal);
      Card c;c.img="16x9/"+file+".jpg";c.name=S(num)+"  "+title;c.w=pic.w;ok=jpg(dir/"16x9"/(file+".jpg"),pic)&&ok;if(b->w<VIEW){c.old="4x3/"+file+".png";ok=png8(dir/"4x3"/(file+".png"),*b,pal)&&ok;}
      told(c.name);if(found>1&&!named(L,e.first)){drafts[0].second.push_back(c);sum.drafts++;continue;}sum.widened+=w!=nullptr;(place?sum.places:sum.closeups)++;parts[place?0:1].second.push_back(c);} }
  for(auto&p:own){ const auto d=get(p.file);if(!d)continue;if(parts.back().first!=p.group)parts.push_back({p.group,{}});ok=put(dir/"new-game-plus"/p.file,*d)&&ok;Card c;c.img="new-game-plus/"+p.file;c.name=tr(p.name);parts.back().second.push_back(c);sum.own++; }
  parts.push_back(drafts[0]);std::ostringstream o;page(o,parts,tr,tr("The campaign")=="The campaign");const S t=o.str();if(put(dir/"index.html",std::vector<u8>(t.begin(),t.end()))&&ok)sum.page=(dir/"index.html").u8string();return sum; }
