import itertools, numpy as np

def layer_matrix(n):
    """T[s][t] = number of orientations of one z-layer (n x n cells) with below-state s, above-state t."""
    cells=[(x,y) for x in range(n) for y in range(n)]
    idx={c:i for i,c in enumerate(cells)}
    C=list(itertools.combinations(range(4),2))  # choose 2 of 4 edges as outgoing from A: 0=self,1=x+1,2=y+1,3=above
    T=np.zeros((2**(n*n),2**(n*n)),dtype=np.int64)
    # orientations chosen per A: tuple of chosen subsets
    for combo in itertools.product(range(6), repeat=n*n):
        # A constraints automatically satisfied (2 of 4 out)
        out=0
        Binc=[0]*(n*n)
        for ci,slot in zip(combo, range(n*n)):
            x,y=cells[slot]
            ch=C[ci]
            if 3 in ch: out |= 1<<slot
            if 0 in ch: Binc[idx[(x,y)]]+=1
            if 1 in ch: Binc[idx[((x+1)%n,y)]]+=1
            if 2 in ch: Binc[idx[(x,(y+1)%n)]]+=1
        # B indegree needed: 2 - (below bit). For each s (below), Binc[k] + s_k == 2
        # s is forced: s_k = 2 - Binc[k], must be in {0,1}
        ok=True
        s=0
        for k in range(n*n):
            need=2-Binc[k]
            if need not in (0,1): ok=False; break
            if need==1: s|=1<<k
        if ok:
            T[s,out]+=1
    return T

for n in (1,2):
    T=layer_matrix(n)
    import numpy as np
    Tn=np.linalg.matrix_power(T.astype(object), n)
    print("n",n,"states",T.shape[0],"trace T^n =", int(np.trace(Tn)) if n==1 else int(np.trace(Tn)))
