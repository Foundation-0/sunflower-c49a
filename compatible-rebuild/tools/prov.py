import os, sys
def load(p):
    t=open(p).read().split('\n'); i=0
    n=int(t[i]); i+=1; nt=int(t[i]); i+=1; i+=nt
    ne=int(t[i]); i+=1; E=set()
    for _ in range(ne):
        r=list(map(int,t[i].split())); i+=1
        s,a,c=r[:3]; assert len(r)==3+c
        for w in r[3:]: E.add((s,a,w))
    return n,E
up=os.environ['UPSTREAM'].rstrip('/')+'/'  # directory holding du.txt, wright.txt and kir/
_,ours=load(sys.argv[1]); _,gup=load(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','gupta.txt'))
_,du=load(up+'du.txt'); _,wr=load(up+'wright.txt')
kir=set()
for f in range(16):
    s,a=divmod(f,4)
    for l in open(up+f'kir/{f}.txt'):
        if l.strip(): kir.add((s,a,int(l)))
gmap=[0,1,2,3,4,6,7,8]  # our state k<8 -> gupta state
cats={}
for (s,a,w) in ours:
    if s<8 and a<8:
        g=(gmap[s],gmap[a],w)
        if g in kir and (s,a)==(gmap[s],gmap[a]): c='kirschenman(MIT/CC0)'
        elif g in du: c='du(NC-SA)'
        elif g in wr: c='wright(NC-SA)'
        elif g in gup: c='gupta-new(CC0 claim)'
        else: c='ours(8-state exchange)'
    else: c='ours(new states 8..14)'
    cats[c]=cats.get(c,0)+1
print(len(ours),cats)
print('kir entries',len(kir),'kir in du',len(kir&du))
