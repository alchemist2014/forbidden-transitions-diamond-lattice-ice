#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
static int n=5,N=25;
int main(){
  uint32_t *Q=malloc(40000*4); int nq=0;
  for(uint64_t m=0;m<(1ULL<<25);m++){
    int a=__builtin_popcountll(m);
    int deg[25]={0};
    for(int i=0;i<N;i++) if((m>>i)&1){int x=i/n,y=i%n; deg[x*n+y]++; deg[((x+1)%n)*n+y]++; deg[x*n+((y+1)%n)]++;}
    int d=0,b=0; for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2)b++;}
    int q=a-d;
    int mn=b<6?b:6; int ov=6+a-N; if(ov<0)ov=0; if(mn-ov-q>0) Q[nq++]=(uint32_t)m;
  }
  printf("qualifying n=5: %d\n",nq);
  // sort by popcount
  int cmp(const void*x,const void*y){
    uint32_t a=*(uint32_t*)x,b=*(uint32_t*)y;
    int pa=__builtin_popcount(a),pb=__builtin_popcount(b);
    if(pa!=pb) return pa<pb?-1:1;
    return a<b?-1:a>b;
  }
  qsort(Q,nq,4,cmp);
  uint32_t *M=malloc(nq*4); int nm=0;
  for(int i=0;i<nq;i++){
    int ismin=1;
    for(int j=0;j<i;j++){
      if(__builtin_popcount(Q[j])>=__builtin_popcount(Q[i])) break;
      if((Q[j]&Q[i])==Q[j]){ ismin=0; break; }
    }
    if(ismin) M[nm++]=Q[i];
  }
  printf("minimal n=5: %d\n",nm);
  // distribution
  int cnt[26]={0};
  for(int i=0;i<nm;i++) cnt[__builtin_popcount(M[i])]++;
  for(int i=0;i<26;i++) if(cnt[i]) printf("size %d: %d\n",i,cnt[i]);
  FILE*f=fopen("k6_min_n5.txt","w");
  for(int i=0;i<nm;i++) fprintf(f,"%u\n",M[i]);
  fclose(f);
  return 0;
}
