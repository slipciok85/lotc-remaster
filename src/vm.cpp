// Script virtual machine.
#include "engine.h"
#include <cmath>
#include <cstdarg>
#include <algorithm>
void Engine::L(const char*f,...){char b[512];va_list v;va_start(v,f);vsnprintf(b,sizeof b,f,v);va_end(v);if(host.log)host.log(b);}
mem32*Engine::ptr(s32 v,int n){ if((u32)v<ABSP) return nullptr; u32 o=(u32)v-ABSP; return o+n<=mem.size()?(mem32*)&mem[o]:nullptr; }
int Engine::newStr(){ for(size_t i=1;i<str.size();i++) if(!str[i]){str[i]=std::make_unique<Str>();str[i]->ref=1;return (int)i;} str.push_back(std::make_unique<Str>());str.back()->ref=1;return (int)str.size()-1; }
void Engine::strRel(mem32*h){ int i=*h; if(i>0&&i<(int)str.size()&&str[i]&&--str[i]->ref<1){str[i].reset();*h=0;} }
int Engine::strCow(mem32*h){ int i=*h; if(i<=0||i>=(int)str.size()||!str[i]) return 0; if(str[i]->ref>1){int k=newStr();str[k]->s=str[i]->s;str[i]->ref--;*h=k;} return *h; }
std::string Engine::text(int i)const{ std::string o; if(i>0&&i<(int)str.size()&&str[i]) for(u16 c:str[i]->s){ if(!c) break; o+=(char)(c<256?c:'?'); } return o; }
s32 Engine::callScript(int s,const s32*a,int n){
  depth++; for(int i=0;i<n;i++){sp-=4; if(sp<4096){L("script stack overflow in %d",s);sp+=4*(i+1);depth--;return 0;} memcpy(&mem[sp],&a[i],4);} s32 r=run(s,n); sp+=n*4; if(depth==1) pumpQueue(); depth--; return r; }
s32 Engine::run(int script,int nargs){
  std::shared_ptr<Lib> keep; Blob b=res(T_SCRP,script,&keep); if(!b||b.n<16){L("missing script %d (from %d)",script,curScript);return 0;}
  int len=std::min<int>(rd32(b.p)-12,(int)b.n-16),loc=rd32(b.p+8),arg=rd32(b.p+12); const u8*c=b.p+16;
  int sSP=sp,sBP=bp,sCur=curScript; curScript=script; if(nargs>=0) sp+=nargs*4-arg; bp=sp+arg; sp=bp-loc; if(sp<2048){L("stack overflow");sp=sSP;bp=sBP;curScript=sCur;return 0;}
  if(bp-arg>sp) memset(&mem[sp],0,bp-arg-sp);
  alignas(8) u8 regs[0x64*4+8]={}; s32 tmp=0,dummy=0,ret=0; int pc=0; long budget=20000000; s32 val[16]; u8 mode[16];
  auto at=[&](s32 a)->mem32*{ if(a>=0){ if(a<0x61) return (mem32*)&regs[a*4]; if(a+4<=(int)mem.size()) return (mem32*)&mem[a]; } else { int k=bp+a; if(k>=0&&k+4<=(int)mem.size()) return (mem32*)&mem[k]; } L("script %d pc %d: bad address %d",script,pc,a); dummy=0; return &dummy; };
  auto R=[&](int i)->mem32*{ switch(mode[i]){ case 1:return &val[i]; case 2:return at(val[i]); case 3:return at(*at(val[i])); case 4:tmp=val[i]<0?bp+val[i]:val[i];return &tmp;
      case 5:{u32 v=(u32)*at(val[i]);int s=v>>16,k=v&0xffff; if(s>0&&s<(int)str.size()&&str[s]&&k<(int)str[s]->s.size()){ if(k+1>=(int)str[s]->s.size()) str[s]->s.reserve(k+4); return (mem32*)&str[s]->s[k]; } dummy=0;return &dummy;} } dummy=0;return &dummy; };
  while(pc>=0&&pc+2<=len){ if(--budget<0){L("script %d: runaway loop aborted",script);break;}
    int op=c[pc]&0x7f,ty=c[pc+1]>>4,n=c[pc+1]&15; if(pc+2+n*5>len) break; for(int i=0;i<n;i++){mode[i]=c[pc+2+i*5];val[i]=(s32)rd32(c+pc+3+i*5); if(ty==5&&mode[i]==1)val[i]=(s16)val[i];}
    bool done=false;
    auto G=[&](int i)->s32{mem32*p=R(i); return ty==1?*(u8*)p:ty==5?*(mem16*)p:*p;}; auto S=[&](int i,s32 v){mem32*p=R(i); if(ty==1)*(u8*)p=(u8)v; else if(ty==5)*(mem16*)p=(s16)v; else *p=v;};
    auto F=[&](int i)->float{float f;memcpy(&f,R(i),4);return f;}; auto FS=[&](int i,float f){memcpy(R(i),&f,4);}; auto B=[&](bool v){*R(0)=v;};
    switch(op){
     case 0:break;
     case 1: if(ty==3)FS(0,F(0)+1);else S(0,G(0)+1);break; case 2: if(ty==3)FS(0,F(0)-1);else S(0,G(0)-1);break;
     case 3: if(ty==8){ if(mode[1]!=1){s32 s=*R(1);mem32*d=R(0); if(*d>0&&*d<(int)str.size()&&str[*d]&&*d!=s){ std::vector<u16> t; if(s>0&&s<(int)str.size()&&str[s])t=str[s]->s; if(str[*d]->ref>1){str[*d]->ref--;*d=newStr();} str[*d]->s=t; } } } else if(ty==3){float f=F(1);FS(0,f);} else {s32 v=G(1);S(0,v);} break;
     case 4: if(ty==8){s32 s=*R(1);mem32*d=R(0); if(strCow(d)&&s>0&&s<(int)str.size()&&str[s]){auto t=str[s]->s;auto&q=str[*d]->s; q.insert(q.end(),t.begin(),t.end());}} else if(ty==3){float f=F(1);FS(0,F(0)+f);} else {s32 v=G(1);S(0,(s32)((u32)G(0)+(u32)v));} break;
     case 5: if(ty==3){float f=F(1);FS(0,F(0)-f);} else {s32 v=G(1);S(0,(s32)((u32)G(0)-(u32)v));} break;
     case 6: if(ty==3){float f=F(1);FS(0,F(0)*f);} else {s32 v=G(1);S(0,(s32)((u32)G(0)*(u32)v));} break;
     case 7: if(ty==3){float f=F(1);FS(0,f?F(0)/f:0);} else {s32 v=G(1),u=G(0);S(0,v&&!(v==-1&&u==INT32_MIN)?u/v:0);} break;
     case 8: if(ty==3){float f=F(1);FS(0,f?fmodf(F(0),f):0);} else {s32 v=G(1);S(0,v&&v!=-1?G(0)%v:0);} break;
     case 9: if(ty==3)FS(0,fabsf(F(0)));else S(0,abs(G(0)));break;
     case 10: if(ty==3){float f=F(0);*R(0)=f>0?1:f<0?-1:0;} else {s32 v=G(0);*R(0)=v>0?1:v<0?-1:0;} break;
     case 11: if(ty==3)FS(0,-F(0));else S(0,-G(0));break;
     case 12:{bool v=*R(0)&&*R(1);B(v);}break; case 13:{bool v=*R(0)||*R(1);B(v);}break; case 14:{bool v=(*R(0)!=0)!=(*R(1)!=0);B(v);}break; case 15:B(!*R(0));break;
     case 16: if(ty==3){float f=F(0);FS(0,f>=0?sqrtf(f):0);} else {s32 v=G(0);S(0,v>=0?(s32)sqrt((double)v):-1);} break;
     case 17:{s32 a=*R(0),d=*R(1); rng=rng*214013u+2531011u; int r=(rng>>16)&0x7fff; *R(0)=a<d?a+r%(d-a+1):a;
       /* The pile of garbage in the first cell: no knife and no sock there at the very beginning (the sock lies on the floor). The other three finds stay,
          and the count of vain searches, which would bring the sock after all, stays low. */
       if(script==30013&&sCur==1165&&a==1&&(d==4||d==5)){static const int K[3]={1,3,4};*R(0)=K[r%3];s32 one=1;if(mem.size()>15080)memcpy(&mem[15076],&one,4);} }break;
     case 18:{int id=*R(0); int cnt=n>=3?*R(1):-1; s32 r=run(id,cnt); if(n>1)*R(n-1)=r;}break;
     case 19:{int id=*R(0),k=*R(1); s32 a[24]={}; if(k<0||k>20)k=0; for(int i=0;i<k;i++){int o=sp+4*(k-1-i); if(o>=0&&o+4<=(int)mem.size())memcpy(&a[i],&mem[o],4);} s32 r=send(id,a,k); if(n>2)*R(n-1)=r;}break;
     case 20:case 21:case 22:case 23:case 24:case 25:{ bool v; if(ty==8){s32 x=*R(0),y=*R(1);auto get=[&](int i){return i>0&&i<(int)str.size()&&str[i]?str[i]->s:std::vector<u16>();};v=(get(x)==get(y))==(op==24);}
        else if(ty==3){float x=F(0),y=F(1);v=op==20?x>y:op==21?x>=y:op==22?x<y:op==23?x<=y:op==24?x==y:x!=y;} else {s32 x=G(0),y=G(1);v=op==20?x>y:op==21?x>=y:op==22?x<y:op==23?x<=y:op==24?x==y:x!=y;} B(v);}break;
     case 32: ret=n?*R(0):0; done=true; break;
     case 33:{mem32*h=R(0);strCow(h);u32 v=(u32)*h<<16|(*R(1)&0xffff);*R(n>2?2:0)=(s32)v;}break;
     case 34:S(0,~G(0));break; case 35:{s32 v=G(1);S(0,G(0)&v);}break; case 36:{s32 v=G(1);S(0,G(0)|v);}break; case 37:{s32 v=G(1);S(0,G(0)^v);}break; case 38:{s32 v=G(1);S(0,(s32)((u32)G(0)<<(v&31)));}break; case 39:{s32 v=G(1);S(0,G(0)>>(v&31));}break;
     case 48:*R(0)=ty==3?(s32)F(0):G(0);break; case 49:{float f=(float)G(0);FS(0,f);}break; case 50:{s32 v=ty==3?(s32)F(0):G(0);*(u8*)R(0)=(u8)v;}break; case 51:{s32 v=ty==3?(s32)F(0):G(0);*(mem16*)R(0)=(s16)v;}break;
     case 0x40:{s32 v=*R(0); if(ty==1)v&=0xff; else if(ty==5)v=(s16)v; sp-=4; if(sp<1024){L("stack overflow in %d",script);sp+=4;done=true;break;} memcpy(&mem[sp],&v,4); if(ty==8&&v>0&&v<(int)str.size()&&str[v])str[v]->ref++;}break;
     case 0x41:{ if(sp+4>(int)mem.size())break; s32 v;memcpy(&v,&mem[sp],4); if(ty==8)strRel((mem32*)&mem[sp]); if(n>0){if(ty==1)*(u8*)R(0)=(u8)v;else if(ty==5)*(mem16*)R(0)=(s16)v;else*R(0)=v;} sp+=4;}break;
     case 0x42:sp+=*R(0)*4;break;
     case 0x43:{s32 v=*R(0); if(v) v=(s32)(ABSP+(u32)(v<0?bp+v:v)); sp-=4; memcpy(&mem[sp],&v,4);}break;
     case 0x50:pc+=*R(0);break; case 0x51:if(!*at(0))pc+=*R(0);break; case 0x52:if(*at(0))pc+=*R(0);break;
     case 0x60:{int k=n>1?*R(1):1;mem32*p=R(0);auto room=[&](int i){const u8*q=(const u8*)(p+i);return !i||(q>=mem.data()&&q+4<=mem.data()+mem.size());};for(int i=0;i<k&&i<4000&&room(i);i++){if(!p[i])p[i]=newStr();else if(p[i]>0&&p[i]<(int)str.size()&&str[p[i]])str[p[i]]->ref++;else p[i]=newStr();}}break;
     case 0x61:{int k=n>1?*R(1):1;mem32*p=R(0);for(int i=0;i<k&&i<4000;i++){const u8*q=(const u8*)(p+i);if(i&&(q<mem.data()||q+4>mem.data()+mem.size()))break;strRel(&p[i]);}}break;
     case 0x63:{int k=*R(1);std::string t;pc+=12;for(int q=(k+0x3b)/0x3c;q>0;q--){ if(pc+2>len||(c[pc]&0x7f)!=0x62)break; int m=c[pc+1]&15; if(pc+2+m*5>len)break; for(int i=0;i<m;i++)t.append((const char*)c+pc+3+i*5,4); pc+=m*5+2;} pc-=12; t.resize(std::min<size_t>(t.size(),std::max(k,0)));
        while(!t.empty()&&!t.back())t.pop_back(); mem32*h=R(0); if(strCow(h)){auto&q=str[*h]->s;q.assign(t.size(),0);for(size_t i=0;i<t.size();i++)q[i]=(u8)t[i];}}break;
     case 0x70:{int s=*R(0),v=s>0&&s<(int)str.size()&&str[s]?(int)str[s]->s.size():0;if(n>1)*R(1)=v;}break;
     case 0x74:{mem32*h=R(0);int k=std::clamp((s32)*R(1),0,65535);if(strCow(h))str[*h]->s.resize(k);if(n>2)*R(2)=k;}break;
     case 0x75:FS(0,sinf(F(0)));break; case 0x76:FS(0,cosf(F(0)));break; case 0x77:FS(0,tanf(F(0)));break; case 0x7a:FS(0,atanf(F(0)));break;
     default:L("script %d pc %d: unknown op %x.%d",script,pc,op,ty);
    }
    if(done)break; pc+=n*5+2; }
  sp=sSP;bp=sBP;curScript=sCur; return ret; }
