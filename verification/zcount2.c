/* Exact Z(n,k): number of equal-weight pairs (s,t), |s|=|t|=k, with T_n(s,t)=0. No certificate families.
   Fixed s: the feasible t are the bases of a matroid (deficit sets of flows that saturate every column capacity 2-s(v)).
   DFS over t in increasing order keeps such a flow; one residual search from the last free deficit decides all
   possible last elements at once. A dependent prefix makes all its extensions forbidden.
   s runs over orbit representatives of the 6n^2 affine symmetries (translations and the S3 permuting {0,e1,e2}).
   usage: zcount K lo hi chunk   (hi=0: all)      zcount K S list < masks : per-s counts, no symmetry */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#ifndef M
#define M 6
#endif
#define N (M*M)
typedef uint64_t u64;
static int NB[N][3],IN[N][3]; static u64 NBM[N], RN[N]; static u64 C[65][65];
#define CT __builtin_ctzll
#define PC __builtin_popcountll
typedef struct{ u64 un[N]; /* unused edges of u, as v mask */ u64 us[N]; /* users of v, as u mask */ } FL;
/* u's flow = 3 - popcount(un[u]) ; deficits are tracked separately */
static inline void flip(FL*f,int u,int v){ f->un[u]^=1ULL<<v; f->us[v]^=1ULL<<u; }
/* u-set reachable from the sources by residual paths; a reached u can take over the deficit if its flow is >=1 along the path */
static inline u64 reach(const FL*f,u64 src){ u64 A=src,V=0,todo=src; while(todo){ u64 nv=0; while(todo){int u=CT(todo);todo&=todo-1;nv|=f->un[u];} nv&=~V; V|=nv; u64 nu=0; while(nv){int v=CT(nv);nv&=nv-1;nu|=f->us[v];} todo=nu&~A; A|=todo; } return A; }
/* move one deficit from some source in src to p; returns the source or -1 */
static int move(FL*f,u64 src,int p){ int pu[N],pv[N]; u64 A=src,V=0; int q[N],h=0,t=0; u64 x=src; while(x){q[t++]=CT(x);x&=x-1;}
  while(h<t){int u=q[h++]; u64 nv=f->un[u]&~V; V|=nv; while(nv){int v=CT(nv);nv&=nv-1; u64 nu=f->us[v]&~A; A|=nu; while(nu){int w=CT(nu);nu&=nu-1;pu[w]=u;pv[w]=v;
      if(w==p){ int c=p; while(!((src>>c)&1)){int a=pu[c],b=pv[c];flip(f,c,b);flip(f,a,b);c=a;} return c; } q[t++]=w;}}}
  return -1; }
#if M<=6
/* Two free deficits left. Elements p,q are dependent iff one residual edge (or source arc) separates both from the sources
   (Menger), so classes = common top edge-dominator. Each lattice edge has one residual direction, giving < 128 edge ids. */
typedef unsigned __int128 u128;
static u64 last2(const FL*f,int u0,int u1,u64 allow){
  const u128 ONE=1; u128 DU[N],DV[N]; u64 A=(1ULL<<u0)|(1ULL<<u1),V=0; int q[2*N],t=0; q[t++]=u0; if(u1!=u0)q[t++]=u1;
  for(int h=0;h<t;h++){int x=q[h]; if(x<N){u64 z=f->un[x]&~V;V|=z;while(z){q[t++]=N+CT(z);z&=z-1;}} else {u64 z=f->us[x-N]&~A;A|=z;while(z){q[t++]=CT(z);z&=z-1;}}}
  for(int i=0;i<N;i++)DU[i]=DV[i]=~(u128)0;
  if(u0==u1)DU[u0]=0; else {DU[u0]=ONE<<126;DU[u1]=ONE<<127;}
  for(int ch=1;ch;){ch=0; for(int h=0;h<t;h++){int x=q[h]; if(x<N){ u128 d=DU[x]; for(int e=0;e<3;e++){int v=NB[x][e]; if(!((f->un[x]>>v)&1)&&((V>>v)&1)) d&=DV[v]|(ONE<<(3*x+e));} if(d!=DU[x]){DU[x]=d;ch=1;} }
      else { int v=x-N; u128 d=DV[v]; for(int e=0;e<3;e++){int u=IN[v][e]; if(((f->un[u]>>v)&1)&&((A>>u)&1)) d&=DU[u]|(ONE<<(3*u+e));} if(d!=DV[v]){DV[v]=d;ch=1;} } } }
  int na=PC(allow),nl=PC(allow&A); u64 bad=C[na][2]-C[nl][2];
  for(u64 a=allow&A;a;){ int p=CT(a); u64 cl=1ULL<<p; a&=a-1; for(u64 b=a;b;b&=b-1){int r=CT(b); if(DU[p]&DU[r])cl|=1ULL<<r;} bad+=C[PC(cl)][2]; a&=~cl; }
  return bad; }
#endif
/* def[]: movable deficits (vertices, possibly repeated), nd of them; P: chosen prefix; returns number of forbidden completions */
static u64 dfs(const FL*f,const int*def,int nd,int last){
  u64 allow = last>=N-1?0: (~0ULL>>(64-N)) & ~((1ULL<<(last+1))-1);
  if(nd==1){ u64 r=reach(f,1ULL<<def[0]); return PC(allow&~r); }
#if M<=6
  if(nd==2) return last2(f,def[0],def[1],allow);
#endif
  u64 bad=0,src=0; for(int i=0;i<nd;i++)src|=1ULL<<def[i];
  u64 R=reach(f,src);
  for(u64 a=allow;a;a&=a-1){ int p=CT(a); int rest=N-1-p; if(rest<nd-1)break;
    if(!((R>>p)&1)){ bad+=C[rest][nd-1]; continue; }
    int d2[N]; 
    if((src>>p)&1){ int j=0,sk=0; for(int i=0;i<nd;i++){ if(!sk&&def[i]==p){sk=1;continue;} d2[j++]=def[i]; } bad+=dfs(f,d2,nd-1,p); }
    else { FL g=*f; int s0=move(&g,src,p); int j=0,sk=0; for(int i=0;i<nd;i++){ if(!sk&&def[i]==s0){sk=1;continue;} d2[j++]=def[i]; } bad+=dfs(&g,d2,nd-1,p); }
  }
  return bad; }
/* saturate every v with capacity 2-s(v), each u at most 2 */
static int aug(FL*f,int*fl,int v,u64*seen){ /* give v one more unit */
  for(int e=0;e<3;e++){ int x=v/M,y=v%M; int u= e==0?v: e==1?((x+M-1)%M)*M+y : x*M+(y+M-1)%M; if(!((f->un[u]>>v)&1)||((*seen>>u)&1))continue; *seen|=1ULL<<u;
    if(fl[u]<2){flip(f,u,v);fl[u]++;return 1;}
    for(int g=0;g<3;g++){int w=NB[u][g]; if(w==v||((f->un[u]>>w)&1))continue; flip(f,u,w); if(aug(f,fl,w,seen)){flip(f,u,v);return 1;} flip(f,u,w);} }
  return 0; }
static u64 forb(u64 s,int K){ FL f; int fl[N]={0}; for(int u=0;u<N;u++)f.un[u]=NBM[u]; memset(f.us,0,sizeof f.us);
  for(int v=0;v<N;v++) for(int c=2-(int)((s>>v)&1);c--;){ u64 seen=0; if(!aug(&f,fl,v,&seen)) return C[N][K]; }
  int def[N*2],nd=0; for(int u=0;u<N;u++)for(int c=fl[u];c<2;c++)def[nd++]=u;
  if(nd!=K){fprintf(stderr,"deficit %d\n",nd);exit(3);} return dfs(&f,def,nd,-1); }
static u64 T[6*N][8][256]; static int nG;
static inline u64 img(int g,u64 m){ u64 r=0; for(int i=0;m;i++,m>>=8) r|=T[g][i][m&255]; return r; }
int main(int c,char**v){ int K=atoi(v[1]);
  for(int i=0;i<65;i++){C[i][0]=1;for(int j=1;j<65;j++)C[i][j]=i?C[i-1][j-1]+C[i-1][j]:0;}
  for(int u=0;u<N;u++){int x=u/M,y=u%M;NB[u][0]=u;NB[u][1]=((x+1)%M)*M+y;NB[u][2]=x*M+(y+1)%M;IN[u][0]=u;IN[u][1]=((x+M-1)%M)*M+y;IN[u][2]=x*M+(y+M-1)%M;NBM[u]=0;for(int e=0;e<3;e++)NBM[u]|=1ULL<<NB[u][e];}
  if(v[2][0]=='S'){ unsigned long long m; u64 t=0;int n=0; while(scanf("%llu",&m)==1){u64 b=forb(m,K);t+=b;n++; if(c>3)printf("%llu %llu\n",m,(unsigned long long)b);} printf("S n=%d total=%llu\n",n,(unsigned long long)t); return 0; }
  /* affine maps permuting {0,e1,e2}, composed with translations; checked below */
  int P[3][2]={{0,0},{1,0},{0,1}}; int pm[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
  for(int q=0;q<6;q++){int*o=P[pm[q][0]],*a=P[pm[q][1]],*b=P[pm[q][2]]; int m1x=a[0]-o[0],m1y=a[1]-o[1],m2x=b[0]-o[0],m2y=b[1]-o[1];
    for(int tr=0;tr<N;tr++){ int pv[N],pu[N]; for(int i=0;i<N;i++){int x=i/M,y=i%M; int X=m1x*x+m2x*y+tr/M,Y=m1y*x+m2y*y+tr%M; pu[i]=(((X%M)+M)%M)*M+((Y%M)+M)%M; X+=o[0];Y+=o[1]; pv[i]=(((X%M)+M)%M)*M+((Y%M)+M)%M;}
      for(int u=0;u<N;u++){u64 z=0;for(int e=0;e<3;e++)z|=1ULL<<pv[NB[u][e]]; if(z!=NBM[pu[u]]){fprintf(stderr,"not a symmetry\n");return 2;}}
      for(int i=0;i<8;i++)for(int w=0;w<256;w++){u64 r=0;for(int z=0;z<8;z++)if(((w>>z)&1)&&i*8+z<N)r|=1ULL<<pv[i*8+z];T[nG][i][w]=r;} nG++; }}
  /* orbit representatives = minimal masks */
  u64 tot=C[N][K]; int nb=4096; u64 **rl=calloc(nb,sizeof*rl); int *rn=calloc(nb,4);
  #pragma omp parallel for schedule(dynamic,1)
  for(int b=0;b<nb;b++){ u64 lo=tot*b/nb,hi=tot*(b+1)/nb; if(lo==hi)continue; u64 r=lo,m=0;int x=N; for(int k=K;k>0;k--){ do x--; while(C[x][k]>r); r-=C[x][k]; m|=1ULL<<x; }
    int cap=1024;u64*L=malloc(cap*16);int n=0; for(u64 i=lo;i<hi;i++){ int st=0,ok=1; for(int g=0;g<nG;g++){u64 z=img(g,m);if(z<m){ok=0;break;}st+=z==m;} if(ok){ if(n==cap){cap*=2;L=realloc(L,cap*16UL);} L[2*n]=m;L[2*n+1]=nG/st;n++; } u64 q=m&-m,w=m+q;m=(((w^m)>>2)/q)|w; } rl[b]=L;rn[b]=n; }
  long nr=0;u64 ws=0;for(int b=0;b<nb;b++)nr+=rn[b]; u64*R=malloc((nr+1)*16);long z=0;for(int b=0;b<nb;b++){if(rn[b])memcpy(R+2*z,rl[b],rn[b]*16UL);z+=rn[b];} for(long i=0;i<nr;i++)ws+=R[2*i+1];
  printf("n=%d K=%d reps=%ld weight_sum=%llu expect=%llu %s\n",M,K,nr,(unsigned long long)ws,(unsigned long long)tot,ws==tot?"OK":"BAD");fflush(stdout); if(ws!=tot)return 4;
  long lo=c>2?atol(v[2]):0,hi=c>3?atol(v[3]):0,cs=c>4?atol(v[4]):nr; if(!hi||hi>nr)hi=nr; unsigned __int128 G=0;
  for(long a=lo;a<hi;a+=cs){long e=a+cs>hi?hi:a+cs; u64 t=0; double w0=omp_get_wtime();
    #pragma omp parallel for schedule(dynamic,1) reduction(+:t)
    for(long i=a;i<e;i++) t+=R[2*i+1]*forb(R[2*i],K);
    G+=t; printf("chunk %ld..%ld total %llu sec %.1f\n",a,e,(unsigned long long)t,omp_get_wtime()-w0);fflush(stdout);}
  printf("GRAND %llu over %ld..%ld\n",(unsigned long long)G,lo,hi); return 0; }
