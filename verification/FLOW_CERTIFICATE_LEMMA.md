# Flow certificate lemma (sufficiency of the cut criterion)

Statement. Let G=(L,R,E) be the bipartite layer graph (L, R each Z_n^2, three edges per left
vertex: to R(x,y), R(x+1,y), R(x,y+1)). Let r(u)=2-t(u), c(v)=2-s(v) with |t|=|s| (so
sum r = sum c = D). Then there is a 0/1 assignment of the edges with left degrees r and right
degrees c, iff for all A subset L:  r(A) <= sum_{v in R} min(c(v), deg_A(v)).

Proof (max-flow/min-cut). Build the network: s -> u (u in L) capacity r(u); u -> v capacity 1
for each edge; v -> tt capacity c(v). Cuts with source side {s}∪A∪B (A subset L, B subset R)
have capacity D − r(A) + e(A, R\B) + c(B). For fixed A, minimising over B is separable over
v: each v contributes min(c(v), deg_A(v)) (include v in B: c(v); exclude: deg_A(v) ≤ ...).
Hence min cut = D − r(A) + sum_v min(c(v), deg_A(v)) ≥ D iff r(A) ≤ sum_v min(c(v), deg_A(v)).
By integral max-flow/min-cut, a flow of value D exists and is integral; all of s->u and v->tt
edges are saturated (total capacity exactly D), internal edges carry 0 or 1. Conversely any
binary assignment yields the flow. QED.

Checked: this is a standard textbook argument (Gale's theorem on degree-constrained subgraphs /
bipartite b-matching; Ford–Fulkerson). The only hypothesis needed for the equivalence is that
the degrees r,c are nonnegative (yes: 0,1,2) and capacities integral.

Numerical confirmation at n=3: the set of pairs with a violated cut (D>0 for some A) is exactly
the 54 zero entries of T3 (verified; see cycle 9).
