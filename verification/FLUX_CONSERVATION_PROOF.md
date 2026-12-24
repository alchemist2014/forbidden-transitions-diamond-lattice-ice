# Weight conservation for the diamond layer transfer matrix

Setup. Layer of the diamond lattice D_n: A(x,y), B(x,y), x,y in Z_n. At each A(x,y)
there are four incident edges: 0 = to B(x,y), 1 = to B(x+1,y), 2 = to B(x,y+1), 3 = the
crossing edge to B(x,y+1 in z) (the next layer). An Eulerian orientation gives out-degree 2
at every vertex. Let a,b,c in {0,1} be the indicators that 0,1,2 are out-edges of A(x,y),
and let t(x,y) = 1 iff edge 3 is an out-edge of A(x,y) (this is the "out" state). Let
s(x,y) = 1 iff the crossing edge from the layer below is an in-edge of B(x,y).

A-constraint:   a(x,y) + b(x,y) + c(x,y) = 2 - t(x,y).                (1)
B-constraint:   a(x,y) + b(x-1,y) + c(x,y-1) = 2 - s(x,y).            (2)

Sum (1) over the n^2 cells:  sum(a+b+c) = 2n^2 - sum(t).
Sum (2) over the n^2 cells:  sum(a+b+c) = 2n^2 - sum(s), because the shifts
x -> x-1 and y -> y-1 permute Z_n^2.
Hence sum(s) = sum(t): the Hamming weight of the state is conserved by T.

Verified numerically on T_3 (512 states): all 48,566 nonzero entries have
weight(s)=weight(t); the allowed same-weight pairs number sum_k C(9,k)^2 = C(18,9)=48,620.

The 54 missing entries. 54 = 27 (weight 4) + 27 (weight 5); complement-closed
(if (s,t) missing then (511-s,511-t) missing); invariant under the 9 translations;
not rotation-invariant; Hamming distance s^t is 4 (18 pairs) or 8 (36 pairs).
Each of the 27 weight-4 source states misses exactly one target. No simple orbit
description found yet; list in MISSING_54_ENTRIES.csv.
