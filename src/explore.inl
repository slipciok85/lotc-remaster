// Finds its own way through the original campaign for the automatic test (included in struct App). It keeps snapshots of the game; from every
// new situation (place, things carried, objects present, something said for the first time) it tries every action, then goes on from what was new.
struct XState{std::vector<u8> d;S key,how;std::set<S> spent;int from=-1,prio=0,page=0;bool done=false;};
void explore(int minutes,const S&along=""){ std::vector<XState> A;std::set<S> keys,lines,pairs,looks;std::map<S,int> dull;std::set<int> pages,items;std::set<S> heardL;size_t acts=0;auto W0=std::chrono::steady_clock::now();auto secs=[&]{return std::chrono::duration<double>(std::chrono::steady_clock::now()-W0).count();};
  auto run=[&](float s){for(float t=0;t<s&&state==1&&e;t+=.05f){step(.05);if(!vids.empty())skip();if(e)for(auto&q:e->sprites)if(q.textOnly){auto i=e->spriteText.find(q.id);if(i!=e->spriteText.end()){S u;for(auto&l:i->second)u+=l.text+" ";heardL.insert(u);}}}};
  auto calm=[&](float most){int ok=0;for(float t=0;t<most;t+=.1f){run(.1f);if(!e||state!=1)return false;if(e->pageLib()==0){ok=0;continue;}if(vids.empty()&&e->cursorShown&&!e->wk.moving&&e->wk.path.empty()&&!e->wk.wait&&(e->pageLib()>=100||gm(136)<=0)){if(++ok>=(e->pageLib()<100?7:5))return true;}else ok=0;}return false;};
  auto wide=[&]{fr.left=0;fr.w=e->bg?std::max(640,e->bg->w):640;}; // nothing is drawn here, so every part of the place counts as visible
  auto says=[&]{return answers();};
  auto inv=[&]{refreshItems();auto v=itemsV;std::sort(v.begin(),v.end());return v;};
  auto keyOf=[&]{wide();S k=std::to_string(e->pageLib())+"|";for(int i:inv())k+=std::to_string(i)+",";k+="|";std::vector<S> h;if(playing()){for(auto&q:hots()){int o,x;S n;info(q.id,o,x,n);h.push_back(std::to_string(o)+(x>1?">":":")+n);}}else{u64 z=1469598103934665603ull;for(auto&s:e->sprites)z=(z^(u64)(s.id*131+s.x*7+s.y))*1099511628211ull;for(auto&b:e->buttons)if(b.on)h.push_back(std::to_string(b.id));h.push_back("#"+std::to_string(z%100000));}for(auto&q:says())h.push_back("say "+q.t);std::sort(h.begin(),h.end());for(auto&s:h)k+=s+";";return k;};
  auto path=[&](int i){std::vector<S> v;for(;i>=0;i=A[i].from)v.push_back(A[i].how);std::reverse(v.begin(),v.end());return v;};
  auto keep=[&](int from,const S&how,bool said,const std::vector<int>&had){ int pg=e->pageLib();S k=keyOf();std::set<S> spent;if(from>=0)spent=A[from].spent;{auto now=inv();for(int i:had)if(std::find(now.begin(),now.end(),i)==now.end())spent.insert(std::to_string(i)+"@"+how);}
    k+="|";for(auto&q:spent)k+=q+",";bool nk=keys.insert(k).second;bool np=pages.insert(pg).second,ni=false;for(int i:inv())if(items.insert(i).second){ni=true;printf("%6.0f s  item %d %s   by %s\n",secs(),i,itemName(i).c_str(),how.c_str());}
    if(!nk&&!said&&!ni&&!np)return false;XState s;if(!e->save(s.d))return false;s.key=k;s.how=how;s.spent=spent;s.from=from;s.page=pg;s.prio=np?4:ni?3:nk?2:1;A.push_back(std::move(s));
    if(np){{bool on=stack.empty();(void)on;compose();draw();g.flush();shotTo("page_"+std::to_string(pg)+".png");}printf("%6.0f s  PAGE %d (%zu so far), state %zu of %zu actions\n",secs(),pg,pages.size(),A.size(),acts);FILE*f=fopen(("way_"+std::to_string(pg)+".txt").c_str(),"w");if(f){for(auto&q:path((int)A.size()-1))fprintf(f,"%s\n",q.c_str());fclose(f);}fflush(stdout);}return true;};
  boot();autosave=false;run(3);if(!calm(200)){puts("no start");return;}heardL.clear();keep(-1,"start",false,{});
  auto back=[&](int i){vids.clear();au.stopAll();bool ok=e->restore(A[i].d);ems=e->now;acc=0;radial=false;pend=itemPend=0;return ok;};
  struct Act{int kind,btn,x,y,it,it2;S tag;};
  // everything that can be done here; all: also what was already found to be of no use
  auto choices=[&](int pg,bool all){wide();std::vector<Act> L;auto V=inv();auto use=[&](const S&t,int n){return all||dull[t]<n;};
    if(auto T=says();!T.empty()){for(auto&q:T)L.push_back({6,q.id,q.x,q.y,0,0,"say "+q.t});return L;}
    if(playing()){for(auto&h:hots()){int o,x;S n;info(h.id,o,x,n);S on=std::to_string(pg)+"/"+(n.empty()?std::to_string(o):n);if(x>1){L.push_back({6,h.id,h.x,h.y,0,0,"go "+on+"#"+std::to_string(o)});continue;}
        if(looks.insert(on).second||all)L.push_back({1,h.id,h.x,h.y,0,0,"look "+on});if(use("talk "+on,12))L.push_back({2,h.id,h.x,h.y,0,0,"talk "+on});if(use("use "+on,40))L.push_back({3,h.id,h.x,h.y,0,0,"use "+on});for(int it:V){S t="give "+std::to_string(it)+" "+on;if(use(t,3))L.push_back({4,h.id,h.x,h.y,it,0,t});}}
      for(int i:V)for(int j:V)if(i<j&&(pairs.insert(std::to_string(i)+"+"+std::to_string(j)).second||all))L.push_back({5,0,0,0,i,j,"mix "+std::to_string(i)+" "+std::to_string(j)});return L;}
    for(auto&q:e->buttons)if(q.on&&(q.id<29900||(q.id>=29993&&q.id<30000))){int x,y;if(hotPoint(q,x,y)){S t="press "+std::to_string(pg)+"/"+std::to_string(q.id);if(use(t,40))L.push_back({6,q.id,x,y,0,0,t});for(int it:V){S t2="give "+std::to_string(it)+" "+t;if(use(t2,2))L.push_back({4,q.id,x,y,it,0,t2});}}}return L;};
  auto perform=[&](const Act&a,int b){ // false: it could not be done
      if(a.kind<=3){e->mouseMove(a.x,a.y);run(.05f);e->click(10);run(.05f);doAct(a.kind);return true;}
      if(a.kind==6){e->mouseMove(a.x,a.y);run(.1f);e->click(10);run(.1f);if(e)e->click(11);return true;}
      bool sent=false;for(int go=0;go<3&&!sent;go++){ if(go){if(b>=0&&!back(b))break;run(.1f);int hx=e->wk.x,hy=e->wk.y;bool w=false;for(int dx:{go==1?190:-190,go==1?-300:300,go==1?110:-110}){int X=hx+dx;if(X>8&&X<fr.w-8&&e->wkZone(X,hy)>0&&!e->hitButton(X,hy)){e->mouseMove(X,hy);e->click(10);run(.05f);e->click(11);run(.6f);calm(20);w=true;break;}}if(!w)continue;} // the hero, once he holds something, covers what he stands before: step aside
          refreshItems();int i=(int)(std::find(itemsV.begin(),itemsV.end(),a.it)-itemsV.begin());if(i>=(int)itemsV.size()||!toItem(i))break;e->click(10);run(.05f);e->click(11);run(.15f);if(gm(204)<=0)break;
          if(a.kind==5){int j=(int)(std::find(itemsV.begin(),itemsV.end(),a.it2)-itemsV.begin());if(!toItem(j))break;}else{closeBar();run(.3f);wide();bool hit=false;for(auto&q:e->buttons)if(q.id==a.btn&&q.on){int x,y;if(hotPoint(q,x,y)&&e->hitButton(x,y)==a.btn){e->mouseMove(x,y);hit=true;}break;}if(!hit)continue;}
          run(.05f);e->click(10);run(.05f);if(e)e->click(11);sent=true;}
      return sent;};
  auto drop=[&]{if(gm(204)>0){e->click(12);run(.1f);if(e)e->click(13);run(.2f);if(gm(204)>0)sm(204,0);}};
  if(!along.empty()){ // first the way another run has found
    FILE*f=fopen(along.c_str(),"r");char l[4096];int n=0;while(f&&fgets(l,sizeof l,f)){S t=l;while(!t.empty()&&(t.back()=='\n'||t.back()=='\r'))t.pop_back();if(t.empty()||t=="start")continue;auto L=choices(e->pageLib(),true);const Act*w=nullptr;for(auto&a:L)if(a.tag==t)w=&a;auto V=inv();if(!w){printf("way: \"%s\" is not here (page %d)\n",t.c_str(),e->pageLib());for(auto&a:L)printf("   %s\n",a.tag.c_str());break;}
      if(!perform(*w,-1)){printf("way: could not do %s\n",t.c_str());break;}run(1.1f);if(calm(200))run(1.5f);if(!calm(200)){printf("way: no control after %s\n",t.c_str());break;}drop();n++;keep((int)A.size()-1,t,true,V);}
    if(f)fclose(f);printf("way: %d steps, now on page %d\n",n,e->pageLib());for(size_t i=0;i+1<A.size();i++)A[i].done=true;heardL.clear();if(minutes<=0)return;}
  while(secs()<minutes*60.){ int b=-1;for(int i=(int)A.size();i--;)if(!A[i].done&&(b<0||A[i].prio>A[b].prio))b=i;if(b<0){puts("everything tried");break;}
    if(!back(b)){printf("restore failed\n");A[b].done=true;continue;}wide();int pg=A[b].page;auto V=inv();auto L=choices(pg,false);
    if(getenv("XBTN")&&playing()){static std::set<S> z;for(auto&q:e->buttons)if(q.on){S t="btn "+std::to_string(q.id)+" type "+std::to_string(q.type)+" prio "+std::to_string(q.prio)+" page "+std::to_string(pg)+" d";for(size_t i=0;i<q.d.size()&&i<6;i++)t+=" "+std::to_string(q.d[i]);if(q.type==4)for(int d:q.d)for(auto&w:e->sprites)if(w.id==d){t+=" ["+std::to_string(w.x)+","+std::to_string(w.y)+" "+std::to_string(w.w)+"x"+std::to_string(w.h);auto k=e->spriteText.find(d);if(k!=e->spriteText.end())for(auto&l:k->second)t+=" "+l.text;t+="]";}if(z.insert(t).second)puts(t.c_str());}}
    if(getenv("XLOG"))printf("  state %d %s : %zu actions\n",b,A[b].key.c_str(),L.size());
    if(L.empty())printf("  nothing to do in %s\n",A[b].key.c_str());
    for(auto&a:L){ if(!back(b))break;heardL.clear();acts++;run(.1f);
      if(!perform(a,b)){if(getenv("XLOG"))printf("    could not reach: %s\n",a.tag.c_str());continue;}
      run(1.1f);bool ok=calm(150);if(ok&&(pg==129||a.kind==3||a.kind==4)){run(1.5f);ok=calm(150);} /* a thing may reach the bag a moment later */if(!e||state!=1){printf("%6.0f s  the game ended after %s (page %d)\n",secs(),a.tag.c_str(),pg);FILE*f=fopen("way_end.txt","w");if(f){for(auto&q:path(b))fprintf(f,"%s\n",q.c_str());fprintf(f,"%s\n",a.tag.c_str());fclose(f);}boot();state=1;continue;}
      if(!ok){static std::set<S> said;if(said.insert(a.tag).second){printf("%6.0f s  no control after %s (from page %d, now %d, speech %d, wait %d)\n",secs(),a.tag.c_str(),pg,e->pageLib(),gm(136),(int)e->wk.wait);FILE*f=fopen(("stuck_"+std::to_string(said.size())+".txt").c_str(),"w");if(f){for(auto&q:path(b))fprintf(f,"%s\n",q.c_str());fprintf(f,"%s\n",a.tag.c_str());fclose(f);}}continue;}
      drop();
      bool fresh=false;for(auto&t:heardL)if(lines.insert(t).second)fresh=true;if(getenv("XLOG"))printf("    %s from %d -> %s\n",a.tag.c_str(),b,keyOf().c_str());if(!keep(b,a.tag,fresh,V))dull[a.tag]++;}
    A[b].done=true;std::vector<u8>().swap(A[b].d);static double rep=0;if(secs()-rep>30){rep=secs();int open=0;for(auto&s:A)open+=!s.done;printf("%6.0f s  %zu states, %d open, %zu actions, %zu pages, %zu items\n",secs(),A.size(),open,acts,pages.size(),items.size());fflush(stdout);} }
  printf("explored: %zu states, %zu actions, %zu lines said, pages:",A.size(),acts,lines.size());for(int p:pages)printf(" %d",p);puts(""); }
