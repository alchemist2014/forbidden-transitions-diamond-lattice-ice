> WITHDRAWN 2026-12-28: the n=6 values in this file (Z(6,6)..Z(6,9)) are undercounts, not exact values; see WITHDRAWAL-n6-20261228.md.

# Cycle 137 record — Z(6,9)

Z(6,9) = 208,920,271,425,660  (divisible by 36; fraction 0.02357 of C(36,9)^2 = 8.863e15)

Method: k9_n6_orb.c — orbit representatives of 9-subsets under Z_6^2 with weights (36 generic, 12 for
the orbits with an order-3 stabiliser), 2,615,140 orbits, weight sum 94,143,280; family
k9_family_pruned.txt (1,454,976 certificates after static dominance pruning); used-A filter.
Coverage: laptop chunks [0, 1,300,000) + Vast instances for
  1,300,000..1,628,785  GRAND 21,031,871,184,948
  1,628,785..1,957,570  GRAND 20,397,208,898,604
  1,957,570..2,286,355  GRAND 14,894,665,049,928
  2,286,355..2,615,140  GRAND  7,614,720,156,228
laptop part [0,1,300,000) = 144,981,806,135,952 (2,600 chunks of 500, no gaps).
TOTAL 208,920,271,425,660; hitcap 0 throughout, maxnu <= 22.

Differential check: brute force over reps 0..9 = 249,584,960; orbit sum = 8,710,367,352 =
36 x 249,584,960 - 24 x 11,445,467, consistent with rep 9 having weight 12 (verified by k9_wt).
