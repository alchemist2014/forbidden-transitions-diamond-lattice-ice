# Localization check at n=5 (exhaustive)

Exhaustive over all 2^25 subsets of Z_5^2: 2026 subsets satisfy q(A)<=4 and |B(A)|>q(A)
(1900 with q=4).
Localization: 1100 fit in a cyclic 4x4 box (some row and some column empty); for the remaining
926, the reversal A' = I(R \ B(A)) fits in a cyclic 4x4 box. So every qualifying subset at n=5
is localized up to reversal (0 exceptions).
Union check: union over all 2026 qualifying A of {(s,t): |s|=|t|=5, s subset B(A), t cap A=empty}
has size 3,602,625 = |F* union R(F*)|. Hence Z(5,5) = 3,602,625 exactly (computed, not just a bound).
