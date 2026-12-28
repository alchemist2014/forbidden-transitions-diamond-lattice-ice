> WITHDRAWN 2026-12-28: the n=6 values in this file (Z(6,6)..Z(6,9)) are undercounts, not exact values; see WITHDRAWAL-n6-20261228.md.

# Cycle 136 record — Z(6,8)

Z(6,8) = 11,117,843,800,740  (fraction 0.01214 of C(36,8)^2 = 9.157e14; divisible by 18)

Method: k8_n6_orb.c — orbit representatives of 8-subsets under Z_6^2 with weights (36 generic, 18 for
the 510 orbits with an order-2 stabiliser), 840,820 orbits; family k8_family_pruned.txt (266,616
certificates after static dominance pruning); used-A filter per chunk (used <= ~50 per 1000 reps).
841 chunks of 1,000 reps tile 0..840,820; hitcap 0, maxnu <= 5.
GRAND 11,117,843,800,740.

## Differential check
Brute force over reps 0..9 = 35,847,045; x 36 = 1,290,493,620 = chunk 0..10 of k8_n6_orb exactly.
