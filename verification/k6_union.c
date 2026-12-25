#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int n=5,N=25;
static inline int idx(int x,int y){return x*n+y;}
static uint32_t inv25(uint32_t m){
  uint32_t r=0;
  for(int i=0;i<N;i++) if((m>>i)&1){int x=i/n,y=i%n; int u=(n-x)%n,v=(n-y)%n; r|=1u<<idx(u,v);}
  return r;
}
typedef struct { uint32_t s; uint32_t A; } ent;
static ent E[4000]; static int nE=0;
static void add(uint32_t s,uint32_t A){
  for(int i=0;i<nE;i++) if(E[i].s==s){ E[i].A|=A; return; }
  E[nE].s=s; E[nE].A=A; nE++;
}
int main(){
  // shapes
  int S[3][5]={{0,1},{0,1},{0,1}}; // placeholder
  // define explicitly via coordinates
  int Slist[3][5][2]={{{0,1},{-1,1},{0,2},{-1,3},{-1,2}},
                      {{0,2},{-2,3},{-1,3},{-1,2},{-2,2}},
                      {{0,1},{-1,1},{-2,3},{-1,2},{-2,2}}};
  int Alist[3][5][2]={{{0,1},{-1,1},{0,2},{-1,3},{-1,2}},
                      {{0,2},{-2,3},{-1,3},{-1,2},{-2,2}},
                      {{0,1},{-1,1},{-2,3},{-1,2},{-2,2}}};
  int B0[6][2]={{-2,3},{-1,2},{-1,3},{0,1},{0,2},{0,3}};
  int Abidx[3]={0,3,5}; // indices in B0: (-2,3),(0,1),(0,3)
  for(int k=0;k<3;k++){
    // support = B0 minus Abidx[k]
    for(int dx=0;dx<n;dx++) for(int dy=0;dy<n;dy++){
      uint32_t Sm=0,Am=0;
      for(int j=0;j<6;j++) if(j!=Abidx[k]){int x=((B0[j][0]+dx)%n+n)%n,y=((B0[j][1]+dy)%n+n)%n; Sm|=1u<<idx(x,y);}
      for(int j=0;j<5;j++){int x=((Slist[k][j][0]+dx)%n+n)%n,y=((Slist[k][j][1]+dy)%n+n)%n; Am|=1u<<idx(x,y);}
      for(int i=0;i<N;i++) if(!((Sm>>i)&1)) add(Sm|(1u<<i),Am);
    }
  }
  printf("admissible s: %d\n",nE);
  size_t cap=200000000; uint64_t*arr=malloc(cap*8); size_t m=0;
  for(int e=0;e<nE;e++){
    uint32_t s=E[e].s,A=E[e].A;
    int freev[25],nf=0;
    for(int i=0;i<N;i++) if(!((A>>i)&1)) freev[nf++]=i;
    // enumerate 6-subsets of freev
    for(int a=0;a<nf-5;a++)for(int b=a+1;b<nf-4;b++)for(int c=b+1;c<nf-3;c++)
    for(int d=c+1;d<nf-2;d++)for(int f=d+1;f<nf-1;f++)for(int g=f+1;g<nf;g++){
      uint32_t t=(1u<<freev[a])|(1u<<freev[b])|(1u<<freev[c])|(1u<<freev[d])|(1u<<freev[f])|(1u<<freev[g]);
      uint64_t key=((uint64_t)s<<25)|t; arr[m++]=key;
      uint32_t rs=inv25(t), rt=inv25(s);
      arr[m++]=((uint64_t)rs<<25)|rt;
    }
  }
  printf("pairs emitted: %zu\n",m);
  // sort
  int cmp(const void*x,const void*y){uint64_t a=*(uint64_t*)x,b=*(uint64_t*)y;return a<b?-1:a>b;}
  qsort(arr,m,8,cmp);
  size_t u=1; for(size_t i=1;i<m;i++) if(arr[i]!=arr[i-1]) u++;
  printf("union size |F6b union R(F6b)| at n=5 = %zu\n",u);
  return 0;
}
