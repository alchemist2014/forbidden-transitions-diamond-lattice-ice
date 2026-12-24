# All-sectors proof details and gap closing (cycle 11 review items)

Case C, h=3 (explicit).
Rows: nonempty rows at most 3, at least one empty row. q_i>=1 each so h<=3 and sum q <=3 ⇒ all q_i=1
when h=3. From q_i >= r_i - r_{i-1} we get r_i <= q_i + r_{i-1} = 1 + r_{i-1}.
Classify cyclic arrangements of <=3 nonempty rows among n>=4 rows (at least one empty):
- h=1: predecessor empty ⇒ sum r_{i-1} = 0.
- h=2 separated: both predecessors empty ⇒ 0.
- h=2 consecutive: first row's predecessor is empty ⇒ sum = r_first <= q_first <= 2.
- h=3 three separated: all predecessors empty ⇒ 0.
- h=3 pair + isolated: pair's first has empty pred; isolated has empty pred; sum = r_first <= 1.
- h=3 consecutive: pred(0)=0 ⇒ r_1<=1, r_2<=2 ⇒ sum = r_1 + r_2 <= 3.
So in every arrangement sum_{occ} r_{i-1} <= h. Combined with b_i <= r_{i-1}+q_i-1 (partial rows)
gives b <= q.

Case D, telescoping (explicit).
Let U = {i: 0<r_i<n} (partial), F = {i: r_i=n} (full, nonempty set), no empty rows.
Partition U into maximal cyclic runs of consecutive indices. Each run is followed by a full row
(since no empty rows, and the run is maximal). Assign to each run rho the following full row f(rho);
distinct runs have distinct following full rows (a full row has a unique predecessor run because
a maximal run's successor is a full row and any full row preceding a partial row belongs to no run).
Let Q_rho = sum_{i in rho} q_i + q_{f(rho)}. A full row following a partial row has
q = u_{i-1} (its d equals |R_{i-1}|); a full row after a full row has q=0 and is not allocated.
So sum_rho Q_rho <= q.
For j=1..h (run length h, rows rho_1..rho_h): u_j - u_{f} = sum_{i=j+1}^{f} (u_{i-1}-u_i) <= sum_{i=j+1}^{f} q_i <= Q - j
since sum_{i in rho, i<=j} q_i >= j (each partial q_i>=1). With u_f=0: u_j <= Q-j.
Then sum_{j} u_j <= sum_j (Q-j) = hQ - h(h+1)/2.
h=1: <= Q-1 <= Q. h=2: <= 2Q-3 <= Q for Q<=3. h>=3: u_h>=1 and u_h <= Q-h ⇒ Q>=h+1>=4,
contradiction with Q<=3. So each run has sum of holes <= Q_rho, total holes sum u_i <= sum Q <= q.
All-full configuration: q=0, holes=0.
Together with Cases A, B (q>=n for n>=4), for q<=3 we obtain min(b, N-a)<=q.
