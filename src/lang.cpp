#include "lang.h"
#include <unordered_map>
#include <cstring>
#include <cstdio>
#include <cstdlib>
namespace lang {
using S=std::string; bool on=false; int loaded=0;
static std::unordered_map<uint64_t,S> T,made;
static S tidy(const S&s){S r;for(unsigned char c:s){if(c<=32){if(!r.empty()&&r.back()!=' ')r+=' ';}else r+=(char)c;}while(!r.empty()&&r.back()==' ')r.pop_back();return r;}
static uint64_t fnv(const S&s){uint64_t h=1469598103934665603ull;for(unsigned char c:s)h=(h^c)*1099511628211ull;return h;}
uint64_t key(const S&s){return fnv(tidy(s));}
void add(const S&t){ made.clear();size_t p=0;while(p<t.size()){size_t e=t.find('\n',p);if(e==S::npos)e=t.size();S l=t.substr(p,e-p);p=e+1;if(!l.empty()&&l.back()=='\r')l.pop_back();size_t q=l.find('\t');if(q==S::npos||l[0]=='#')continue;S a=l.substr(0,q),b=l.substr(q+1);if(b.empty())continue;uint64_t k;if(a.size()==16&&a.find_first_not_of("0123456789abcdef")==S::npos)k=strtoull(a.c_str(),nullptr,16);else k=key(a);T[k]=b;loaded++;} }
static const S*find(const S&s){auto i=T.find(fnv(s));return i==T.end()?nullptr:&i->second;}
static bool make(const S&s,S&out,int deep){
  if(s.empty())return false;if(auto p=find(s)){out=*p;return true;}
  { // numbers: the table holds "Slot #"
    S n;std::vector<S> v;for(size_t i=0;i<s.size();){if(isdigit((unsigned char)s[i])){S d;while(i<s.size()&&isdigit((unsigned char)s[i]))d+=s[i++];v.push_back(d);n+='#';}else n+=s[i++];}
    if(!v.empty())if(auto p=find(n)){size_t k=0;out.clear();for(char c:*p){if(c=='#'&&k<v.size())out+=v[k++];else out+=c;}return true;} }
  if(deep>3)return false;S a,b;
  if(s.size()>4&&s[0]=='<'&&s.back()=='>'&&make(s.substr(2,s.size()-4),a,deep+1)){out="< "+a+" >";return true;}
  static const char*V[][2]={{"Use ","Użyj: "},{"Give ","Daj: "},{"Take ","Weź: "},{"Look at ","Obejrzyj: "},{"Look ","Obejrzyj: "},{"Talk to ","Porozmawiaj: "},{"Open ","Otwórz: "},{"Walk to ","Idź: "}};
  for(auto&v:V){size_t n=strlen(v[0]);if(s.size()>n&&s.compare(0,n,v[0])==0){S r=s.substr(n);size_t w=r.find(" with ");if(w==S::npos)w=r.find(" to ");if(w!=S::npos&&w){size_t l=r.compare(w,6," with ")==0?6:4;S x=r.substr(0,w),y=r.substr(w+l);make(x,a,deep+1)||(a=x,1);make(y,b,deep+1)||(b=y,1);out=S(v[1])+a+" + "+b;return true;}if(make(r,a,deep+1)){out=S(v[1])+a;return true;}}}
  for(const char*c:{": "," (","   ","\"","  "}){size_t n=strlen(c),q=s.find(c);if(q==S::npos||q+n>=s.size())continue;S l=s.substr(0,q),r=s.substr(q+n);bool x=make(l,a,deep+1),y=make(r,b,deep+1);if(!y&&r.back()==')'&&make(r.substr(0,r.size()-1),b,deep+1)){b+=')';y=true;}if(x||y){out=(x?a:l)+c+(y?b:r);return true;}}
  return false; }
// the slips of the pen in the subtitles of the campaign; what a dwarf or a goblin says in his own way stays as it is
static const S&mend(const S&s){
  static const char*const W[][2]={{"goanna' ","gonna "},{"Faethered","Feathered"},{"Bleamseal","Bleemseal"},{"Pigrustling","Pig-rustling"},{"fourteeen","fourteen"},{"Juggernaught","Juggernaut"},{" serios"," serious"},{" forse"," force"},{"Wofl","Wolf"},{"Hierogliph","Hieroglyph"},{"You're task is to insure","Your task is to ensure"},{"horn then the rest of'em","horn than the rest of 'em"},{"Orchish","Orcish"},{"dont' ","don't "},{"this plase","this place"},{"Warlock in scriptions","Warlock inscriptions"},{"skins' are","skins are"}};
  if(s.size()<4)return s;
  static std::unordered_map<uint64_t,S> M;const uint64_t h=fnv(s);const auto i=M.find(h);if(i!=M.end())return i->second.empty()?s:i->second;
  if(M.size()>6000)M.clear();
  S t=s;for(auto&w:W)for(size_t p=0;(p=t.find(w[0],p))!=S::npos;p+=strlen(w[1]))t.replace(p,strlen(w[0]),w[1]);
  S&m=M[h];if(t!=s)m=t;return m.empty()?s:m; }

const S&tr(const S&s){ if(s.empty())return s;if(!on)return mend(s);uint64_t h=fnv(s);auto i=made.find(h);if(i!=made.end())return i->second.empty()?s:i->second;
  if(made.size()>6000)made.clear();S t=tidy(s),o;bool ok=make(t,o,0);if(ok){if(s[0]==' ')o=" "+o;if(s.back()==' ')o+=' ';}
  static bool log=getenv("TRLOG")!=nullptr;if(log&&!ok){bool w=false,hi=false;for(unsigned char c:t){w|=isalpha(c)!=0;hi|=c>127;}if(w&&!hi)printf("UNTRANSLATED\t%s\n",t.c_str()),fflush(stdout);}
  auto&m=made[h];if(ok)m=o;return ok?m:s; }
}
