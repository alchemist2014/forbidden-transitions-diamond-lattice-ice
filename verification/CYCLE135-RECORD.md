> WITHDRAWN 2026-12-28: the n=6 values in this file (Z(6,6)..Z(6,9)) are undercounts, not exact values; see WITHDRAWAL-n6-20261228.md.

# Cycle 135 record — Z(6,7)

Z(6,7) = 344,222,858,304  (= 36 x 9,561,746,064; fraction 0.004940 of C(36,7)^2)

Method: k7_n6_orb.c — 5x5-box certificates with Dmax(A,7)>0: 27,613 box shapes -> 372,708 after
translation -> 35,172 after static dominance pruning (A' subset A, q'<=q, B' superset B; fixpoint).
Weight-7 subsets: 8,347,680 = 36 x 231,880; 7 is coprime to 2 and 3 so every translation orbit has
size 36 (no nonzero translation fixes a 7-subset); orbit-weighted sum = direct count.
Chunks of 5,000 representatives: 47 chunks tile 0..231,880; hitcap 0, maxnu <= 5.
GRAND 344,222,858,304.

## Differential check
Brute force over the first 200 orbit representatives (all 8,347,680 t checked per rep):
91,156,455; times 36 (orbit size) = 3,281,632,380 = chunk 0..200 of k7_n6_orb exactly.
