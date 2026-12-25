# 5x5 box classification (q<=5)

Ordinary-integer incidence on {0..4}^2 (right vertices (x,y),(x+1,y),(x,y+1)): 3,400 subsets
satisfy q<=5 and |B|>q (129 of them at q=4 are the 4x4-box ones plus more; distribution recorded
in the run output). This is the natural box for a k=6 localization at n>=6: if every q<=5
obstruction at n>=6 has an empty row or column, then q=5<n forces <=5 occupied rows and <=5
columns, i.e. a cyclic 5x5 box.
Supporting evidence: random dense search at n=6 (200,000 dense subsets) found no q<=5, b>=6 set;
hill climbing over dense sets at n=6 reached only q=6 (e.g. the diagonal plus (4,5),(5,5)).
