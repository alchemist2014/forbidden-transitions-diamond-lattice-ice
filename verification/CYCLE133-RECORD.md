> WITHDRAWN 2026-12-28: the n=6 values in this file (Z(6,6)..Z(6,9)) are undercounts, not exact values; see WITHDRAWAL-n6-20261228.md.

# Cycle 133 — BUG in the k=6 n=6 run: 32-bit masks for a 36-site lattice

Found: k6_n6_family.c / k6_n6b.c used uint32_t masks with bit indices up to 35.
`1u<<35` is undefined behaviour and gcc constant-folds it to 0, so sites 32..35 (row x=5)
were dropped. Symptom: box shapes 61,855 (vs the correct 3,400 from BOX5_CLASSIFICATION).

Fix: uint64_t masks everywhere (k6_n6_family64.c -> k6_n6_family64.txt, k6_n6b64.c).
  box shapes: 3,400  (matches BOX5_CLASSIFICATION.md)
  family after translate+dedupe: 28,692 (was 1,345,862)
  chunk 0..200: 8,051,589  (hitcap 0, maxnu 1)
  chunk 0..20000: 431,032,758 (hitcap 0, maxnu 4)
  k6_diff64: idx 64 -> na 140, nu 1, brute force 736,281 = C(31,6) (5-point shape, t disjoint)
The previously reported Z(6,6) = 2,231,353,355,909 is INVALID (32-bit bug). Re-running with the
64-bit code on 5 rented servers.

## Corrected result (64-bit code)
Z(6,6) = 5,342,758,128   (= 36 * 148,409,948; fraction 0.001408 of C(36,6)^2)
Ranges: 0..389559 1,730,803,578 | 389559..779118 917,105,662 | 779118..1168677 859,959,559
        | 1168677..1558236 660,629,014 | 1558236..1947792 1,174,260,315
Coverage: 100 chunks tile 0..1,947,792 exactly.
Differential: brute-force sum over the first 200 s = 8,051,589 = chunk 0..200 exactly.
All instances destroyed.
