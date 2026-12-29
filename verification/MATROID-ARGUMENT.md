# Matroid argument for zcount3.c (v2, 2026-12-28)

Setting: n, N = n^2; s, t subsets of Z_n^2 with |s| = |t| = k; T_n(s,t) the layer transfer matrix entry.
Bipartite graph: left u, right v, edges u--v for v in {u, u+e1, u+e2}; row capacity r(u) = 2 - t(u),
column capacity c(v) = 2 - s(v). Both sides total 2N - k.

## 1. Flow criterion (proved in the manuscript)
T_n(s,t) != 0 iff the network has a flow saturating every column (value 2N - k).
By max-flow/min-cut: feasible iff for all A subset of Z_n^2
   r(A) <= sum_v min(c(v), deg_A(v)).
With r(u) = 2 - 1_t(u):
   t feasible  <=>  |t cap A| >= g(A) := 2|A| - sum_v min(c(v), deg_A(v))   for all A.        (1)

## 2. Theorem (matroid)
Fix s with |s| = k. Then B_s = {t : |t| = k, T_n(s,t) != 0} is empty or the set of bases of a matroid on Z_n^2.

Proof.
(a) g(empty) = 0 and g(Z_n^2) = 2N - sum_v c(v) = 2N - (2N - k) = k.
(b) g is supermodular: f(A) = sum_v min(c(v), deg_A(v)) is submodular, since deg_A(v) is modular in A
    and x -> min(c(v), x) is concave; hence g = 2|A| - f is supermodular.
(c) Therefore P = { x in R^N : x(A) >= g(A) for all A, x(Z_n^2) = k } is the base polyhedron of the
    integral supermodular function g (g(empty) = 0, integer valued). Its integer points form an
    M-convex set: for x, y in P cap Z^N and any i with x_i > y_i there is j with x_j < y_j and
    x - e_i + e_j in P cap Z^N.
(d) The 0/1 points of P are exactly B_s by (1) (|t| = k = g(Z_n^2)). For 0/1 vectors, M-convexity
    is the basis exchange axiom: x_i = 1 > y_i = 0 gives j with x_j = 0, y_j = 1 and
    x - e_i + e_j in B_s. Hence B_s is a matroid base family when it is nonempty.
(e) Checks: the basis exchange axiom holds by brute force for n = 3, k = 2..5 and n = 4, k = 2..5
    (3 random s each); supermodularity of g checked exhaustively for n = 3, k = 4 (3 random s) and
    g(Z_n^2) = k in every case.

## 3. Algorithm (zcount3.c)
zcount3.c computes Z(n,k) = sum over s of (C(N,k) - |B_s|) with s running over representatives of the
6n^2 affine symmetries (translations and the S3 permuting {0,e1,e2}), weighted by orbit size.
For each s: a flow saturating every column is computed (augmenting paths, each u capped at 2); the
deficits d(u) = 2 - f(u) total k. Then a DFS over t in increasing order:
  - a deficit can be moved from u to u' along a directed alternating path of the residual digraph
    (arc u->v for an unused edge, v->u for a used edge); reach(src) returns all vertices reachable
    from a set of deficit sources;
  - one deficit left: the feasible last elements are exactly reach(def[0]); the rest are forbidden
    completions, counted as |allow \ reach|;
  - several deficits: with R = reach(all deficits), any p in allow outside R cannot start a base
    extension, so all C[rest][nd-1] completions are forbidden; otherwise place a deficit at p
    (removing it from the deficit list, or moving it there by an alternating path flip) and recurse.
Correctness (from the residual network; Section 2 is not needed): the difference of two column-saturating flows is a
circulation in the residual digraph. The search keeps a flow with deficit >= 1 on the chosen prefix Q, one unit fixed at
each element of Q and the other units movable. A vertex can carry deficit 2, so this need not be a 0/1 point. If p is not
reachable from a movable unit, no column-saturating flow has deficit >= 1 on Q + p, so every completion is forbidden. With
one movable unit left and p outside Q, t = Q + p is feasible iff p is reachable from it. Every t is decided exactly once.

## Addendum (2026-12-28, n=5 check)
n=5, k=4 (s random): all 12,650 t are feasible (free matroid of rank 4); exchange axiom holds on
4,000 random pairs. n=4, k=5 gave 4,364 bases (non-trivial) with exchange holding.
