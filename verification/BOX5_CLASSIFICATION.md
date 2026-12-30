# 5x5 box classification (q<=5)

Ordinary-integer incidence on {0..4}^2 (right vertices (x,y),(x+1,y),(x,y+1)): 3,400 subsets
satisfy q<=5 and |B|>q (129 of them at q=4 are the 4x4-box ones plus more; distribution recorded
in the run output). This is the natural box for a k=6 localization at n>=6: if every q<=5
obstruction at n>=6 has an empty row or column, then q=5<n forces <=5 occupied rows and <=5
columns, i.e. a cyclic 5x5 box.
Supporting evidence: random dense search at n=6 (200,000 dense subsets) found no q<=5, b>=6 set;
hill climbing over dense sets at n=6 reached only q=6 (e.g. the diagonal plus (4,5),(5,5)).

## Minimal weight-six obstructions in the 5x5 box
Of the 3,400 qualifying sets (q<=5, |B|>q), 3,400 all satisfy min(6,b)-q>0. Inclusion-minimal
ones: 54 = 33 of type (q=4,a=5,b=5) + 21 of type (q=5,a=6,b=6). Up to translation the 33
five-point sets are 3 classes (the certificates A_b) and the 21 six-point sets are 3 classes
(multiplicities 6, 9, 6). The 6x6 box has 21 translation classes of six-point q=5 sets; the 3
classes above are the ones that fit in 5x5 (corrected 2026-12-29).
