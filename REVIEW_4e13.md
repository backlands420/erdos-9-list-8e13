# Blind review (Claude, 25 Dec 2026)

Covers this package and `erdos-10-four-powers-4e13`. The authors' logs were not taken as evidence.

## Verdict
**The numbers and lists hold in every test made. The text needs corrections before submission** (defects 1 and 2 below).
This is not a proof of completeness: a full independent run over all odd n was not made.

## Defects
1. **False statement** (README.md and FORM.txt of #9): "the least term of A156695 not divisible by 255 lies in (4·10^13, 275984581255575]".
   1, 3 and 5 are terms not divisible by 255, so the least such term is 1. It must read "the least term **above 5** not divisible by 255".
2. **Unsupported citation** (README.md of #9): the parenthetical "(Lean proof in lefttosolve2/open-math-agents; Yi Yu, Zenodo 24739275)".
   The Zenodo record (description and .tex/.pdf files) contains neither 275984581255575 nor any mention of 255; it is a short-interval lower bound and says it is **not** formalized in Lean.
   The GitHub repository could not be opened from the review machine, so that half is unchecked. The number itself is a member: I checked every a, b ≥ 1. It equals 3·5²·241·257·59411893.
3. README.md of #10: "`code/analyze.py` asserts o is not prime" is wrong. Line 54 *filters* primes out (and o = 5 ∈ L is prime). The script also does not assert B3 = A∖{1, 3} or the two popcount bounds. All three are true on the data (checked below).
4. README.md of #10: "Every other odd o has b(o) ≤ 2" fails for o = 1 (there is no odd prime ≤ 1). No effect on the result (n = 2 is prime).
5. Reproducibility, minor: check 2 needs a list below 2·10^13 that is not in the package; `check_runs.py` prints that comparison but leaves it out of its "ALL OK" verdict; `check_second.py` needs `./e10b` and the data file in the current directory, which is not said.
6. The README and FORM texts cited this review before it existed. Whatever they say about it should match this file.

## What I checked
**Code, by reading** (`e10a.cpp`, `analyze.py`, `check_second.py`, also `e10b.cpp` and `check_runs.py`): no error found that changes a result.
In `e10a.cpp`: the filter offsets cover exactly the actual offsets below 2^20 and stage 2 starts at 2^20 (no gap); 8192 history words cover the largest shift plus its carry word; the start is zero-padded; chunks overlap by under 2^24 and are de-duplicated; the Montgomery product is right; bases 2..17 are deterministic below 3.4·10^14; no overflow up to 4·10^13; threads share only atomics and a mutex-guarded vector.

**Own brute force, all odd n** (per-n lookup in my own prime bitmap, no shared code): 97 windows, 39,019,898,880 integers, all inside [2·10^13, 4·10^13):
±2^26 around every multiple of 10^12 (one-sided at the two ends), ±2^22 around the 40 e10a segment boundaries nearest to a listed member (one member, 33,079,071,018,915, is 93 away), and 36 random windows of 10^9.
44 listed members inside, 44 found, none missing, none extra. [0, 10^8) also matches.

**Own exhaustive run over the multiples of 255** (own sieve of the 8 progressions p mod 510 that can occur; survivors tested against every a ≥ b ≥ 1):
- [2·10^13, 4·10^13): 39,215,686,274 numbers, **1473 members, identical to the list**.
- [10^13, 2·10^13): 19,607,843,138 numbers, **876 members, identical to the list**.

So no multiple of 255 is missing or extra in [10^13, 4·10^13). A missing member could only be a non-multiple of 255, and none is known above 5 in this range.

**Membership:** reran `analyze.py`: 3601 numbers, 3,357,072 differences, 0 failures; its 4-power list is identical to the data file.

**Stated numbers, recomputed from the data:** all counts per threshold (2128/1886, 2417/2146, 2709/2397, 3051/2695, 3385/2988, 3601/3186; A recomputed from the definition); 1473 and 1300 new; first and last values; 3598 of 3598 above 5 divisible by 255, 3192 by 257; 3184 = 1884 + 1300 needing four powers, all even, equal to {o+1 : o ∈ A∖{1,3}}; popcount(o−2) ≥ 12 and popcount(o−1) ≥ 11 on that set; the chunk files give the published list; 40 prime counts match π (primecountpy); the e10b windows follow from the seed, cover 2.50 % of the range with 36 members, and the 1472 segment outputs match; chunk times total 1.74 h.
The OEIS b-file (fetched today) has 233 terms, identical to the list below 10^12.

**#10:** the reduction A(o) = min(b(o), popcount(o−2)), A(o+1) = min(1+b(o), popcount(o−1)) and the cases for b(o) are correct (apart from defect 4).
A(n) computed straight from the definition for **all** n ≤ 4·10^9: seven n need 4 (the first seven listed), none needs 5, and the odd n needing 3 are exactly the seven predecessors.
For **all 3184** listed n, by enumerating sums of powers: A(n) = 4 and A(n−1) = 3.

## Not checked
- Non-multiples of 255 outside the windows (the windows are about 0.2 % of [2·10^13, 4·10^13)).
- Completeness below 10^13, apart from the b-file below 10^12; jartox11's list and the authors' earlier submissions were not fetched.
- I did not compile or run `e10a.cpp` or `e10b.cpp`.
- No Lean; no human has checked any of this.

---
## Author's note: changes made after this review
1. "not divisible by 255" now reads "above 5 not divisible by 255" (#9 README and FORM).
2. The Zenodo citation is removed. The GitHub file exists: lefttosolve2/open-math-agents, proofs/oeis-a156695.lean, with witness 275984581255575 (the author read it from the cloud, did not compile it).
3. `analyze.py` now asserts that the set it works on (members with neither o nor o-2 prime) equals A minus {1,3} and that the popcount bounds hold. It passes on the data.
4. o = 1 wording fixed. 5. The list below 2·10^13 is included and the working-directory need of check_second.py is stated. 6. Texts now match this review.
The referee's two programs are copied to code/referee/.
