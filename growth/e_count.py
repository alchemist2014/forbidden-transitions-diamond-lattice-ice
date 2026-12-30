from itertools import combinations
from collections import defaultdict, Counter
from math import comb
import numpy as np, time, sys

def load_sets(path, m):
    masks=[int(l) for l in open(path).read().split()]
    out=[]
    for msk in masks:
        A={(i//m,i%m) for i in range(m*m) if (msk>>i)&1}
        deg=defaultdict(int)
        for (x,y) in A:
            deg[(x,y)]+=1; deg[(x+1,y)]+=1; deg[(x,y+1)]+=1
        d=sum(1 for c in deg.values() if c==3)
        B={v for v,c in deg.items() if c>=2}
        out.append((frozenset(A),frozenset(B),len(A)-d))
    return out

def minimal(cl):
    # C(A2,tau2) = {t : |t cap A2| <= tau2} is contained in C(A,tau) iff A2 subset A and tau2 >= tau
    # (a smaller A and a LARGER tau make the condition weaker). Drop (A,tau) if such a (A2,tau2) exists.
    cl=list(cl); keep=[]
    for (A,tau) in cl:
        dom=False
        for (A2,tau2) in cl:
            if (A2,tau2)==(A,tau): continue
            if (A2 & A)==A2 and tau2>=tau and (A2!=A or tau2>tau):
                dom=True; break
        if not dom: keep.append((A,tau))
    return keep

def count_atoms(A_list, tau_list, N, k):
    r=len(A_list)
    U=0
    for A in A_list: U|=A
    u=U.bit_count()
    atoms=defaultdict(int); atomrep={}
    for x in range(N):
        p=tuple(1 if (A>>x)&1 else 0 for A in A_list)
        if any(p):
            atoms[p]+=1; atomrep[p]=x
    pats=sorted(atoms.items())
    tot=0
    def rec(j, chosen, cnt):
        nonlocal tot
        if j==len(pats):
            if len(chosen)<=k:
                tot+=cnt*comb(N-u,k-len(chosen))
            return
        p,sz=pats[j]
        rec(j+1, chosen, cnt)
        new=chosen+[atomrep[p]]
        ok=all(sum(1 for y in new if (A_list[i]>>y)&1)<=tau_list[i] for i in range(r))
        if ok: rec(j+1, new, cnt*sz)
    rec(0, [], 1)
    return tot

if __name__=="__main__":
    n=int(sys.argv[1]); k=int(sys.argv[2])
    sets5=load_sets('shapes_box_all.txt',5)
    N=n*n
    conds=defaultdict(set)
    for (A,B,q) in sets5:
        if len(B)<6: continue
        for vx in range(n):
            for vy in range(n):
                Am=0; Bm=0
                for (x,y) in A: Am|=1<<((((x+vx)%n)*n)+((y+vy)%n))
                for (x,y) in B: Bm|=1<<((((x+vx)%n)*n)+((y+vy)%n))
                for S in combinations([i for i in range(N) if (Bm>>i)&1],6):
                    sm=0
                    for i in S: sm|=1<<i
                    conds[sm].add((Am,5-q))
    mins=[minimal(cl) for cl in conds.values()]
    print("distinct s:", len(conds), "minimal-size hist:", Counter(len(m) for m in mins))
    tot=0; big=[]
    for cl in mins:
        m=len(cl)
        if m>=4: big.append(cl); continue
        for r in range(1,m+1):
            sgn=1 if r%2 else -1
            for sub in combinations(range(m),r):
                tot+= sgn*count_atoms([cl[i][0] for i in sub],[cl[i][1] for i in sub],N,k)
    print("small-list part:", tot, "big-list s count:", len(big))
    if big:
        t0=time.time()
        tm=np.array([sum(1<<i for i in c) for c in combinations(range(N),k)], dtype=np.uint64)
        print("t array", tm.shape, time.time()-t0)
        for cl in big:
            sat=np.zeros(tm.shape, dtype=bool)
            for (A,tau) in cl:
                sat |= (np.bitwise_count(tm & np.uint64(A)) <= tau)
            tot += int(sat.sum())
        print("big part done", time.time()-t0)
    print(f"n={n} k={k} |E| direct =", tot, " 2|E| =", 2*tot)
