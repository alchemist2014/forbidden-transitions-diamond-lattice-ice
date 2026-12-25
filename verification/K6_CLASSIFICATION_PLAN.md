# Weight-six analysis (partial)

For |s|=|t|=6, D(A;s,t) = |s∩B(A)| − |t∩A| − q(A) > 0 requires q<=5; complete-support
theorem excludes q<=3, so q in {4,5}.

q=4 case. Need |s∩B| − |t∩A| >= 5. Possibilities:
  (|s∩B|,|t∩A|) = (5,0), (6,0), (6,1).
  - 5-point certificates A_b (a=5, |B|=5, q=4): any s ⊇ S_b (|s|=6, extra point x ∉ S_b,
    N−5 choices) with t a 6-subset of comp(A_b) gives D=5−0−4=1>0. Candidate family size
    3N(N−5)C(N−5,6) before overlaps.
  - 7-point A7 (a=7, |B|=6): s=B (1 choice) and t ⊂ comp(A7) (C(N−7,6)) gives D=2; also
    s⊆B with |s∩B|=5 and t⊂comp(A7) gives D=1: 6*C(N−7,6) more.
  - 10-point A: s with |s∩B|=5 (6 choices) and t⊂comp(A) size 6: C(N−10,6).
q=5 case (from the 694 q=5 subsets of the 4x4 box): need |s∩B|=6 (b>=6) and t∩A=∅.
  These include new shapes (not from the q=4 certificates), so the k=6 classification is
  strictly richer than k=5.

Open: (i) whether the universal 4x4 localization extends to q=5 (row/column argument used
q < n; for n=5 and q=5 the inequality q>=n does not contradict); (ii) overlap counts among
these families; (iii) exact Z(n,6).
