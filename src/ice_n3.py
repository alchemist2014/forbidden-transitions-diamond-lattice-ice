import itertools, numpy as np, time
def layer_matrix_fast(n):
    cells=[(x,y) for x in range(n) for y in range(n)]
    idx={c:i for i,c in enumerate(cells)}
    C=[(0,1),(0,2),(0,3),(1,2),(1,3),(2,3)]
    # precompute for each slot and choice: (outbit, b1,b2,b3)
    contrib=[]
    for slot,(x,y) in enumerate(cells):
        row=[]
        for ch in C:
            out=1 if 3 in ch else 0
            b=[0]*(n*n)
            if 0 in ch: b[idx[(x,y)]]+=1
            if 1 in ch: b[idx[((x+1)%n,y)]]+=1
            if 2 in ch: b[idx[(x,(y+1)%n)]]+=1
            row.append((out,b))
        contrib.append(row)
    size=1<<(n*n)
    T=np.zeros((size,size),dtype=np.int64)
    t0=time.time()
    cnt=0
    # recursive over slots
    def rec(slot, out, B):
        if slot==n*n:
            s=0
            for k in range(n*n):
                need=2-B[k]
                if need not in (0,1): return
                if need: s|=1<<k
            T[s,out]+=1
            return
        for ci in range(6):
            o,b=contrib[slot][ci]
            ok=True
            for k in range(n*n):
                if b[k] and B[k]+b[k]>2: ok=False; break
            if not ok: continue
            for k in range(n*n):
                B[k]+=b[k]
            rec(slot+1, out | (o<<slot), B)
            for k in range(n*n):
                B[k]-=b[k]
    rec(0,0,[0]*(n*n))
    print("built in", round(time.time()-t0,1),"s; nonzero",int((T>0).sum()),flush=True)
    return T

T=layer_matrix_fast(3)
np.save('T3.npy', T)
T3=T.astype(np.int64)
Tn=np.linalg.matrix_power(T3,3)
print("trace T^3 =", int(np.trace(Tn)), "w=", float(np.trace(Tn))**(1/54))
