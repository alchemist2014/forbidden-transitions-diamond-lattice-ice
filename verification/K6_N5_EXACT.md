# Weight six at n=5: minimal obstructions and partial union counts

Qualifying criterion: Dmax(A,6) = min(6,|B|) - max(0, 6+a-N) - q > 0.

n=5 exhaustive (C): 21,480 qualifying subsets (20,280 with q=5).
Inclusion-minimal qualifying subsets: 225 = 75 of (a,b)=(5,5) [q=4], 75 of (6,6) [q=5],
75 of (7,6) [q=4]. (75 = 3N.)

Union over the 225 minimal sets of violated weight-6 pairs: 60,639,000 (61,567,200 emitted).
Union of the five-point family F6b with its reversal R(F6b): 110,862,800.
Hence the minimal sets do not generate all violated pairs (reversal pairs need non-minimal A);
exact Z(5,6) = union over all 21,480 qualifying sets, not yet computed.
Lower bounds: Z(5,6) >= 110,862,800.

Correction detail: the 21,480 qualifying sets = 20,505 with a<=19 (the earlier filter) plus 75 sets
of type (a,q,b)=(20,4,20) (75 = 3N). The 75 size-20 sets arise because |t cap A| = 1 is allowed
when |s cap B| = 6: D = 6 - 1 - 4 = 1 > 0.

## Distinct (B,q) pairs at n=5
The 21,480 qualifying sets have only 4,430 distinct (B,q) pairs (the violation condition
|s cap B| - |t cap A| - q > 0 depends on A through (A, q) but the s-side depends only on B).
For exact Z(5,6) one can group by (A,q) or (B,q); a full exact count needs a bitset or
inclusion-exclusion pass over the 4,430 groups (not yet done).
