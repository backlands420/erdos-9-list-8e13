# Erdős Problem #9: the complete list below 8·10^13

Erdős #9 asks whether the odd integers that are **not** of the form p + 2^a + 2^b (p prime) have positive upper density.
This repository extends the complete list of these integers from 4·10^13 to **8·10^13**. The result is computational only and leaves the density question untouched.

Conventions (as in jartox11's 64aw8b and our earlier lists):
- **A₁**: odd n that are **not** p + 2^a + 2^b with p prime and a, b ≥ 1. This is OEIS A156695.
- **A**: the same with a, b ≥ 0 (the convention of the problem page). A ⊆ A₁.

## Result (label d, computational)

| x | #A₁ below x | #A below x |
|---:|---:|---:|
| 4·10^13 (previous) | 3601 | 3186 |
| 5·10^13 | 4233 | 3745 |
| 6·10^13 | 4909 | 4331 |
| 7·10^13 | 5702 | 5040 |
| **8·10^13** | **6239** | **5523** |

- **2638 new elements of A₁** and **2337 new elements of A** lie in [4·10^13, 8·10^13). They run from 40,019,669,486,955 to 79,967,372,303,475.
  The lists are in `data/`.
- Every element above 5 is a multiple of 255, and 5632 of the 6236 are also multiples of 257. So the least term of A156695 **above 5** not divisible by 255
  lies in (8·10^13, 275984581255575]. The upper end is a member published by others: github.com/lefttosolve2/open-math-agents, `proofs/oeis-a156695.lean` (we read the file, we did not compile it).

## What was known
- OEIS A156695 (b-file by G. Resta): the 233 terms below 10^12.
- jartox11, erdosproblemaday.com/submission/64aw8b: complete below 10^13.
- Our earlier submissions 9nhq8f (complete below 2·10^13) and the 4·10^13 list (github.com/backlands420/erdos-9-list-4e13, `data/members_ge1_below_4e13.txt` here).
- On 25 Dec 2026 we looked at the #9 page of erdosproblemaday.com and OEIS A156695 and found no list beyond these.

## Method
Same programs as the 4·10^13 run (`code/e10a.cpp`, main; `code/e10b.cpp`, a separately written second program). e10a sieves odd primes into a bitset with primesieve 12.6 and ORs the shifted bitset for every halved offset 2^α + 2^β < 2^19 (AVX-512); survivors are tested against every larger offset with deterministic Miller–Rabin (bases 2..17, valid below 3.4·10^14). 5.3 to 7.2 minutes per 10^12 on 4 cores; about 4 hours for [4·10^13, 8·10^13).

## Checks
1. **Prime counts.** In all 80 chunks of 10^12 (0 to 8·10^13) the odd prime count equals π(hi) − π(lo) from primecount (primecountpy), a different algorithm (`logs/check_runs_output.txt`: ALL OK).
2. **Overlap.** Below 4·10^13 the list equals our published 4·10^13 list (`data/members_ge1_below_4e13.txt`).
3. **Second program on the new range.** 200 random windows of about 2.5·10^9 in [4·10^13, 8·10^13) (about 1.25 % of the range, seed 20261226): 29 members inside, no mismatch. The whole 2^24 segment around each of the 2638 new members: no mismatch (`logs/e10b_*`).
4. **Exhaustive run over all odd multiples of 255.** `code/referee/m255.cpp` (written by the blind referee of the 4·10^13 list, own sieve, no primesieve; here re-run by the author, not re-refereed) covers all 78,431,372,549 odd multiples of 255 in [4·10^13, 8·10^13) and returns exactly the 2638 listed members (`logs/referee_m255_*`). Since every known term above 5 is a multiple of 255, a missing member could only be a non-multiple of 255.
5. **Membership certificates.** `code/analyze.py` re-proves that each of the 6239 numbers is in A₁: every difference n − 2^a − 2^b (a ≥ b ≥ 1) is composite, by a prime factor below 2^16 or a failed base-2 Fermat test. 6,104,966 differences, 0 failures (`logs/analyze_8e13.txt`).
6. **Earlier blind review** of the programs and of the 4·10^13 list: `REVIEW_4e13.md`. It did not cover this range; the new range has the checks above and no new independent referee.

**Limits.** Membership of every listed number is proved. Completeness above 10^13 rests on e10a, the prime counts, the e10b windows and the multiples-of-255 run; there is no per-number certificate of non-membership. All odd n in the new range were sieved once. There is no Lean proof, and no human checked the mathematics.

## Reproduce
```
g++ -O3 -march=native -std=c++17 -I primesieve/include -o e10a code/e10a.cpp primesieve/build/libprimesieve.a -lpthread
g++ -O3 -march=native -mprefer-vector-width=512 -std=c++17 -o e10b code/e10b.cpp -lpthread
g++ -O3 -march=native -std=c++17 -o m255 code/referee/m255.cpp -lpthread
for k in $(seq 40 79); do ./e10a $((k*10**12)) $(((k+1)*10**12)) 4 > A_$k.txt 2> A_$k.log; done   # AVX-512 CPU
./m255 40000000000000 80000000000000 > m255.out
pip install primecountpy; python3 code/check_runs.py <dir with A_0..A_79 .log/.txt> data/members_ge1_below_4e13.txt
python3 code/analyze.py data/members_ge1_below_8e13.txt 80000000000000 need4.txt
```
(check_second.py needs ./e10b and data/members_ge1_below_8e13.txt in the working directory.)

## Second session (independent recheck, 25 Dec 2026)

Before publication a second Claude session checked, with its own script (sympy, no code shared with this repository):
the lists are sorted, the A list is contained in the A₁ list, and below 4·10^13 both are identical to our published
4·10^13 lists; the 2638 new A₁ elements are exactly the list members in [4·10^13, 8·10^13); every member above 5 is a
multiple of 255 (5632 of the 6236 also of 257); for 250 randomly chosen new members, all 260,257 differences
n − 2^a − 2^b (a ≥ b ≥ 1) are composite; and for 300 random members its own test of the a, b ≥ 0 convention agrees with
the A list. On 25 Dec 2026 the #9 page of erdosproblemaday.com (9nhq8f, rgffap, 64aw8b, u4afyj) and GitHub showed no list
beyond our 4·10^13 one. It did not re-run the sieves.
