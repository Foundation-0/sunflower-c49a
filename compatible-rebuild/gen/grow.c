/* Greedy insertion of 15-bit words into a three-sunflower-free walk,
   letting the reachable relation grow when the layer and end conditions survive.
   Usage: grow in.txt out_insertions.txt [maxaccept]
   Input format: n, #triples, triples, #edges, rows "s t count words...". */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define W 15
#define FULL 0x7fff
#define NS 16
static int n, NT;
static unsigned char R[NS*NS*NS], bad[NS*NS*NS];
static unsigned long long *arcs; static int AW; /* arcs[src*AW + dst/64] */
static int occN[1<<W], *occS[1<<W], *occT[1<<W], occCap[1<<W];
static int lsN[NS][NS], *ls[NS][NS], lsCap[NS][NS];
static unsigned char has[NS][NS][1<<W];
static int tern[1<<W], P3[W+1];
static unsigned char *T;
static int tri(int a,int b,int c){return (a*n+b)*n+c;}
static void addocc(int w,int s,int t){ if(occN[w]==occCap[w]){occCap[w]=occCap[w]?2*occCap[w]:4;
  occS[w]=realloc(occS[w],occCap[w]*sizeof(int)); occT[w]=realloc(occT[w],occCap[w]*sizeof(int));}
  occS[w][occN[w]]=s; occT[w][occN[w]]=t; occN[w]++; }
static void addls(int s,int t,int w){ if(lsN[s][t]==lsCap[s][t]){lsCap[s][t]=lsCap[s][t]?2*lsCap[s][t]:8;
  ls[s][t]=realloc(ls[s][t],lsCap[s][t]*sizeof(int));} ls[s][t][lsN[s][t]++]=w; has[s][t][w]=1; }
static int is011(int u){ int a=u/(n*n),b=(u/n)%n,c=u%n; int z=(a==0)+(b==0)+(c==0), o=(a==1)+(b==1)+(c==1); return z==1&&o==2; }
static void setarc(int s,int d){ arcs[(size_t)s*AW+d/64]|=1ULL<<(d%64); }
static void addperm(int a,int b,int c,int x,int y,int z,int isbad,void(*f)(int,int,int)){
  int S[6][3]={{a,b,c},{a,c,b},{b,a,c},{b,c,a},{c,a,b},{c,b,a}}, D[6][3]={{x,y,z},{x,z,y},{y,x,z},{y,z,x},{z,x,y},{z,y,x}};
  for(int k=0;k<6;k++) f(tri(S[k][0],S[k][1],S[k][2]),tri(D[k][0],D[k][1],D[k][2]),isbad); }
static void oldarc(int s,int d,int b){ setarc(s,d); if(b) bad[s]=1; }
/* candidate arc buffer */
static int *cs,*cd,*cb,cn,ccap;
static void candarc(int s,int d,int b){ if(cn==ccap){ccap=ccap?2*ccap:1<<16; cs=realloc(cs,ccap*4); cd=realloc(cd,ccap*4); cb=realloc(cb,ccap*4);} cs[cn]=s;cd[cn]=d;cb[cn]=b;cn++; }
static int *head,*nxt;
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int nt,ne;
  if(fscanf(f,"%d %d",&n,&nt)!=2) return 2; NT=n*n*n; AW=(NT+63)/64;
  for(int i=0;i<nt;i++){int a,b,c; if(fscanf(f,"%d %d %d",&a,&b,&c)!=3) return 2; R[tri(a,b,c)]=1;}
  if(fscanf(f,"%d",&ne)!=1) return 2;
  for(int e=0;e<ne;e++){ int s,t,c; if(fscanf(f,"%d %d %d",&s,&t,&c)!=3) return 2;
    for(int k=0;k<c;k++){int w; if(fscanf(f,"%d",&w)!=1) return 2; addls(s,t,w); addocc(w,s,t);} }
  fclose(f);
  int maxacc = argc>3? atoi(argv[3]) : 1<<30;
  int maxgrow = argc>4? atoi(argv[4]) : 1<<30;
  static unsigned char forb[NS][NS][1<<W];
  if(argc>5){ FILE*g=fopen(argv[5],"r"); int a,b,c; while(fscanf(g,"%d %d %d",&a,&b,&c)==3) if(a<n&&b<n) forb[a][b][c]=1; fclose(g); }
  arcs=calloc((size_t)NT*AW,8);
  head=malloc(NT*sizeof(int)); for(int i=0;i<NT;i++) head[i]=-1;
  /* old arcs from all ordered entry pairs */
  for(int s1=0;s1<n;s1++)for(int t1=0;t1<n;t1++)for(int i=0;i<lsN[s1][t1];i++){ int x=ls[s1][t1][i];
    for(int s2=0;s2<n;s2++)for(int t2=0;t2<n;t2++)for(int j=0;j<lsN[s2][t2];j++){ int y=ls[s2][t2][j];
      int base=x&y, fr=FULL&~(x|y), sub=fr;
      while(1){ int z=base|sub; for(int k=0;k<occN[z];k++){ int s3=occS[z][k],t3=occT[z][k];
          int same = (s1==s2&&s2==s3&&t1==t2&&t2==t3&&x==y&&y==z);
          int b = (t1==t2&&t2==t3) && !same;
          oldarc(tri(s1,s2,s3),tri(t1,t2,t3),b); }
        if(!sub) break; sub=(sub-1)&fr; } } }
  /* sanity: R closed and clean */
  for(int u=0;u<NT;u++) if(R[u]){ if(bad[u]||is011(u)){fprintf(stderr,"input invalid\n");return 3;}
    for(int d=0;d<NT;d++) if((arcs[(size_t)u*AW+d/64]>>(d%64)&1)&&!R[d]){fprintf(stderr,"input not closed\n");return 3;} }
  P3[0]=1; for(int p=1;p<=W;p++) P3[p]=3*P3[p-1];
  for(int m=0;m<(1<<W);m++){ int s=0; for(int p=0;p<W;p++) if(m>>p&1) s+=P3[p]; tern[m]=s; }
  T=malloc(P3[W]);
  /* Perron weights */
  double l[NS],v[NS];
  for(int i=0;i<n;i++) l[i]=v[i]=1;
  for(int it=0;it<5000;it++){ double nv[NS]={0},nl[NS]={0},sv=0,sl=0;
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){nv[i]+=lsN[i][j]*v[j]; nl[j]+=l[i]*lsN[i][j];}
    for(int i=0;i<n;i++){sv+=nv[i]; sl+=nl[i];} for(int i=0;i<n;i++){v[i]=nv[i]/sv; l[i]=nl[i]/sl;} }
  /* edges ordered by weight */
  int order[NS*NS]; double wt[NS*NS]; int no=0;
  for(int s=0;s<n;s++)for(int t=0;t<n;t++){ if(l[s]<=0||v[t]<=0) continue; wt[no]=l[s]*v[t]; order[no++]=s*n+t; }
  for(int i=1;i<no;i++){int o=order[i]; double x=wt[i]; int j=i; while(j>0&&(wt[j-1]<x||(wt[j-1]==x&&order[j-1]>o))){wt[j]=wt[j-1];order[j]=order[j-1];j--;} wt[j]=x;order[j]=o;}
  FILE*out=fopen(argv[2],"w"); int nacc=0; long nev=0;
  int *queue=malloc(NT*sizeof(int)); unsigned char *Nn=calloc(NT,1);
  static unsigned char S[1<<W];
  for(int oi=0;oi<no&&nacc<maxacc;oi++){ int s=order[oi]/n, t=order[oi]%n;
    /* hard prefilter: arcs from current R sources that must fail */
    memset(T,0,P3[W]); memset(S,0,sizeof S);
    for(int s2=0;s2<n;s2++)for(int t2=0;t2<n;t2++) for(int s3=0;s3<n;s3++)for(int t3=0;t3<n;t3++){
      if(!R[tri(s,s2,s3)]) continue; int d=tri(t,t2,t3);
      if(!((t==t2&&t2==t3)||is011(d)||(!R[d]&&bad[d]))) continue;
      if(s2*n+t2 > s3*n+t3) continue;
      for(int i=0;i<lsN[s2][t2];i++){ int y=ls[s2][t2][i];
        for(int k=(s2==s3&&t2==t3?i:0);k<lsN[s3][t3];k++){ int z=ls[s3][t3][k];
          T[tern[y&z]+2*tern[FULL&~(y|z)]]=1; } } }
    for(int p=0;p<W;p++){ int q=P3[p];
      for(int b=0;b<P3[W];b+=3*q) for(int r=0;r<q;r++){ int idx=b+2*q+r; if(T[idx]){ T[idx-2*q]=1; T[idx-q]=1; } } }
    for(int s2=0;s2<n;s2++)for(int t2=0;t2<n;t2++){ if(!R[tri(s,s,s2)]) continue; int d=tri(t,t,t2);
      if(!(t2==t||is011(d)||(!R[d]&&bad[d]))) continue;
      for(int i=0;i<lsN[s2][t2];i++) S[ls[s2][t2][i]]=1; }
    for(int p=0;p<W;p++) for(int m=0;m<(1<<W);m++) if((m>>p&1)&&S[m]) S[m^(1<<p)]=1;
    int acc_edge=0;
    for(int w=0;w<(1<<W)&&nacc<maxacc;w++){
      if(has[s][t][w]||forb[s][t][w]||S[w]||T[tern[w]]) continue;
      nev++;
      addocc(w,s,t); cn=0;
      /* triples (c, y, z): y over all entries and c itself, z over occurrences */
      for(int s2=0;s2<n;s2++)for(int t2=0;t2<n;t2++){ int cnt=lsN[s2][t2]+((s2==s&&t2==t)?1:0);
        for(int j=0;j<cnt;j++){ int y=(j<lsN[s2][t2])?ls[s2][t2][j]:w; int yc=(j>=lsN[s2][t2]);
          int base=w&y, fr=FULL&~(w|y), sub=fr;
          while(1){ int z=base|sub; for(int k=0;k<occN[z];k++){ int s3=occS[z][k],t3=occT[z][k];
              int zc=(z==w&&s3==s&&t3==t);
              int b=(t==t2&&t2==t3)&&!(yc&&zc);
              addperm(s,s2,s3,t,t2,t3,b,candarc); }
            if(!sub) break; sub=(sub-1)&fr; } } }
      /* index candidate arcs by source */
      for(int i=0;i<cn;i++){ nxt=realloc(nxt,ccap*sizeof(int)); break; }
      for(int i=0;i<cn;i++){ nxt[i]=head[cs[i]]; head[cs[i]]=i; }
      int ok=1, qn=0;
      for(int i=0;i<cn&&ok;i++){ if(!R[cs[i]]) continue; if(cb[i]) ok=0; else if(!R[cd[i]]&&!Nn[cd[i]]){Nn[cd[i]]=1;queue[qn++]=cd[i];} }
      for(int qi=0;qi<qn&&ok;qi++){ int u=queue[qi];
        if(is011(u)||bad[u]){ok=0;break;}
        for(int i=head[u];i>=0;i=nxt[i]){ if(cb[i]){ok=0;break;} int d=cd[i]; if(!R[d]&&!Nn[d]){Nn[d]=1;queue[qn++]=d;} }
        if(!ok) break;
        for(int wd=0;wd<AW;wd++){ unsigned long long m=arcs[(size_t)u*AW+wd]; while(m){ int d=wd*64+__builtin_ctzll(m); m&=m-1;
            if(!R[d]&&!Nn[d]){Nn[d]=1;queue[qn++]=d;} } } }
      for(int i=0;i<cn;i++) head[cs[i]]=-1;
      if(qn>maxgrow) ok=0;
      if(ok){ for(int qi=0;qi<qn;qi++) R[queue[qi]]=1;
        for(int i=0;i<cn;i++) oldarc(cs[i],cd[i],cb[i]);
        addls(s,t,w); nacc++; acc_edge++; fprintf(out,"%d %d %d\n",s,t,w); fflush(out);
        if(qn) { /* relation grew: later prefilters must be rebuilt for this edge */ }
      } else occN[w]--;
      for(int qi=0;qi<qn;qi++) Nn[queue[qi]]=0;
    }
    if(acc_edge) fprintf(stderr,"edge %d->%d accepted %d (total %d, evaluated %ld)\n",s,t,acc_edge,nacc,nev);
  }
  fclose(out); int rs=0; for(int u=0;u<NT;u++) rs+=R[u];
  fprintf(stderr,"accepted %d evaluated %ld relation %d\n",nacc,nev,rs); return 0; }
