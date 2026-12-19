import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from closure import closure, write, read
up=os.environ['UPSTREAM'].rstrip('/')+'/'  # directory holding du.txt, wright.txt and kir/
n,E=read(sys.argv[1]); _,du=read(up+'du.txt'); _,wr=read(up+'wright.txt'); _,gu=read(sys.argv[2])
kir=set()
for f in range(16):
    s,a=divmod(f,4)
    kir|={(s,a,int(l)) for l in open(up+f'kir/{f}.txt') if l.strip()}
dus={(s,a,w) for (s,a),ws in du.items() for w in ws}; wrs={(s,a,w) for (s,a),ws in wr.items() for w in ws}
gus={(s,a,w) for (s,a),ws in gu.items() for w in ws}
gmap=[0,1,2,3,4,6,7,8]
drop_gupta = sys.argv[4]=='1'
removed=0
for (s,a),ws in E.items():
    if s<8 and a<8:
        for w in list(ws):
            g=(gmap[s],gmap[a],w)
            if g in kir and gmap[s]==s and gmap[a]==a: continue
            if g in dus or g in wrs or (drop_gupta and g in gus):
                ws.discard(w); removed+=1
print('removed',removed,'left',sum(map(len,E.values())))
rel,ok,b=closure(n,{e:w for e,w in E.items() if w})
print('valid',ok,'triples',len(rel))
write(sys.argv[3],n,rel,E)
