# Weight-six localization to a 5x5 box (n>=6)

Theorem. Let n>=6 and let (s,t) be a weight-6 pair with a violated cut (D(A;s,t)>0 for some A).
Then some certificate for (s,t) or for (I(t),I(s)) is contained in a translated cyclic 5x5 box.

Proof.
1. D>0 => q(A) <= 5 (since |s∩B|-|t∩A| <= 6) and q(A)>=4 (complete-support theorem rules out
   q<=3). So q in {4,5}.
2. q=4: this is the k=5 situation (q<n); the k=5 universal localization (4x4 box, or reversal)
   applies verbatim, hence a 4x4 (so 5x5) box.
3. q=5, A has an empty row: no row is full (empty+full row => q>=n>=6>5); every occupied row is
   partial => at most 5 occupied rows; with an empty row no column is full => at most 5 occupied
   columns; by connectedness (component reduction, D additive) the occupied rows and columns of
   a positive-deficit component are cyclic intervals of length <=5. So the component lies in a
   translated cyclic 5x5 box.
4. q=5, A has no empty row: if every row were partial then q>=n>=6>5, contradiction; so some row
   is full, hence B(A) contains a full row, hence A'=I(R\B(A)) has an empty row; by the reversal
   lemma D(A';I(t),I(s))>0 and q(A')<=5, so step 3 applies to A'.
QED.

Note: the box is 5x5 (not 4x4) because q=5 < n only for n>=6 and a partial row contributes >=1
with equality possible for 5 rows. The 5x5 box classification (q<=5, |B|>q, ordinary incidence)
has 3,400 subsets (BOX5_CLASSIFICATION.md). At n=5, q=n=5 dense all-partial obstructions exist
(diagonal-type, 1,160 sets) and the argument breaks.

Dense q<=5 sets do exist at n=6 (found a dense q=4, b=31 set with a=29 by hill climbing), so
step 4 is needed; the empty-row claim is false in general.
