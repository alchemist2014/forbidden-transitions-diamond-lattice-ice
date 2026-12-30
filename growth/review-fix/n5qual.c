// n=5 torus: qualifying count by Dmax criterion (toroidal degrees)
#include <stdio.h>
#include <stdint.h>
int main(){
  int n=5, N=25; long long q6=0, plain=0;
  int bx[25],by[25]; for(int p=0;p<25;p++){bx[p]=p/5;by[p]=p%5;}
  for(uint32_t m=1;m<(1u<<25);m++){
    int deg[25]={0};
    for(int p=0;p<25;p++) if(m>>p&1){
      int x=bx[p],y=by[p];
      int v[3]={x*5+y, ((x+1)%5)*5+y, x*5+((y+1)%5)};
      for(int j=0;j<3;j++) deg[v[j]]++;
    }
    int a=__builtin_popcount(m), d=0, b=0;
    for(int v=0;v<25;v++){ if(deg[v]==3) d++; if(deg[v]>=2) b++; }
    int q=a-d;
    if(q<=5 && b>q) plain++;
    int Dmax=(b<6?b:6) - ((6+a-N>0)?(6+a-N):0) - q;
    if(Dmax>0) q6++;
  }
  printf("torus Z_5^2: plain (q<=5,|B|>q): %lld ; Dmax(A,6)>0: %lld\n", plain, q6);
  return 0;
}
