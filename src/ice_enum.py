import itertools, numpy as np
def diamond_counts(n):
    # vertices A[x,y,z] index 0..n^3-1, B likewise; edge list: for each A and each of 4 dirs
    V=n**3
    def idx(x,y,z): return (x%n)*n*n+(y%n)*n+(z%n)
    edges=[]; incA=[]; incB=[]
    # each A has 4 edges; enumerate subsets of size 2 (orientation A->B on chosen)
    As=[(x,y,z) for x in range(n) for y in range(n) for z in range(n)]
    eid={}
    for (x,y,z) in As:
        a=idx(x,y,z)
        for d,(dx,dy,dz) in enumerate([(0,0,0),(1,0,0),(0,1,0),(0,0,1)]):
            b=idx(x+dx,y+dy,z+dz)
            eid[(a,d)]=len(edges); edges.append((a,b))
    # for each A (in order As), 4 edge ids
    Ae=[[eid[(a,d)] for d in range(4)] for a in range(V)]
    # B incidence: for each edge, its B endpoint
    Bof=[b for (a,b) in edges]
    # brute force: choices 6 per A (which 2 of its 4 edges are oriented A->B)
    combos=list(itertools.combinations(range(4),2))
    C=np.zeros((6,4),np.int8)
    for i,(u,v) in enumerate(combos): C[i,u]=C[i,v]=1  # chosen edges mapped?
    # iterate using numpy? 6^V can be big; for n=2 V=8 -> 1.68M fine
    if V>8: return None
    total=0
    # recursive enumeration with B counts array
    Bcount=[0]*V
    choose=[0]*V
    def rec(k):
        nonlocal total
        if k==V:
            if all(c==2 for c in Bcount): total+=1
            return
        for ci in range(6):
            ch=combos[ci]; ok=True
            for d in ch:
                b=Bof[Ae[k][d]]
                Bcount[b]+=1
                if Bcount[b]>2: ok=False
            if ok: rec(k+1)
            for d in ch: Bcount[Bof[Ae[k][d]]]-=1
    rec(0)
    return total,len(edges)
import math
for n in (1,2):
    r=diamond_counts(n)
    print(n, r if r is None else (r[0], r[1], r[0]**(1/(2*n**3)) if r[0] else None))
