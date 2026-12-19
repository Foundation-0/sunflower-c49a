"""Drop states outside the reachable relation, renumber, apply optional insertions, recompute closure."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from closure import closure, write, read
n,E=read(sys.argv[1])
E={e:set(w) for e,w in E.items()}
if len(sys.argv)>3:
    for l in open(sys.argv[3]):
        s,t,w=map(int,l.split()); E.setdefault((s,t),set()).add(w)
rel,ok,bad=closure(n,{e:w for e,w in E.items() if w})
if not ok: sys.exit('INVALID: bad=%d 011=%s'%(len(bad),(0,1,1) in rel))
import os
live=sorted({x for t in rel for x in t}) if os.environ.get('KEEP')!='1' else list(range(n)); ren={v:i for i,v in enumerate(live)}
E2={(ren[s],ren[t]):w for (s,t),w in E.items() if s in ren and t in ren and w}
rel2,ok,_=closure(len(live),E2)
assert ok and (os.environ.get('KEEP')=='1' or all((i,i,i) in rel2 for i in range(len(live))))
write(sys.argv[2],len(live),rel2,E2)
print('states',len(live),'triples',len(rel2),'entries',sum(map(len,E2.values())),'dropped states',[v for v in range(n) if v not in ren])
