# Withdrawal: Z(6,6), Z(6,7), Z(6,8), Z(6,9) (2026-12-28)

Withdrawn values (undercounts, not exact values):
  Z(6,6) = 5,342,758,128
  Z(6,7) = 344,222,858,304
  Z(6,8) = 11,117,843,800,740
  Z(6,9) = 208,920,271,425,660

Reason: the code counted only pairs with a direct 5x5-box certificate for (s,t) and left out pairs
certified only through the reversal (I(t), I(s)). For k = 7, 8, 9 the 5x5-box localization is also
not proved, and sampled tests show that direct plus reversed box certificates still miss pairs.

How it was found: an independent max-flow feasibility test built from the row and column
constraints (flow2.c). Every forbidden pair it reports also passes the cut criterion for an
explicit A.

Why the earlier check missed it: the brute-force differential used the same certificate family as
the code.

Limits: no replacement values in this correction, and no estimates presented as exact. The n=5
values and the weight-five formula do not use this code.

## Sample table (flow2.c, n=6, random pairs)

| k | pairs | box family | star family | forbidden (flow) | missed by star |
|---|---|---|---|---|---|
| 6 | 2,000,000 | 1,189 | 3,922 | 3,922 | 0 |
| 7 | 1,500,000 | 10,492 | 17,701 | 19,661 | 1,960 |
| 8 | 1,200,000 | 12,525 | 25,749 | 30,220 | 4,471 |
| 9 | 800,000 | 21,800 | 39,147 | 46,382 | 7,235 |

Also k=6 with 6 random s against all 1,947,792 t: star 14,112, flow 14,112. No false positives
in any run.

Build: gcc -O3 -march=native -fopenmp -o flow2 flow2.c
Run: ./flow2 K nS nT seed boxfile starfile   (nT=0 means all t; n=6 only)
