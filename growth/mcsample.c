/* Monte Carlo check: sample random pairs (s,t) of k-subsets of Z_n^2 and test
   feasibility by max flow (Dinic) on the layer network.
   usage: mcsample n k trials seed */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static int N; static int GN;
static int *eu, *ev; static int ne;
static int *head, *nxt, *to, *cap;
static int ecnt;
static void add(int a,int b,int c){ to[ecnt]=b; cap[ecnt]=c; nxt[ecnt]=head[a]; head[a]=ecnt++; }

static int level[400], it[400];
static int q[400];
static int bfs(int S,int T){
    int qh=0,qt=0; memset(level,-1,sizeof(int)*(2*N+2)); level[S]=0; q[qt++]=S;
    while(qh<qt){ int u=q[qh++];
        for(int e=head[u]; e!=-1; e=nxt[e]) if(cap[e]>0 && level[to[e]]<0){ level[to[e]]=level[u]+1; q[qt++]=to[e]; }
    }
    return level[T]>=0;
}
static int dfs(int u,int T,int f){
    if(u==T) return f;
    for(int *e=&it[u]; *e!=-1; *e=nxt[*e]){
        int v=to[*e];
        if(cap[*e]>0 && level[v]==level[u]+1){
            int d=dfs(v,T, cap[*e]<f?cap[*e]:f);
            if(d>0){ cap[*e]-=d; cap[*e^1]+=d; return d; }
        }
    }
    return 0;
}
static int maxflow(int S,int T){
    int flow=0;
    while(bfs(S,T)){
        for(int i=0;i<2*N+2;i++) it[i]=head[i];
        int f;
        while((f=dfs(S,T,1<<28))>0) flow+=f;
    }
    return flow;
}
/* state s,t as arrays of 0/1 length N */
static int feas(int *s,int *t){
    int S=2*N, T=2*N+1; int V=2*N+2;
    for(int i=0;i<V;i++) head[i]=-1;
    ecnt=0;
    int D=0;
    for(int u=0;u<N;u++){
        int r=2-t[u]; D+=r;
        add(S,u,r); add(u,S,0);
        int x=u/GN, y=u%GN;
        int c0=u, c1=((x+1)%GN)*GN+y, c2=x*GN+((y+1)%GN);
        add(u,N+c0,1); add(N+c0,u,0);
        add(u,N+c1,1); add(N+c1,u,0);
        add(u,N+c2,1); add(N+c2,u,0);
    }
    for(int v=0;v<N;v++){ int c=2-s[v]; add(N+v,T,c); add(T,N+v,0); }
    return maxflow(S,T)==D;
}
static uint64_t rng_state;
static uint64_t xr(void){ uint64_t x=rng_state; x^=x<<13; x^=x>>7; x^=x<<17; rng_state=x; return x; }
static void sample(int *a,int k){
    /* reservoir-like partial Fisher-Yates on 0..N-1 */
    int *perm=malloc(sizeof(int)*N); for(int i=0;i<N;i++) perm[i]=i;
    for(int i=0;i<k;i++){ int j=i+(int)(xr()%(uint64_t)(N-i)); int tmp=perm[i]; perm[i]=perm[j]; perm[j]=tmp; a[perm[i]]=1; }
    free(perm);
}
int main(int argc,char**argv){
    int n=atoi(argv[1]), k=atoi(argv[2]); long trials=atol(argv[3]); rng_state=argv[4]?strtoull(argv[4],0,10):12345;
    N=n*n; GN=n;
    head=malloc(sizeof(int)*(2*N+2)); nxt=malloc(sizeof(int)*8*N*4); to=malloc(sizeof(int)*8*N*4); cap=malloc(sizeof(int)*8*N*4);
    int *s=calloc(N,sizeof(int)), *t=calloc(N,sizeof(int));
    if(argc>5 && argv[5][0]=='e'){ long bad=0,tot=0; for(int i=0;i<N;i++) for(int j=0;j<N;j++){ memset(s,0,sizeof(int)*N); memset(t,0,sizeof(int)*N); s[i]=1; t[j]=1; tot++; if(!feas(s,t)){ bad++; if(bad<8) printf("bad s=%d t=%d\n",i,j);} } printf("enum k=1: bad %ld of %ld\n",bad,tot); return 0; }
    if(argc>5 && argv[5][0]=='f'){ memset(s,0,sizeof(int)*N); memset(t,0,sizeof(int)*N); s[0]=1; t[0]=1;
        int S=2*N,T=2*N+1,V=2*N+2; for(int i=0;i<V;i++) head[i]=-1; ecnt=0; int D=0;
        for(int u=0;u<N;u++){ int r=2-t[u]; D+=r; add(S,u,r); add(u,S,0); int x=u/GN,y=u%GN; add(u,N+u,1); add(N+u,u,0); int c1=((x+1)%GN)*GN+y, c2=x*GN+((y+1)%GN); add(u,N+c1,1); add(N+c1,u,0); add(u,N+c2,1); add(N+c2,u,0);} 
        for(int v=0;v<N;v++){ int c=2-s[v]; add(N+v,T,c); add(T,N+v,0);} 
        int f=maxflow(S,T); printf("D=%d flow=%d feas=%d\n",D,f,f==D); return 0; }
    if(argc>5 && argv[5][0]=='d'){ long want=atol(argv[6]); long found=0;
        for(long it=0; it<trials && found<want; it++){ memset(s,0,sizeof(int)*N); memset(t,0,sizeof(int)*N); sample(s,k); sample(t,k);
            if(!feas(s,t)){ uint64_t sm=0,tm=0; for(int i=0;i<N;i++){ if(s[i]) sm|=1ULL<<i; if(t[i]) tm|=1ULL<<i; } printf("%llu %llu\n",(unsigned long long)sm,(unsigned long long)tm); found++; } }
        fprintf(stderr,"dumped %ld\n",found); return 0; }
    long hits=0;
    for(long it=0; it<trials; it++){
        memset(s,0,sizeof(int)*N); memset(t,0,sizeof(int)*N);
        sample(s,k); sample(t,k);
        if(!feas(s,t)) hits++;
    }
    printf("n=%d k=%d trials=%ld hits=%ld p=%.6g\n", n,k,trials,hits,(double)hits/trials);
    return 0;
}
