/* For one edge s->t, rank words w by the cheapest set of existing entries whose deletion
   lets w enter without leaving the current relation R. Prints "gain cost w k e1s e1t e1w ...". */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define W 15
#define FULL 0x7fff
#define NS 16
static int n; static unsigned char R[NS*NS*NS];
static int occN[1<<W], *occS[1<<W], *occT[1<<W], occCap[1<<W];
static int lsN[NS][NS], *ls[NS][NS], lsCap[NS][NS];
static unsigned char has[NS][NS][1<<W], forb[NS][NS][1<<W];
static int tri(int a,int b,int c){return (a*n+b)*n+c;}
static void addocc(int w,int s,int t){ if(occN[w]==occCap[w]){occCap[w]=occCap[w]?2*occCap[w]:4;
  occS[w]=realloc(occS[w],occCap[w]*sizeof(int)); occT[w]=realloc(occT[w],occCap[w]*sizeof(int));}
  occS[w][occN[w]]=s; occT[w][occN[w]]=t; occN[w]++; }
static void addls(int s,int t,int w){ if(lsN[s][t]==lsCap[s][t]){lsCap[s][t]=lsCap[s][t]?2*lsCap[s][t]:8;
  ls[s][t]=realloc(ls[s][t],lsCap[s][t]*sizeof(int));} ls[s][t][lsN[s][t]++]=w; has[s][t][w]=1; }
static int is011(int u){ int a=u/(n*n),b=(u/n)%n,c=u%n; int z=(a==0)+(b==0)+(c==0), o=(a==1)+(b==1)+(c==1); return z==1&&o==2; }
static int conflict(int s1,int s2,int s3,int t1,int t2,int t3){
  if(!R[tri(s1,s2,s3)]) return 0; int d=tri(t1,t2,t3);
  return (t1==t2&&t2==t3) || is011(d) || !R[d]; }
typedef struct {int a,b;} Pr; /* entry ids; a==b means single */
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int nt,ne;
  if(fscanf(f,"%d %d",&n,&nt)!=2) return 2;
  for(int i=0;i<nt;i++){int a,b,c; if(fscanf(f,"%d %d %d",&a,&b,&c)!=3) return 2; R[tri(a,b,c)]=1;}
  if(fscanf(f,"%d",&ne)!=1) return 2;
  for(int e=0;e<ne;e++){ int s,t,c; if(fscanf(f,"%d %d %d",&s,&t,&c)!=3) return 2;
    for(int k=0;k<c;k++){int w; if(fscanf(f,"%d",&w)!=1) return 2; addls(s,t,w); addocc(w,s,t);} }
  fclose(f);
  int S=atoi(argv[2]), Tt=atoi(argv[3]); int maxcost_k=atoi(argv[4]);
  if(argc>5){ FILE*g=fopen(argv[5],"r"); int a,b,c; while(fscanf(g,"%d %d %d",&a,&b,&c)==3) if(a<n&&b<n) forb[a][b][c]=1; fclose(g); }
  double l[NS],v[NS];
  for(int i=0;i<n;i++) l[i]=v[i]=1;
  for(int it=0;it<5000;it++){ double nv[NS]={0},nl[NS]={0},sv=0,sl=0;
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){nv[i]+=lsN[i][j]*v[j]; nl[j]+=l[i]*lsN[i][j];}
    for(int i=0;i<n;i++){sv+=nv[i]; sl+=nl[i];} for(int i=0;i<n;i++){v[i]=nv[i]/sv; l[i]=nl[i]/sl;} }
  double lv=0; for(int i=0;i<n;i++) lv+=l[i]*v[i];
  /* entry ids: encode (s,t,w) as s*n*32768 + t*32768 + w */
  Pr *P=malloc(sizeof(Pr)*400000); 
  for(int w=0;w<(1<<W);w++){
    if(has[S][Tt][w]||forb[S][Tt][w]) continue;
    int np=0, overflow=0;
    for(int s2=0;s2<n&&!overflow;s2++)for(int t2=0;t2<n&&!overflow;t2++){
      int cnt=lsN[s2][t2]+((s2==S&&t2==Tt)?1:0);
      for(int j=0;j<cnt&&!overflow;j++){ int y=(j<lsN[s2][t2])?ls[s2][t2][j]:w; int yc=(j>=lsN[s2][t2]);
        int base=w&y, fr=FULL&~(w|y), sub=fr;
        while(1){ int z=base|sub; int k0=occN[z];
          for(int k=0;k<k0;k++){ int s3=occS[z][k],t3=occT[z][k];
            int zc=(z==w&&s3==S&&t3==Tt);
            if(yc&&zc) continue; /* identical or (w,w,w') handled below via perms */
            /* check all orderings' conflicts: conflict is symmetric under simultaneous perms */
            int c= conflict(S,s2,s3,Tt,t2,t3);
            if(!c) continue;
            int ida = yc? -1 : (s2*n+t2)*32768+y; int idb = zc? -1 : (s3*n+t3)*32768+z;
            if(ida<0) ida=idb; if(idb<0) idb=ida;
            if(np<400000) { P[np].a=ida<idb?ida:idb; P[np].b=ida<idb?idb:ida; np++; } else overflow=1; }
          if(!sub) break; sub=(sub-1)&fr; } } }
    if(overflow) continue;
    /* greedy hitting set: singles first, then the cheaper end */
    int del[64], nd=0; double cost=0; int fail=0;
    for(int i=0;i<np&&!fail;i++){ int hit=0; for(int d=0;d<nd;d++) if(del[d]==P[i].a||del[d]==P[i].b){hit=1;break;}
      if(hit) continue;
      int pick;
      if(P[i].a==P[i].b) pick=P[i].a; else {
        int sa=P[i].a/32768, sb=P[i].b/32768;
        double ca=l[sa/n]*v[sa%n], cb=l[sb/n]*v[sb%n]; pick = ca<=cb? P[i].a : P[i].b; }
      if(nd>=maxcost_k){fail=1;break;}
      del[nd++]=pick; int e=pick/32768; cost+=l[e/n]*v[e%n]; }
    if(fail) continue;
    double gain=l[S]*v[Tt];
    if(gain-cost<=0) continue;
    printf("%.6e %.6e %d %d", gain/lv, cost/lv, w, nd);
    for(int d=0;d<nd;d++){ int e=del[d]/32768; printf(" %d %d %d", e/n, e%n, del[d]%32768); }
    printf("\n"); }
  return 0; }
