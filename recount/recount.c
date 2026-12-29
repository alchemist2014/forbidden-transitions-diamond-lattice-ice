/* Independent recount of Z(n,k): decides every ordered pair (s,t) on its own by a bipartite b-matching.
   No incremental search over t, no certificates, no code shared with zcount3.c.
   T_n(s,t) != 0  iff  the 3-regular layer graph (row u -- columns u, u+(1,0), u+(0,1)) has a subgraph with
   row degrees 2-t(u) and column degrees 2-s(v).
   usage: recount K lo hi chunk   (0 0 = all representatives)      recount K 0 0 0 = representatives only */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <omp.h>
#ifndef M
#define M 6
#endif
#define N (M*M)
typedef uint64_t u64;
static int C[N][3], R[N][3];            /* row->columns, column->rows */
static int perm[6*N][N]; static int np;
static int id(int x,int y){return ((x%M+M)%M)*M+((y%M+M)%M);}
static void setup(void){
  for(int x=0;x<M;x++)for(int y=0;y<M;y++){int u=id(x,y);
    C[u][0]=u;C[u][1]=id(x+1,y);C[u][2]=id(x,y+1); R[u][0]=u;R[u][1]=id(x-1,y);R[u][2]=id(x,y-1);}
  /* all linear 2x2 maps with entries in -1..1 and shifts d with {Le+d : e in E} = E */
  static const int E[3][2]={{0,0},{1,0},{0,1}};
  for(int c=0;c<81;c++){int a=c%3-1,b=c/3%3-1,p=c/9%3-1,q=c/27-1;
    for(int dx=0;dx<2;dx++)for(int dy=0;dy<2;dy++){int hit=0;
      for(int e=0;e<3;e++){int X=a*E[e][0]+b*E[e][1]+dx,Y=p*E[e][0]+q*E[e][1]+dy;
        for(int f=0;f<3;f++)if(X==E[f][0]&&Y==E[f][1])hit|=1<<f;}
      if(hit!=7)continue;
      int ru[N],cv[N];
      for(int x=0;x<M;x++)for(int y=0;y<M;y++){ru[id(x,y)]=id(a*x+b*y,p*x+q*y);cv[id(x,y)]=id(a*x+b*y+dx,p*x+q*y+dy);}
      for(int u=0;u<N;u++)for(int e=0;e<3;e++){int ok=0;for(int f=0;f<3;f++)ok|=C[ru[u]][f]==cv[C[u][e]];if(!ok){puts("map does not preserve the graph");exit(2);}}
      for(int tx=0;tx<M;tx++)for(int ty=0;ty<M;ty++){if(np==6*N){puts("too many maps");exit(2);}
        for(int v=0;v<N;v++)perm[np][v]=id(cv[v]/M+tx,cv[v]%M+ty);np++;}}}
}
static int need[N];
typedef struct{int8_t deg[N];uint8_t on[N];}B;       /* deg = free capacity of a column, on = kept edges of a row */
static int try_(B*g,int u,u64*seen){
  for(int e=0;e<3;e++){if(g->on[u]>>e&1)continue;int v=C[u][e];if(*seen>>v&1)continue;
    if(g->deg[v]>0){*seen|=1ULL<<v;g->deg[v]--;g->on[u]|=1<<e;return 1;}}
  for(int e=0;e<3;e++){if(g->on[u]>>e&1)continue;int v=C[u][e];if(*seen>>v&1)continue;*seen|=1ULL<<v;
    for(int w=0;w<3;w++){int x=R[v][w];if(x==u||!(g->on[x]>>w&1))continue;   /* edge x--v has index w on both sides */
      g->on[x]&=~(1<<w);if(try_(g,x,seen)){g->on[u]|=1<<e;return 1;}g->on[x]|=1<<w;}}
  return 0;}
static int feasible(const B*g0,u64 t){B g=*g0;
  /* rows that need two edges first take columns greedily */
  for(int u=0;u<N;u++){int r=2-(t>>u&1);while(r--){u64 seen=0;if(!try_(&g,u,&seen))return 0;}}
  return 1;}
static u64 next(u64 m){u64 q=m&-m,r=m+q;return(((r^m)>>2)/q)|r;}
int main(int c,char**v){if(c<5)return 1;int K=atoi(v[1]);long lo=atol(v[2]),hi=atol(v[3]),ch=atol(v[4]);setup();
  u64*T=0;long nT=0;unsigned __int128 bin=1;for(int i=0;i<K;i++)bin=bin*(N-i)/(i+1);
  T=malloc((size_t)bin*8);u64*rep=0;long*w=0,nr=0,cap=0;u64 lim=1ULL<<N;
  for(u64 m=(1ULL<<K)-1;m<lim;m=next(m))T[nT++]=m;
  char*keep=calloc(nT,1);int*ow=malloc(nT*sizeof(int));
  #pragma omp parallel for schedule(dynamic,4096)
  for(long i=0;i<nT;i++){u64 m=T[i];int st=0,less=0;for(int p=0;p<np&&!less;p++){u64 z=0;for(u64 q=m;q;q&=q-1)z|=1ULL<<perm[p][__builtin_ctzll(q)];if(z<m)less=1;st+=z==m;}
    if(!less){keep[i]=1;ow[i]=np/st;}}
  long sum=0;for(long i=0;i<nT;i++)if(keep[i]){if(nr==cap){cap=cap?2*cap:1024;rep=realloc(rep,cap*8);w=realloc(w,cap*sizeof(long));}rep[nr]=T[i];w[nr++]=ow[i];sum+=ow[i];}
  printf("n=%d K=%d maps=%d reps=%ld weight_sum=%ld subsets=%ld %s\n",M,K,np,nr,sum,nT,sum==nT?"OK":"BAD");fflush(stdout);
  if(sum!=nT||!ch)return sum!=nT; if(!hi||hi>nr)hi=nr;
  unsigned __int128 G=0;double t0=omp_get_wtime();
  for(long a=lo;a<hi;a+=ch){long b=a+ch<hi?a+ch:hi;u64 tot=0;
    #pragma omp parallel for collapse(2) schedule(dynamic,1) reduction(+:tot)
    for(long i=a;i<b;i++)for(long blk=0;blk<16;blk++){B g;for(int x=0;x<N;x++){g.deg[x]=2-(rep[i]>>x&1);g.on[x]=0;}
      long bad=0;for(long j=nT*blk/16;j<nT*(blk+1)/16;j++)bad+=!feasible(&g,T[j]);tot+=(u64)bad*w[i];}
    G+=tot;printf("chunk %ld..%ld total %llu sec %.0f\n",a,b,(unsigned long long)tot,omp_get_wtime()-t0);fflush(stdout);}
  printf("GRAND %llu over %ld..%ld\n",(unsigned long long)G,lo,hi);}
