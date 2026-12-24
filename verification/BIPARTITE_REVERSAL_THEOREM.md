# Bipartite reversal theorem

Conventions: layer graph L(x,y)-R(x,y), R(x+1,y), R(x,y+1) (mod n); L constraint a+b+c=2-t(x,y)
(a=L-R(x,y), b=L-R(x+1,y), c=L-R(x,y+1)); R constraint a(x,y)+b(x-1,y)+c(x,y-1)=2-s(x,y).
Let I(x,y)=(-x,-y) mod n act on states: (I t)(x,y)=t(-x,-y).

Theorem. T_n(s,t) = T_n(I(t), I(s)) for all states s,t, all n.

Proof. Define phi on layer vertices: phi(L(x,y)) = R(-x,-y), phi(R(x,y)) = L(-x,-y).
Check adjacency: L(x,y) is adjacent to R(x,y),R(x+1,y),R(x,y+1); their images are
L(-x,-y), L(-x-1,-y), L(-x,-y-1). In the layer graph R(u,v) is adjacent to L(u,v), L(u-1,v),
L(u,v-1); with u=-x, v=-y these are exactly L(-x,-y), L(-x-1,-y), L(-x,-y-1). Hence phi is a
graph automorphism (colour classes exchanged). Given a layer filling (a,b,c) with boundary (s,t),
transport the edge orientation indicators through phi; the left constraints at L(x,y) become right
constraints at R(-x,-y) with value 2-t(x,y)=2-(I t)(-x,-y), and vice versa. The result is a filling
with boundary (I(t), I(s)). phi is an involution, so the map is a bijection; multiplicities match.
Hence T_n(s,t) = T_n(I(t), I(s)). QED.

Verified computationally: T_3 (512 x 512) satisfies T[s,t]=T[I(t),I(s)] for all 262,144 entries
(0 mismatches); plain transpose and T[I(s),I(t)] fail (41,616 mismatches).
NOTE: I is coordinate inversion, not bitwise complement; the two symmetries are independent.
