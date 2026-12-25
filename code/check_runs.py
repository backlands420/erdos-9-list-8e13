#!/usr/bin/env python3
"""Checks the e10a chunk logs: odd prime count of each chunk = pi(hi)-pi(lo) (primecount, a different program),
chunks contiguous, and the concatenated list equals a reference list where the ranges overlap."""
import sys,glob,re,primecountpy as pc
logs=sorted(glob.glob(sys.argv[1]+'/A_*.log'),key=lambda f:int(re.findall(r'A_(\d+)',f)[0]))
ref=[int(x) for x in open(sys.argv[2])] if len(sys.argv)>2 else []
allL=[];prev=0;ok=True
for f in logs:
    m=re.search(r'range \[(\d+),(\d+)\) odd_primes (\d+) survivors_stage1 (\d+) found (\d+)',open(f).read())
    lo,hi,npr,sv,fd=map(int,m.groups())
    exp=pc.prime_pi(hi-1)-pc.prime_pi(lo)-(1 if lo<=2<hi else 0)
    L=[int(x) for x in open(f.replace('.log','.txt'))]
    good=(npr==exp) and len(L)==fd and all(lo<=n<hi for n in L) and lo<=prev
    ok&=good; allL+=L; prev=hi
    print(f.split('/')[-1],lo,hi,'primes',npr,'expected',exp,'found',fd,'OK' if good else 'FAIL')
allL=sorted(set(allL)); X=prev
print('covered [0,%d) contiguous; total members %d'%(X,len(allL)))
if ref:
    r=[n for n in ref if n<X]; mine=[n for n in allL if n<=max(ref)]
    print('reference below min(X,refmax): equal =',[n for n in allL if n<min(X,max(ref)+1)]==[n for n in ref if n<X])
print('ALL OK' if ok else 'SOMETHING FAILED')
open(sys.argv[1]+'/members_ge1.txt','w').write('\n'.join(map(str,allL))+'\n')
