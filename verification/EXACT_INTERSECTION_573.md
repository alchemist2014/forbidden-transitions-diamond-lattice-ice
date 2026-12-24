# Improved families: exact intersection 573 and bound

Verified at n=5: |F*|=1,805,400; |F* cap R(F*)| = 8,175 = 36N^2 - 573N; union = 3,602,625.
Verified at n=6: |F* cap R(F*)| = 26,028 = 36N^2 - 573N; n=7: 58,359 = 36N^2 - 573N.
Therefore for n>=5:
  Z(n,5) >= 6N[C(N-5,5) + C(N-7,5)] - 36N^2 + 573N.
Values: n=5: 3,602,625; n=6: 62,325,828; n=7: 569,324,385; n=8: 3,530,190,144 (reproduced).
Asymptotics: 6N * (N^5/60)  (since C(N-5,5) ~ N^5/120 and both terms contribute)
  = 6N * (N^5/120 + N^5/120) = N^6/10 → same leading coefficient 1/10 as before.
