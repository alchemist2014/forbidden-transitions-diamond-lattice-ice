#!/usr/bin/env python3
"""Publication verification gate for exact Z(5,k) values.
Checks the translation-divisibility invariant: for prime p and p not dividing k,
p^2 divides Z(p,k). Monte Carlo agreement is only a sanity check, never a certificate."""
import math
EXACT = {5: 3602625, 6: 296516825, 7: 6034849325, 8: 56921790000,
         9: 303651970900, 10: 1007526957985}
def gate(vals=EXACT, p=5):
    ok = True
    for k, v in sorted(vals.items()):
        if k % p == 0:
            cond = (v % p == 0)
            rule = f"{p} | Z(5,{k})"
        else:
            cond = (v % (p*p) == 0)
            rule = f"{p*p} | Z(5,{k})"
        print(f"k={k}: {v}  {rule}: {'OK' if cond else 'FAIL'}")
        ok &= cond
    return ok
if __name__ == "__main__":
    raise SystemExit(0 if gate() else 1)
