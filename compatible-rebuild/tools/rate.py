import sys, numpy as np
def load(p):
    t=open(p).read().split('\n'); i=0
    n=int(t[i]); i+=1; nt=int(t[i]); i+=1; i+=nt
    ne=int(t[i]); i+=1; E={}
    for _ in range(ne):
        r=list(map(int,t[i].split())); i+=1
        E[(r[0],r[1])]=r[3:]
    return n,E
def rate(n,E,keep):
    M=np.zeros((n,n))
    for (s,a),ws in E.items():
        if s in keep and a in keep: M[s,a]=len(ws)
    return max(abs(np.linalg.eigvals(M)))**(1/15)
n,E=load(sys.argv[1])
for m in range(2,n+1): print(m, '%.15f'%rate(n,E,set(range(m))))
