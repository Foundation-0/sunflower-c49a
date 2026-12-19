/* Greedy relation-preserving insertion of 15-bit words into a sunflower walk.
   Reads an automaton (n, relation, edges) and writes accepted insertions "s t w". */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define W 15
#define FULL 0x7fff
#define NS 16
static int n, inR[NS][NS][NS];
static int ne, es[NS*NS], et[NS*NS], ecnt[NS*NS], *ew[NS*NS], eid[NS][NS];
static int tern[1<<W];
static unsigned char *T;
static int P3[W+1];
typedef struct { int s,t,w; double wt; } Cand;
static int cmpc(const void*a,const void*b){const Cand*x=a,*y=b; if(x->wt!=y->wt) return x->wt<y->wt?1:-1;
  if(x->s!=y->s) return x->s-y->s; if(x->t!=y->t) return x->t-y->t; return x->w-y->w;}
/* occurrence lists of words: existing + accepted */
static int occN[1<<W], *occS[1<<W], *occT[1<<W], occCap[1<<W];
static void addocc(int w,int s,int t){ if(occN[w]==occCap[w]){occCap[w]=occCap[w]?2*occCap[w]:4;
  occS[w]=realloc(occS[w],occCap[w]*sizeof(int)); occT[w]=realloc(occT[w],occCap[w]*sizeof(int));}
  occS[w][occN[w]]=s; occT[w][occN[w]]=t; occN[w]++; }
static unsigned char has[NS][NS][(1<<W)/8+1];
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int nt; if(fscanf(f,"%d %d",&n,&nt)!=2) return 2;
  for(int i=0;i<nt;i++){int a,b,c; if(fscanf(f,"%d %d %d",&a,&b,&c)!=3) return 2; inR[a][b][c]=1;}
  for(int a=0;a<NS;a++)for(int b=0;b<NS;b++) eid[a][b]=-1;
  if(fscanf(f,"%d",&ne)!=1) return 2;
  for(int e=0;e<ne;e++){ if(fscanf(f,"%d %d %d",&es[e],&et[e],&ecnt[e])!=3) return 2; ew[e]=malloc(ecnt[e]*sizeof(int));
    eid[es[e]][et[e]]=e; for(int k=0;k<ecnt[e];k++){ if(fscanf(f,"%d",&ew[e][k])!=1) return 2;
      addocc(ew[e][k],es[e],et[e]); has[es[e]][et[e]][ew[e][k]>>3]|=1<<(ew[e][k]&7);} }
  fclose(f);
  int maxcand = argc>3? atoi(argv[3]) : 1000000000;
  /* Perron vectors */
  double M[NS][NS]={{0}}, l[NS], v[NS];
  for(int e=0;e<ne;e++) M[es[e]][et[e]]=ecnt[e];
  for(int i=0;i<n;i++) l[i]=v[i]=1;
  for(int it=0;it<3000;it++){ double nv[NS]={0},nl[NS]={0},sv=0,sl=0;
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){nv[i]+=M[i][j]*v[j]; nl[j]+=l[i]*M[i][j];}
    for(int i=0;i<n;i++){sv+=nv[i]; sl+=nl[i];} for(int i=0;i<n;i++){v[i]=nv[i]/sv; l[i]=nl[i]/sl;} }
  P3[0]=1; for(int p=1;p<=W;p++) P3[p]=3*P3[p-1];
  for(int m=0;m<(1<<W);m++){ int s=0; for(int p=0;p<W;p++) if(m>>p&1) s+=P3[p]; tern[m]=s; }
  T=malloc(P3[W]);
  Cand*C=NULL; size_t nc=0,cc=0;
  for(int s=0;s<n;s++) for(int t=0;t<n;t++){
    /* is any source triple with s first in R? */
    memset(T,0,P3[W]);
    for(int e2=0;e2<ne;e2++) for(int e3=e2;e3<ne;e3++){
      int s2=es[e2],s3=es[e3],t2=et[e2],t3=et[e3];
      if(!inR[s][s2][s3]) continue;
      if(inR[t][t2][t3] && !(t==t2&&t2==t3)) continue;
      for(int i=0;i<ecnt[e2];i++){ int y=ew[e2][i];
        for(int k=(e3==e2?i:0);k<ecnt[e3];k++){ int z=ew[e3][k];
          T[tern[y&z]+2*tern[FULL&~(y|z)]]=1; } } }
    for(int p=0;p<W;p++){ int q=P3[p];
      for(int b=0;b<P3[W];b+=3*q) for(int r=0;r<q;r++){ int idx=b+2*q+r; if(T[idx]){ T[idx-2*q]=1; T[idx-q]=1; } } }
    static unsigned char S[1<<W];
    memset(S,0,sizeof S);
    for(int e2=0;e2<ne;e2++){ int s2=es[e2],t2=et[e2];
      if(!inR[s][s][s2]) continue;
      if(inR[t][t][t2] && t2!=t) continue;
      for(int i=0;i<ecnt[e2];i++) S[ew[e2][i]]=1; }
    for(int p=0;p<W;p++) for(int m=0;m<(1<<W);m++) if((m>>p&1)&&S[m]) S[m^(1<<p)]=1;
    for(int w=0;w<(1<<W);w++){
      if(S[w]||T[tern[w]]||(has[s][t][w>>3]>>(w&7)&1)) continue;
      if(nc==cc){cc=cc?2*cc:1024;C=realloc(C,cc*sizeof(Cand));}
      C[nc].s=s;C[nc].t=t;C[nc].w=w;C[nc].wt=l[s]*v[t]; nc++; }
    if(t==n-1) fprintf(stderr,"row %d candidates so far %zu\n",s,nc);
  }
  qsort(C,nc,sizeof(Cand),cmpc);
  int *As=malloc(nc*sizeof(int)),*At=malloc(nc*sizeof(int)),*Aw=malloc(nc*sizeof(int)); int na=0;
  FILE*o=fopen(argv[2],"w");
  for(size_t ci=0;ci<nc && ci<(size_t)maxcand;ci++){ int s=C[ci].s,t=C[ci].t,w=C[ci].w,ok=1;
    if(has[s][t][w>>3]>>(w&7)&1) continue;
    addocc(w,s,t); /* tentatively include c for lookups */
    for(int a=0;a<na&&ok;a++){ int s1=As[a],t1=At[a],w1=Aw[a];
      int base=w&w1, fr=FULL&~(w|w1), sub=fr;
      while(1){ int z=base|sub;
        for(int k=0;k<occN[z]&&ok;k++){ int s3=occS[z][k],t3=occT[z][k];
          if(!inR[s][s1][s3]) continue;
          if(!inR[t][t1][t3] || (t==t1&&t1==t3)) ok=0; }
        if(!ok||sub==0) break; sub=(sub-1)&fr; } }
    if(!ok){ occN[w]--; continue; }
    As[na]=s;At[na]=t;Aw[na]=w;na++; has[s][t][w>>3]|=1<<(w&7);
    fprintf(o,"%d %d %d\n",s,t,w); }
  fclose(o); fprintf(stderr,"candidates %zu accepted %d\n",nc,na); return 0; }
