# Seven-point obstruction A7

A7 = A minus {(0,0),(0,3),(-3,3)} = {(0,1),(-1,1),(0,2),(-1,2),(-2,2),(-1,3),(-2,3)}.
Verified: |A7|=7, d(A7)=3, q(A7)=4, and B(A7) = B = {(0,1),(0,2),(0,3),(-1,2),(-1,3),(-2,3)}
(the same 6-point set as for the 10-point A).
Consequence: the family F7 = union_v {(s,t): |s|=|t|=5, s subset B+v, t cap (A7+v)=empty}
has |F7| = N * C(6,5) * C(N-7,5) = 6N*C(N-7,5) (disjoint across v by cycle 16 argument since B
unchanged).
Claimed reversed overlap |F7 cap R(F7)| = 36N^2 - 642N (n>=5): NOT yet independently re-verified in
this cycle (would need the same sumset analysis with A7 in place of A).
