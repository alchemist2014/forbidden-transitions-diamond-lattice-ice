# Translation divisibility lemma

Let p be a prime, G = Z_p^2 act on pairs (s,t) of k-subsets of Z_p^2 by simultaneous translation
v: (s,t) -> (s+v, t+v). The violation predicate is G-invariant because
D(A+v; s+v, t+v) = D(A; s, t) (B(A+v) = B(A)+v, q(A+v) = q(A)).

Lemma. If p does not divide k, then every G-orbit on the set of pairs (s,t) has size p^2;
hence Z(p,k) is divisible by p^2.

Proof. A pair is fixed by v != 0 iff s+v = s and t+v = t. Since v has order p, its orbits on
Z_p^2 are cosets of <v>, of size p; a v-invariant subset is a union of these orbits, hence has
cardinality divisible by p. p does not divide k, so no k-subset is v-invariant, and the
stabilizer is trivial. Therefore every orbit has size |G| = p^2.  []

Corollary (used as an audit invariant). Z(5,5), Z(5,6), Z(5,7), Z(5,8), Z(5,9) must all be
divisible by 25; for k = 10 = 2*5, a 10-subset can be a union of two 5-cycles (invariant under
a subgroup of order 5), so only 5 | Z(5,10) is forced.

Consequence in this campaign: Z(5,8) = 56,878,001,090 = 15 (mod 25) failed the invariant and
exposed the cap-600 truncation in k8_dom2.c (see AUDIT_MOD25.md).
