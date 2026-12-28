# Exact values (verified)

Z(5,5) = 3,602,625
Z(5,6) = 296,516,825
Z(5,7) = 6,034,849,325
Z(5,8) = 56,921,790,000   (corrected; cap-600 truncation in earlier run)
Z(5,9) = 303,651,970,900
Z(5,10) = 1,007,526,957,985
Z(6,6) = 5,342,758,128
Z(6,7) = 344,222,858,304
Z(6,8) = 11,117,843,800,740
Z(6,9) = 208,920,271,425,660
Z(n,5) = 6N[C(N-5,5)+C(N-7,5)] - 36N^2 + 573N  (n>=5; N=n^2)

Each value: two independent computations (direct chunked enumeration and translation-orbit
weighted recomputation, or second implementation) and the translation-divisibility gate.
