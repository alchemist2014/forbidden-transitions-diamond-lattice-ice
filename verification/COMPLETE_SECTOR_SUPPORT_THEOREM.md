# Complete sector-support theorem (n>=4)

Theorem. For n>=4 and 0<=k<=N=n^2: the weight-k block of T_n has complete support
(all equal-weight ordered pairs (s,t) with |s|=|t|=k satisfy T_n(s,t)>0)
if and only if min(k, N-k) <= 4.

Proof sketch (verified):
- Complement symmetry: T_n(s,t) = T_n(1-s,1-t) (bijection: complement all internal binary
  edge variables; constraints a+b+c=2-t and a(x,y)+b(x-1,y)+c(x,y-1)=2-s are preserved
  when (a,b,c,s,t) -> (1-a,1-b,1-c,1-s,1-t) because 3-2=1... check: sum 1-a+1-b+1-c = 3-(2-t)=1+t;
  need = 2-(1-t)=1+t ✓; same for the B constraint. Verified numerically for T3 exactly:
  T[s,t]=T[511-s,511-t] for all s,t).
- Lower bound (cycles 10-11): forbidden transition requires q(A)<=k-1; if k<=4 then q<=3 and
  the row-decomposition proof shows min(b,N-a)<=q, hence no forbidden transition. By
  complement, if N-k<=4 no forbidden transition either.
- Upper bound: for 5<=k<=N-5 a forbidden transition exists:
  * n>=5: triangular A (a=10,b=6,c=12,d=6,q=4): Dmax(A,k)=min(k,6)-max(0,k+10-N)-4 > 0 for
    5<=k<=N-9; complement gives 9<=k<=N-5; for N>=25 the two intervals cover 5<=k<=N-5.
  * n=4: the same A has b=9: Dmax(A,k)=min(k,9)-max(0,k-6)-4>0 for 5<=k<=10; complement
    gives 6<=k<=11; union 5<=k<=11 = 5<=k<=N-5.
- Therefore exactly ten sectors are completely supported (k=0..4 and N-4..N), and
  N-9 sectors contain forbidden transitions (for k=0..N).
