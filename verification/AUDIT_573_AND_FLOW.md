# Independent audit: 573 displacement count, indexing, flow check

1. 573 via sumsets: with the six types i in B0=((-2,3),(-1,2),(-1,3),(0,1),(0,2),(0,3)),
   S_i = B0 \ {b_i}, A_i = Ab[b_i] for b in {(-2,3),(0,1),(0,3)} else A7, the matrix
   |(A_i + S_j) ∪ (A_j + S_i)| equals exactly
   13 16 16 14 16 14 / 16 18 18 16 18 16 / 16 18 18 16 18 16 /
   14 16 16 13 16 14 / 16 18 18 16 18 16 / 14 16 16 14 16 13, sum 573.
2. 573 via failing relative shifts: for all n in {5,6,7,8,10,15,16,20,30,40} the count of
   (i,j,w) with the compatibility condition failing is 573, giving |F*∩R(F*)| = 36N^2 − 573N.
   AUDIT FINDING: an intermediate check gave 386 because sets were compared without reduction
   mod n (negative coordinates vs mod-n coordinates); after normalising all sets mod n the
   count is 573. All scripts doing set operations on translated coordinates must normalise.
3. Independent max-flow check (Dinic, no use of the cut formula): 120 random pairs from F*
   at n=5 and n=6 are all infeasible (max flow < D); 60 random weight-5 pairs at each n are
   all feasible. Confirms the violated/feasible classification independently.
4. n=6: formula gives Z(6,5)=62,325,828 = 2|F*|−|F*∩R(F*)| with |F*|=31,175,928,
   |F*∩R(F*)|=26,028 (36*1296−573*36).
5. Weight-six box data: 4x4 subsets with q<=5, |B|>q: 823 total (129 at q=4, 694 at q=5).
