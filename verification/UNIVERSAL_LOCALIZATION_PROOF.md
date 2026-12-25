# Universal 4x4 localization and the exact Z(n,5) formula (assembly)

Definitions as in DENSE_REVERSAL_LEMMA.md.

Lemma 1 (q<=4). If D(A;s,t)>0 with |s|=|t|=5 then q(A)<=4:
   D = |s∩B| - |t∩A| - q <= 5 - 0 - q, so q <= 4.
Lemma 2 (q=4). For n>=4 no q<=3 obstruction has positive deficit (complete-support theorem:
   q<=3 => min(b, N-a) <= q => D<=0). Hence q(A)=4, |s∩B(A)|=5 (s⊆B(A)) and t∩A=empty.
Lemma 3 (component additivity). Define adjacency on L: two vertices adjacent iff they share a
   right neighbour (differences +-e1, +-e2, +-(e1-e2): triangular lattice). If A=⊔A_i are the
   components then right neighbourhoods are pairwise disjoint, d(A)=Σd(A_i), q(A)=Σq(A_i),
   B(A)=⊔B(A_i), and D(A;s,t)=ΣD(A_i;s,t). Hence some component has positive deficit; take it
   connected. (Elementary; verified.)
Lemma 4 (sparse localization). Let A be connected with D(A;s,t)>0, q=4, and suppose A has an
   empty row. Then: (i) no row is full (empty+full row ⇒ q≥n by the telescoping row inequality;
   n≥5>4); (ii) every occupied row is partial, hence contributes ≥1 to q ⇒ ≤4 occupied rows;
   (iii) with an empty row no column is full; by the transposed (x<->y) inequality every
   occupied column is partial ⇒ ≤4 occupied columns; (iv) A connected in the triangular
   adjacency ⇒ the occupied rows form a cyclic interval and the occupied columns form a cyclic
   interval (projections of a connected set are connected in each cycle). Hence A lies in a
   translated cyclic 4x4 box.
   Status: proof sketch valid modulo (a) the transposed inequality and (b) the projection
   argument; verified exhaustively at n=5 (1100 local; 800 dense; none mixed).
Lemma 5 (dense reversal). If A is dense, A'=I(R\B(A)) has an empty row and
   D(A';I(t),I(s))>0 (DENSE_REVERSAL_LEMMA.md).
Theorem (universal localization). For n>=5 every violated weight-5 pair (s,t) has either a
   positive-deficit certificate in a translated 4x4 box, or (I(t),I(s)) does.
   Proof: choose a violated cut; pass to a connected component (Lemma 3); if sparse use Lemma 4,
   if dense use Lemma 5 and then Lemma 4 on A'.
Theorem (exact enumeration). Using the exhaustive 4x4 classification (129 qualifying subsets,
   all q=4; 219/219 certificate containment), every localized violated pair lies in F*; with the
   reversal also in R(F*). Hence forbidden pairs = F* ∪ R(F*) and
   Z(n,5) = 6N[C(N-5,5)+C(N-7,5)] - 36N^2 + 573N,  N=n^2, n>=5.
   Verified exactly at n=5 (3,602,625 by two independent enumerations).
   General n: the finite classification is n-independent (same 129 shapes), and the universal
   reduction is proved modulo the two sketched items in Lemma 4.
