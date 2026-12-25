import random,subprocess,re
L=[int(x) for x in open('members_ge1_below_8e13.txt')]
new=[n for n in L if n>4*10**13]
random.seed(20261226)
W=2500000000
wins=sorted(random.randrange(4*10**13//2**24, (8*10**13-W)//2**24)*2**24 for _ in range(200))
def run(lo,hi,t):
    r=subprocess.run(['./e10b',str(lo),str(hi),str(t)],capture_output=True,text=True,check=True)
    a,b=map(int,re.search(r'range \[(\d+),>=(\d+)\)',r.stderr).groups())
    return a,b,[int(x) for x in r.stdout.split()]
bad=0;hits=0
with open('e10b8_random_windows.txt','w') as f, open('e10b8_random_windows.log','w') as g:
    for w in wins:
        a,b,out=run(w,w+W,4)
        # e10b covers whole 2^24 segments, so compare on [a, end of last segment)
        end=a+((b-a+2**24-1)//2**24)*2**24
        exp=[n for n in L if a<=n<end]
        if out!=exp: bad+=1; g.write('MISMATCH %d %d %s %s\n'%(a,end,out,exp))
        hits+=len(exp); f.write('%d %d\n'%(w,w+W)); g.write('window [%d,%d) e10b %d e10a %d\n'%(a,end,len(out),len(exp)))
    g.write('windows 200 members_inside %d mismatches %d\n'%(hits,bad))
print('random windows: members',hits,'mismatches',bad,flush=True)
from concurrent.futures import ThreadPoolExecutor
segs=sorted({n//2**24*2**24 for n in new})
def one(s):
    a,b,out=run(s,s+1,1); return s,out,[n for n in L if s<=n<s+2**24]
bad=0;tot=0
with ThreadPoolExecutor(4) as ex, open('e10b8_member_segments_output.txt','w') as f:
    for s,out,exp in ex.map(one,segs):
        if out!=exp: bad+=1; f.write('MISMATCH %d %s %s\n'%(s,out,exp))
        else: f.write(str(s)+' '+' '.join(map(str,out))+'\n')
        tot+=len(out)
print('new members',len(new),'segments',len(segs),'found by e10b',tot,'mismatching segments',bad)
