# The reversed forbidden family R(F)

F = union over translations v of F_v, where F_v = {(s,t): |s|=|t|=5, s subset B(A_v), t cap A_v = empty}.
Here A_v is the 10-point triangular set (rows 1,2,3,4), and B(A_v) has exactly 6 points, so
|F_v| = C(6,5)*C(N-10,5) = 6*C(N-10,5) and |F| = N*|F_v| = 6N*C(N-10,5) (disjoint by cycle 16).
By cycle 16, |F| = 6N C(N-10,5) and the families are disjoint.
Define R(F) = {(I(t),I(s)) : (s,t) in F}. By the reversal theorem every pair in R(F) is forbidden
with T_n(s,t) = T_n(I(t),I(s)) = 0. |R(F)| = |F|.

Overlap F cap R(F): computed exactly by set intersection.
 n=4: |F|=12,096, |F cap R|=576, |F union R|=23,616
 n=5: |F|=450,450, |F cap R|=5,400, |F union R|=895,500
 n=6: |F|=14,208,480, |F cap R|=19,548, |F union R|=28,397,412
Decomposition: |F cap R| = N * S(n) where S(n) = sum over relative shifts w of
  C(|B(A_0) minus I(A_w)|,5) * C(|I(B(A_w)) minus A_0|,5):
  S(4)=36, S(5)=216, S(6)=543, S(7)=1011, S(8)=1551 (each nonzero term is 36 or 1 at these n).
Crude bound: |F cap R| <= (6N)^2 = 36 N^2 (each pair shares a 5-subset of one of 6N six-point sets).
