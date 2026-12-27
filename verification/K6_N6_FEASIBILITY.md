# Exact Z(6,6): feasibility probe (Cycle 132)

Setup: n=6, N=36, k=6. By the weight-six localization theorem every violated cut has a
certificate A in a translated 5x5 box (or its reversal).

Probe (k6_n6_family.c):
- subsets of the 5x5 box with q<=5 and |B|>q: 61,855 (the 3,400 figure in BOX5_CLASSIFICATION
  used extra restrictions).
- after translating over all 36 box positions and deduping: 1,345,862 distinct certificates A.
- for random 6-subsets s: mean active certificates (j = |s cap B|-q-1 >= 0) = 8,250, max 17,774.

Naive union counting cost: 8,250 * 30,434 words per s (t-space 1,947,792 bits) = 2.5e8 word
ops per s, x 1.95e6 s = 4.9e14 word ops: too slow without dominance pruning (and the pruning
test itself is O(na^2) = 6.8e7 per s).

Conclusion: exact Z(6,6) needs either (a) a much smaller minimal-certificate family (the 54
minimal shapes plus reversal instead of all 1.35M supersets), or (b) an inclusion-exclusion
over the 54 shapes. Not yet computed.
