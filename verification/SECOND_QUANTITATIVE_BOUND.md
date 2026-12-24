# Second quantitative bound

Theorem (union bound). For n>=5:
  Z(n,5) >= |F union R(F)| = 2|F| - |F cap R(F)| >= 12 N C(N-10,5) - 36 N^2.
With the exact computed overlaps: n=4: 23,616; n=5: 895,500; n=6: 28,397,412.
Compare with the first bound 6N C(N-10,5) = |F|: the union expression beats it exactly when
|F cap R(F)| < |F| (true: 576 < 12096 at n=4; 5400 < 450450 at n=5; 19548 < 14208480 at n=6).
With the crude overlap 36N^2 the bound beats |F| whenever C(N-10,5) > 6N, which holds for all n>=5
(n=5: C(15,5)=3003 > 150); at n=4 the exact overlap gives 23,616 > 12,096.
Asymptotics: 12N C(N-10,5) ~ 12N * N^5/120 = N^6/10 = n^12/10.
Density (same-weight pairs C(N,5)^2 ~ N^10/14400): rho(n,5) >= (N^6/10)/(N^10/14400)
  = 1440/N^4 (1+o(1)), improving the 720/N^4 coefficient of the first bound.
Upper comparison: trivial Z(n,5) <= C(N,5)^2 ~ N^10/14400 (no matching bound known).
