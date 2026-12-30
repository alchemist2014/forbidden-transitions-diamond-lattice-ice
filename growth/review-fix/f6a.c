// 3-class F_6a family: |F_6a| and |F_6a cap R(F_6a)| for small n
// shapes: the 3 translation classes of minimal q=5 six-point sets (A, B, C)
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 8
static int n,N;
static int id(int x,int y){x%=n;if(x<0)x+=n;y%=n;if(y<0)y+=n;return x*n+y;}
static int inv(int p){return id(-(p/n),-(p%n));}
static int Xs[3][6][2]={{{0,1},{0,2},{1,1},{2,0},{2,1},{3,0}},
                        {{0,0},{0,1},{1,0},{1,1},{1,2},{2,1}},
                        {{0,2},{0,3},{1,0},{1,1},{1,2},{2,0}}};
// B(A) = right vertices with deg >= 2
static int Bs[3][12][2]; static int nb[3];
static int Bset[3][64];
static void build(void){
  for(int t=0;t<3;t++){
    int deg[64][2]; // not used; compute deg over vertices in [-2..6]^2
    static int d[64];
    for(int v=0;v<N;v++) d[v]=0;
    for(int i=0;i<6;i++){
      int x=Xs[t][i][0], y=Xs[t][i][1];
      int v[3][2]={{x,y},{x+1,y},{x,y+1}};
      for(int j=0;j<3;j++){int p=id(v[j][0],v[j][1]); d[p]++;}
    }
    nb[t]=0; for(int v=0;v<N;v++) if(d[v]>=2) Bset[t][nb[t]++]=v;
  }
}
int main(int argc,char**argv){
  n=atoi(argv[1]); N=n*n; build();
  // enumerate 6-subsets as combinations of 0..N-1 (N<=49, C(49,6)=13.9M ok for n<=7)
  // For each s in S-fam (s = B_t + v), enumerate t subsets of complement of X_t+v
  // and test (I(t), I(s)) in F_6a: exists (t',w): B_{t'} + w subset of I(t) and I(s) cap (X_{t'} + w) = empty.
  long long F=0, I=0;
  // precompute I(s) and the families
  for(int t=0;t<3;t++) for(int vx=0;vx<n;vx++) for(int vy=0;vy<n;vy++){


    // s = B_t + v
    int sbits[64]; memset(sbits,0,sizeof(sbits));
    for(int i=0;i<nb[t];i++){ int p=id(Bs[t][i][0]+vx, Bs[t][i][1]+vy); sbits[p]=1; }
    // X_t + v
    int xbits[64]; memset(xbits,0,sizeof(xbits));
    for(int i=0;i<6;i++){ int p=id(Xs[t][i][0]+vx, Xs[t][i][1]+vy); xbits[p]=1; }
    // complement list
    int comp[64], nc=0; for(int p=0;p<N;p++) if(!xbits[p]) comp[nc++]=p;
    // enumerate 6-subsets of comp
    for(int a=0;a<nc;a++)for(int b=a+1;b<nc;b++)for(int c=b+1;c<nc;c++)for(int d2=c+1;d2<nc;d2++)for(int e=d2+1;e<nc;e++)for(int f=e+1;f<nc;f++){
      int tt[6]={comp[a],comp[b],comp[c],comp[d2],comp[e],comp[f]};
      F++;
      // I(t)
      int It[64]; memset(It,0,sizeof(It)); for(int i=0;i<6;i++) It[inv(tt[i])]=1;
      // I(s)
      int Is[64]; memset(Is,0,sizeof(Is)); for(int p=0;p<N;p++) if(sbits[p]) Is[inv(p)]=1;
      int ok=0;
      for(int u=0;u<3&&!ok;u++) for(int wx=0;wx<n&&!ok;wx++) for(int wy=0;wy<n&&!ok;wy++){
        int good=1;
        for(int i=0;i<nb[u];i++){ int p=id(Bs[u][i][0]+wx, Bs[u][i][1]+wy); if(!It[p]){good=0;break;} }
        if(!good) continue;
        for(int i=0;i<6;i++){ int p=id(Xs[u][i][0]+wx, Xs[u][i][1]+wy); if(Is[p]){good=0;break;} }
        if(good) ok=1;
      }
      if(ok) I++;
    }
  }
  printf("n=%d N=%d |F6a|=%lld |F6a cap R(F6a)|=%lld union=%lld  N(9N-171)=%lld\n", n,N,F,I,2*F-I,(long long)N*(9LL*N-171));
  return 0;
}
