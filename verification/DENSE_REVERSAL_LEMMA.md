# Dense-obstruction reversal lemma

Setting. Layer graph G: L, R = Z_n^2; L(x,y) adjacent to R(x,y), R(x+1,y), R(x,y+1).
Boundary states s,t in {0,1}^{Z_n^2}; demands r(u)=2-t(u) on L, c(v)=2-s(v) on R; D=sum r=sum c
when |s|=|t|. Deficit D(A;s,t) := |s∩B(A)| - |t∩A| - q(A) where B(A)={v: deg_A(v)>=2},
q(A)=a-d(A). Criterion: min cut for left set A is < D iff D(A;s,t)>0
(min cut = D - r(A) + sum_v min(c(v), deg_A(v))).

Lemma. Let A ⊆ L with D(A;s,t)>0 and put A' = I(R \ B(A)), B' = I(L \ A) (I(x,y)=(-x,-y)).
Then D(A'; I(t), I(s)) > 0.

Proof.
1. Reverse the network: source'=sink, sink'=source, every arc reversed, and swap the roles of
   the two vertex classes (new left = old R, new right = old L). New demands:
   new-left v (old R) has 2-s(v) = 2 - t'(I(v)) with t'=I(s); new-right u (old L) has
   2-t(u) = 2 - s'(I(u)) with s'=I(t). Reindexing by I turns the reversed adjacency into the
   standard one: new left x' is adjacent to new right x', x'+e1, x'+e2 (verified directly).
2. Cut capacities: a cut of the original network with source side {s0}∪A∪B corresponds under
   reversal to a cut of the reversed network with source side {s0'}∪(I(R\B))∪(I(L\A)) and
   equal capacity (same set of arcs, traversed in the opposite direction).
   Hence the reversed cut with left part A' and right part B' has capacity
   cap = D - r(A) + e(A,R\B) + c(B).
3. Since B(A) minimises the right part for fixed A, cap = mincut(A) < D (as D(A;s,t)>0).
4. The minimum cut over right parts for fixed left part A' is ≤ cap < D, so by the criterion
   D(A'; s', t') > 0 with (s',t') = (I(t), I(s)).  QED.

Corollary. If A has no empty row (dense), then q(A)≤4 < n forces a full row; a full row of A
gives a full row of B(A) (each right vertex in that row has its two horizontal left neighbours
in A), hence A'=I(R\B(A)) has an empty row. So dense obstructions reduce to sparse ones for the
reversed pair.

Computational check (n=5, exhaustive): 100 dense q=4 obstructions with |A|≤20 (the only ones that
can have a weight-5 t disjoint from A); their reversals have (|A'|,q',|B'|) = (5,4,5) x75 or
(7,4,6) x25 — exactly the five-point and seven-point certificates. All 4,500 tested violated
pairs satisfy D(A';I(t),I(s))>0 (0 failures).
