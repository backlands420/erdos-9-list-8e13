#!/usr/bin/env python3
"""Erdos #9 / #10 post-processing of the list L of odd n < X with n != p + 2^a + 2^b (a,b >= 1, p prime).
Input: file with the list (one n per line), X.
1) membership certificate: every n - 2^a - 2^b (a >= b >= 1, value >= 2) is shown composite
   (a prime factor < 2^16, or a failed base-2 Fermat test, which is a proof of compositeness);
2) #9 convention k,l >= 0: n in A  <=>  n in L, n-2 not prime, n-3 not a power of 2 ... computed from the definition;
3) #10: A(n) = least k with n = p + (k powers of 2, repetition allowed, exponent >= 0).
   b(o) = min over odd primes p <= o of popcount(o-p). Facts used (proved in README):
     odd o not in L  => b(o) <= 2;   o in L, o not prime and o-2 not prime  =>  b(o) >= 3 (b=0 needs o prime, b=1 needs o-2 prime, b=2 contradicts o in L).
     A(o) = min(b(o), popcount(o-2));   A(o+1) = min(1+b(o), popcount(o-1)).
   For o in L with o-2 not prime we exhibit an odd prime o - 2^a - 2^b - 2^c (a>b>c>=1) => b(o) = 3.
Prime proofs: deterministic Miller-Rabin with the first 13 prime bases (valid below 3.3e24)."""
import sys
def is_sp(n,a):
    d=n-1;s=0
    while d%2==0: d//=2;s+=1
    x=pow(a,d,n)
    if x==1 or x==n-1: return True
    for _ in range(s-1):
        x=x*x%n
        if x==n-1: return True
    return False
SMALL=[p for p in range(2,1<<16) if all(p%q for q in range(2,int(p**.5)+1))]
def isprime(n):
    if n<2: return False
    for p in SMALL[:13]:
        if n%p==0: return n==p
    return all(is_sp(n,a) for a in SMALL[:13])
def composite_cert(d):
    for p in SMALL:
        if p*p>d: break
        if d%p==0: return ('f',p)
    if pow(2,d-1,d)!=1: return ('F',2)
    return None
def pc(x): return bin(x).count('1')
L=[int(x) for x in open(sys.argv[1]) if x.strip()]; X=int(sys.argv[2])
assert L==sorted(set(L)) and all(n%2==1 and n<X for n in L)
bad=0; npairs=0
for n in L:
    for a in range(1,n.bit_length()+1):
        for b in range(1,a+1):
            d=n-(1<<a)-(1<<b)
            if d<2: continue
            npairs+=1
            if d==2 or (d>2 and composite_cert(d) is None):
                # 2 is prime, so n would not be in L; anything without a certificate is a failure
                bad+=1; print('NO CERT',n,a,b,d)
print('membership: %d numbers, %d differences, failures %d'%(len(L),npairs,bad))
# #9 convention k,l >= 0
# n in A0 iff n in L and n is not p + 2^0 + 2^l (l >= 0): 2^0+2^0 = 2, 2^0+2^l = 1+2^l
A0=[n for n in L if not any(isprime(n-1-(1<<l)) for l in range(0,n.bit_length()+1) if n-1-(1<<l)>=2)]
print('#9 k,l>=0: %d elements below X (n=1 counted: %s)'%(len(A0),1 in A0))
# #10
B3=[o for o in L if o>=5 and not isprime(o) and not isprime(o-2)]
hard_even=[]; odd3=[]
# B3 = members with neither o nor o-2 prime. It must equal A0 minus {1,3} (A0 = the k,l>=0 set); popcount bounds are used in the README
assert all(not isprime(o) and not isprime(o-2) for o in B3)
assert B3==[n for n in A0 if n>3]
assert all(pc(o-2)>=3 and pc(o-1)>=4 for o in B3)
for o in B3:
    w=None
    for a in range(3,o.bit_length()+1):
        for b in range(2,a):
            for c in range(1,b):
                p=o-(1<<a)-(1<<b)-(1<<c)
                if p>2 and isprime(p): w=(a,b,c); break
            if w: break
        if w: break
    assert w, ('b(o)>3!',o)
    if pc(o-2)>=3: odd3.append(o)
    if pc(o-1)>=4: hard_even.append(o+1)
print('#10: odd o<X with b(o)=3: %d ; odd n needing exactly 3 powers: %d ; n<=X needing 4 powers: %d ; needing 5+: 0'%(len(B3),len(odd3),len([e for e in hard_even if e<=X])))
open(sys.argv[3] if len(sys.argv)>3 else '/dev/null','w').write('\n'.join(map(str,hard_even))+'\n')
print('first needing 4:',hard_even[:5],'last:',hard_even[-3:])
