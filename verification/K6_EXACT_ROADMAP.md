# Roadmap to exact Z(n,6)

Known: k=6 localization to 5x5 box (n>=6); 54 minimal shapes (33 five-point q=4, 21 six-point q=5);
bound 6N*C(N-6,6) - 9N^2 + 171N (n>=6) from the 3 six-point classes and their reversals.
(CORRECTED 2026-12-29: the 21 literal minimal six-point subsets of the 5x5 box are 3 translation
classes, so the family is 3N*C(N-6,6), 9 type pairs, 171 displacements; the old numbers
21N/441/8517/42N counted translates as distinct.)

Steps needed for an exact formula:
1. Union over the 33 five-point subsets (= 3 translation classes): s is a 6-set containing some translate of some S_b
   (3 shapes, each 5 points). Count |S| = #{s : exists (b,v) with S_b+v subset s} by
   inclusion-exclusion over the (b,v) pairs (N*3 of them), i.e. count 6-sets containing at
   least one of 3N given 5-subsets. Overlaps happen when s contains two such 5-subsets:
   possible if two translates of S_b are both in s (they differ by one element).
2. Pair the s-family with the t-families (t avoids A_b+v, 5 points) and with the reversal
   families; count intersections of the corresponding product sets.
3. Assemble |F6 union R(F6)| as in k=5 (displacement analysis over 54x54 type pairs).
This is a larger combinatorial computation than the k=5 case; not yet done.
