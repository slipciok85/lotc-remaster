# Lists what every speaker of New Game+ says, with the numbers the engine uses for the recordings (<speaker>NN.mp3).
import re,sys,json,collections
def lines(path='assets/plus/story.txt'):
    no=collections.Counter();out=collections.OrderedDict();seen=set();road=False
    for l in open(path,encoding='utf-8'):
        v=re.findall(r'"([^"]*)"|(\S+)',l.split('\n')[0]);v=[(a,True) if a or not b else (b,False) for a,b in v]
        if not v or v[0][0].startswith('#'):continue
        if v[0][0]=='scene':road=v[1][0]=='road'
        W=[]
        if v[0][0]=='say' and len(v)>2:W=[(v[1][0],v[2][0])]
        elif v[0][0]=='nar' and len(v)>1:W=[('nar',v[1][0])]
        elif v[0][0]=='film':W=[('nar',t) for t,_ in v[3:]]
        elif v[0][0]=='assist':W=[('tobin',v[2][0])]
        elif v[0][0]=='visit':W=[(v[2][0],t) for t,_ in v[7:]]
        for w,t in W:
            no[w]+=1
            if (w,t) not in seen:seen.add((w,t));out.setdefault(w,[]).append((no[w],t,road))
    return out
if __name__=='__main__':
    for w,v in lines().items():print(w,len(v),sum(len(t) for _,t,_ in v))
