# Quantitative lower bound for Z(n,5)

Theorem. For n>=5, with A_n the triangular witness (a=10,b=6,c=12,d=6,q=4),
every ordered pair (s,t) with |s|=|t|=5, supp(t)∩A_n=∅ and supp(s)⊆B(A_n) (a 5-subset of the
6-element B(A_n)) satisfies D(A_n;s,t)=2a−2b−c+|s∩B|−|t∩A|=20−12−12+5=1>0, hence is forbidden.
Therefore Z(n,5) >= 6 * C(n^2 − 10, 5).
Numerics: n=5: 6*C(15,5)=18,018 (total pairs C(25,5)^2=2.82e9; density ≥6.4e-6);
n=6: 6*C(26,5)=6*65,780=394,680; n=7: 6*C(39,5)=6*575,757=3,454,542;
n=8: 6*C(54,5)=6*3,162,510=18,975,060.
n=4: A has b=9: pairs with |t|=5 ⊂ N−A (C(6,5)=6) and |s|=5 ⊂ B(A) (C(9,5)=126) give
6*126=756 forbidden pairs (D=20−18−6+5=1).
Complement: by symmetry the same count applies at weight N−5: Z(n,N−5) >= 6*C(n^2−10,5).

Caveats: counting pairs satisfying the cut condition; two different witnesses may overlap;
a single witness family is used here (safe, no inclusion-exclusion needed).
