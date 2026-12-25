from collections import Counter
import sys
qmax=int(sys.argv[1]) if len(sys.argv)>1 else 5
cnt=Counter(); qual=[]
for m in range(1<<25):
    a=m.bit_count()
    deg=[0]*36
    for i in range(25):
        if (m>>i)&1:
            x,y=divmod(i,5)
            deg[x*6+y]+=1; deg[(x+1)*6+y]+=1; deg[x*6+(y+1)]+=1
    d=sum(1 for v in deg if v==3); b=sum(1 for v in deg if v>=2)
    q=a-d
    if q<=qmax and b>q:
        cnt[(q,a,b)]+=1
print('qualifying q<=',qmax,':',sum(cnt.values()))
for k in sorted(cnt)[:25]: print(k,cnt[k])
