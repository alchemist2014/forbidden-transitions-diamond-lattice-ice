# Universal 4x4 reduction and the exact weight-five formula — final status

Theorem (universal reduction). Let n>=5 and let (s,t) be a weight-five pair with a violated cut
(i.e. D(A;s,t)>0 for some A). Then either (s,t) has a positive-deficit certificate contained in a
translated cyclic 4x4 box, or (I(t),I(s)) does.

Proof chain (all steps proved; details in the cited files):
1. q(A)<=4 and q=4, s⊆B(A), t∩A=∅ — Lemma S1 + complete-support theorem (cycle 11-12).
2. Component additivity: D(A;s,t)=ΣD(A_i;s,t) and q,B,d additive — SPARSE_LOCALIZATION_THEOREM.md S4.
3. Sparse case (empty row): Lemma S3 — A in a cyclic 4x4 box.
4. Dense case: DENSE_REVERSAL_LEMMA.md — A'=I(R\B(A)) has an empty row and D(A';I(t),I(s))>0;
   then step 3 applies to A'.
Hence the reduction holds for all n>=5.

Theorem (exact enumeration). For n>=5, N=n^2:
   Z(n,5) = 6N[C(N-5,5)+C(N-7,5)] - 36N^2 + 573N,
   Z(n,N-5) = Z(n,5).
Proof: forbidden pairs = F* ∪ R(F*) by the reduction + the 129-set classification (all q=4;
219/219 certificate containment) + 573 displacement bound; |F*|=3N[C(N-5,5)+C(N-7,5)];
|F*∩R(F*)|=36N^2-573N (573 forbidden displacements in dx∈[0,4], dy∈[-6,-2]).
Verified exactly at n=5 (3,602,625, two independent enumerations); values n=6,7,8 from formula.

Status of sub-results: all PROVED, with the finite classification computational (exhaustive 2^16).
Remaining optional work: Lean formalisation; direct n=6 exhaustive enumeration; journal submission.
