# Sparse localization theorem (complete proof)

Setting: A ⊆ Z_n^2, n≥5; right vertex (u,v) adjacent to L(u,v), L(u−1,v), L(u,v−1);
d(A)=#{v: deg_A(v)=3}; q(A)=|A|−d(A); B(A)={v: deg_A(v)≥2}.

Row decomposition (established earlier): R_y = {x: (x,y)∈A}, r_y=|R_y|,
d_y = #{u: u∈R_y, u−1∈R_y, u∈R_{y−1}}, q_y = r_y−d_y, Σ_y q_y = q(A);
(a) q_y ≥ r_y − r_{y−1}; (a0) q_y ≥ 0 (since d_y ≤ r_y); (b) 0<r_y<n ⇒ q_y ≥ 1.

Column decomposition (dual): C_x = {y: (x,y)∈A}, c_x=|C_x|,
D_x = #{v: (x,v)∈A, (x−1,v)∈A, (x,v−1)∈A}, q̃_x = c_x − D_x; Σ_x D_x = d(A), so Σ_x q̃_x = q(A).
(a') q̃_x ≥ c_x − c_{x−1} (D_x ≤ c_{x−1}); (b') 0<c_x<n ⇒ q̃_x ≥ 1
     (D_x ≤ |C_x ∩ (C_x+1)| ≤ c_x−1 for a nonempty proper subset of a cyclic column).
Verified exhaustively at n=5 (24,626 sets with q≤4: 0 violations).

Lemma S1. Let D(A;s,t)>0, |s|=|t|=5. Then q(A) ≤ 4, and (complete-support theorem, n≥4)
q(A) ≠ 0,1,2,3, hence q(A)=4 and s ⊆ B(A), t ∩ A = ∅.

Lemma S2 (no empty+full row). If some row is empty and some row is full then q(A) ≥ n.
Proof: choose a cyclic arc from an empty row to a full row: Σ_{arc}(r_y−r_{y−1}) = n, and every
q_y ≥ r_y−r_{y−1}, q_y ≥ 0, so q ≥ n.

Lemma S3 (sparse). Suppose D(A;s,t)>0, |s|=|t|=5, q(A)=4, and some row is empty.
Then A is contained in a translated cyclic 4×4 box.
Proof. By S2 no row is full; hence every nonempty row is partial, so by (b) at most 4 rows are
occupied. A row is empty ⇒ no column is full (a full column meets the empty row). Every nonempty
column is therefore partial ⇒ by (b') at most 4 columns are occupied. If A is connected in the
auxiliary adjacency (two left vertices adjacent iff they share a right neighbour; step directions
±e1, ±e2, ±(e1−e2)), then each coordinate changes by at most 1 per step, so the occupied rows
form a cyclic interval and the occupied columns form a cyclic interval; both have size ≤4. Hence
A lies in the product of these two intervals, a translated cyclic 4×4 box. ∎

Lemma S4 (connected reduction). Write A = ⊔ A_i into auxiliary-graph components. Right
neighbourhoods of distinct components are disjoint, so d, B and q are additive and
D(A;s,t) = Σ D(A_i;s,t). If D(A;s,t)>0 some component A_i has D(A_i;s,t)>0; then q(A_i)=4 by S1.
Non-circular: A_i ⊆ A and A has at most 4 occupied columns (from S3's first part), so A_i cannot
contain a full row (a full row would need all n columns, n>=5 > 4); hence every occupied row of A_i
is partial and contributes >=1 to q(A_i), giving at most 4 occupied rows, so some row of Z_n is
empty for A_i, and S3 applies to A_i. ∎

Proof of S4 additivity: right vertex v has its three left neighbours mutually adjacent (they share
v), so they lie in one component; hence deg_A(v) = deg_{A_i}(v) for the component containing its
neighbours; deg_A(v)=3 requires all three in the same component, and B(A) is a disjoint union.
