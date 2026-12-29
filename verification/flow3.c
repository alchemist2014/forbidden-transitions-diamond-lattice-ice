/* Truth test: T_6(s,t)=0 decided by max flow straight from the paper's row/column constraints.
   Compared with the box-only family and the star family. args: K nS nT(0=all) seed boxfile starfile */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#define N 36
typedef uint64_t u64;
static int NB[36][3];
static u64 rng(u64*x){*x^=*x<<13;*x^=*x>>7;*x^=*x<<17;return *x;}
static u64 rnd(u64*st,int K){u64 m=0;while(__builtin_popcountll(m)<K)m|=1ULL<<(rng(st)%N);return m;}
typedef struct{signed char used[36][3];int cap[36];u64 seen;}G;
static int aug(G*g,int u){ for(int e=0;e<3;e++){ if(g->used[u][e])continue; int v=NB[u][e]; if((g->seen>>v)&1)continue; g->seen|=1ULL<<v;
   if(g->cap[v]>0){g->cap[v]--;g->used[u][e]=1;return 1;}
   for(int w=0;w<3;w++){ int x=v/6,y=v%6; int uu= w==0?v: w==1?((x+5)%6)*6+y : x*6+(y+5)%6; if(uu==u||!g->used[uu][w])continue;
     g->used[uu][w]=0; if(aug(g,uu)){g->used[u][e]=1;return 1;} g->used[uu][w]=1; } } return 0;}
static long certbad=0;
static int cert(G*g,int u0,u64 s,u64 t){u64 A=1ULL<<u0,V=0;int ch=1;while(ch){ch=0;for(int u=0;u<N;u++)if((A>>u)&1)for(int e=0;e<3;e++)if(!g->used[u][e]&&!((V>>NB[u][e])&1)){V|=1ULL<<NB[u][e];ch=1;}
  for(int u=0;u<N;u++)if(!((A>>u)&1))for(int e=0;e<3;e++)if(g->used[u][e]&&((V>>NB[u][e])&1)){A|=1ULL<<u;ch=1;}}
  int L=0,R=0,d[36]={0};for(int u=0;u<N;u++)if((A>>u)&1){L+=2-((t>>u)&1);for(int e=0;e<3;e++)d[NB[u][e]]++;}
  for(int v=0;v<N;v++){int c=2-((s>>v)&1);R+=d[v]<c?d[v]:c;}return L>R;}
static int feas(u64 s,u64 t){G g;memset(&g,0,sizeof g);for(int v=0;v<N;v++)g.cap[v]=2-((s>>v)&1);
  for(int u=0;u<N;u++){int r=2-((t>>u)&1);while(r--){g.seen=0;if(!aug(&g,u)){if(!cert(&g,u,s,t)){
#pragma omp atomic
certbad++;}return 0;}}}return 1;}
typedef struct{u64*A,*B;int*q;int n;}F;
static F load(const char*p){F f={0};int c=2200000;f.A=malloc(c*8UL);f.B=malloc(c*8UL);f.q=malloc(c*4UL);FILE*h=fopen(p,"r");unsigned long long a,b;int q;while(f.n<c&&fscanf(h,"%llu %llu %d",&a,&b,&q)==3){f.A[f.n]=a;f.B[f.n]=b;f.q[f.n++]=q;}fclose(h);return f;}
int main(int c,char**v){int K=atoi(v[1]),nS=atoi(v[2]);long nT=atol(v[3]);u64 st=strtoull(v[4],0,10)*0x9E3779B97F4A7C15ULL+1;
 for(int i=0;i<N;i++){int x=i/6,y=i%6;NB[i][0]=i;NB[i][1]=((x+1)%6)*6+y;NB[i][2]=x*6+(y+1)%6;}
 F f[2]={load(v[5]),load(v[6])};
 u64*T=0;if(!nT){T=malloc(100000000UL*8);u64 m=(1ULL<<K)-1;while(m<(1ULL<<N)){T[nT++]=m;u64 q=m&-m,r=m+q;m=(((r^m)>>2)/q)|r;}}
 long tot[3]={0},boxX=0,starX=0,starMiss=0,boxMiss=0;
 for(int i=0;i<nS;i++){u64 s=rnd(&st,K);int*ac[2],*aj[2],na[2]={0};
  for(int z=0;z<2;z++){ac[z]=malloc(f[z].n*4UL);aj[z]=malloc(f[z].n*4UL);for(int k=0;k<f[z].n;k++){int j=__builtin_popcountll(s&f[z].B[k])-f[z].q[k]-1;if(j>=0){ac[z][na[z]]=k;aj[z][na[z]++]=j;}}}
  u64 b0=rng(&st);long a0=0,a1=0,a2=0,x0=0,x1=0,m0=0,m1=0;
  #pragma omp parallel for schedule(static,4096) reduction(+:a0,a1,a2,x0,x1,m0,m1)
  for(long k=0;k<nT;k++){u64 t;if(T)t=T[k];else{u64 q=b0^((u64)(k+1)*0xD1342543DE82EF95ULL);if(!q)q=1;for(int w=0;w<4;w++)rng(&q);t=rnd(&q,K);}
   int h[2]={0,0};for(int z=0;z<2;z++)for(int y=0;y<na[z];y++)if(__builtin_popcountll(t&f[z].A[ac[z][y]])<=aj[z][y]){h[z]=1;break;}
   int d=!feas(s,t);a0+=h[0];a1+=h[1];a2+=d;x0+=h[0]&&!d;x1+=h[1]&&!d;m0+=d&&!h[0];m1+=d&&!h[1];}
  printf("%llu %ld\n",(unsigned long long)s,a2);fflush(stdout);
  tot[0]+=a0;tot[1]+=a1;tot[2]+=a2;boxX+=x0;starX+=x1;boxMiss+=m0;starMiss+=m1;
  for(int z=0;z<2;z++){free(ac[z]);free(aj[z]);}}
 printf("K=%d pairs=%ld box=%ld star=%ld TRUE=%ld | box wrong=%ld missed=%ld | star wrong=%ld missed=%ld | true/box=%.4f true/star=%.4f | forbidden without proof=%ld\n",K,nS*nT,tot[0],tot[1],tot[2],boxX,boxMiss,starX,starMiss,tot[0]?(double)tot[2]/tot[0]:0,tot[1]?(double)tot[2]/tot[1]:0,certbad);}
