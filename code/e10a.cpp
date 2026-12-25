// Erdos #10, method A.  For odd n = 2i+1 let P be the bitset of odd primes.
// Lists every odd n in [LO,HI) that is NOT p + 2^a + 2^b with a,b >= 1 and p an odd prime
// (halved offsets j = 2^a + 2^b with a,b >= 0, so j=0 and j=1 are not used).
// Stage 1: vector OR of P << j for all such j < 2^K.  Stage 2: survivors, all offsets, Miller-Rabin.
#include <primesieve.hpp>
#include <immintrin.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <atomic>
#include <thread>
#include <mutex>
typedef uint64_t u64; typedef unsigned __int128 u128;
static const int K=19;                       // small halved offsets < 2^K
static const u64 SEGW=1<<17;                 // words per segment (2^23 odd numbers)
static const u64 HISW=(1<<K)/64;             // history words
static u64 mulm(u64 a,u64 b,u64 n,u64 ni){u128 t=(u128)a*b;u64 m=(u64)t*ni;u64 h=((u128)m*n)>>64;u64 r=(t>>64)-h;return (t>>64)<h?r+n:r;}
static bool mr(u64 n){ // deterministic for n < 3.4e14 with bases 2..17
  if(n<2)return false; for(u64 q:{2,3,5,7,11,13,17,19,23,29,31,37}) {if(n%q==0)return n==q;}
  u64 ni=n;for(int i=0;i<5;i++)ni*=2-n*ni; u64 one=(-n)%n; u64 r2=(u128)one*one%n; u64 mone=n-one;
  u64 d=n-1;int s=__builtin_ctzll(d);d>>=s;
  for(u64 a:{2,3,5,7,11,13,17}){u64 b=mulm(a,r2,n,ni),x=one;for(u64 e=d;e;e>>=1){if(e&1)x=mulm(x,b,n,ni);b=mulm(b,b,n,ni);}
    if(x==one||x==mone)continue;bool ok=false;for(int i=1;i<s;i++){x=mulm(x,x,n,ni);if(x==mone){ok=true;break;}}if(!ok)return false;}
  return true;}
struct Off{int w,r;}; static std::vector<Off> offs; static std::vector<u64> big; // big: actual offsets 2^a+2^b, >= 2^(K+1)
static std::mutex mx; static std::atomic<u64> nextseg,surv,nprimes; static std::vector<u64> found;
static u64 LOi,NSEG;
static void work(){
  std::vector<u64> buf(HISW+SEGW+16); u64*P=buf.data()+8;
  for(;;){u64 s=nextseg++; if(s>=NSEG)return;
    u64 base=LOi+s*SEGW*64;                  // first index of the segment
    u64 h0=base>=HISW*64?base-HISW*64:0, pad=HISW*64-(base-h0); // index h0 sits at bit pad
    std::fill(buf.begin(),buf.end(),0);
    u64 lo=2*h0+1, hi=2*(base+SEGW*64);
    primesieve::iterator it(lo,hi); u64 q=it.next_prime(); if(q==2)q=it.next_prime();
    u64 np=0,own=2*base+1; for(;q<hi;q=it.next_prime()){u64 b=((q-lo)>>1)+pad;P[b>>6]|=1ULL<<(b&63);np+=(q>=own);} nprimes+=np;
    u64 cnt=0; const __m512i all=_mm512_set1_epi64(-1);
    std::vector<u64> loc;
    for(u64 w=HISW;w<HISW+SEGW;w+=8){__m512i c=_mm512_setzero_si512();size_t k=0,n=offs.size();
      while(k<n){size_t e=std::min(n,k+8);for(;k<e;k++){const u64*z=P+w-offs[k].w;__m128i r=_mm_cvtsi32_si128(offs[k].r),r2=_mm_cvtsi32_si128(64-offs[k].r);
          c=_mm512_or_si512(c,_mm512_or_si512(_mm512_sll_epi64(_mm512_loadu_si512(z),r),_mm512_srl_epi64(_mm512_loadu_si512(z-1),r2)));}
        if(_mm512_cmpeq_epi64_mask(c,all)==0xff)goto done;}
      {alignas(64) u64 o[8];_mm512_store_si512(o,c);for(int t=0;t<8;t++){u64 m=~o[t];while(m){int b=__builtin_ctzll(m);m&=m-1;
          u64 n0=2*(base+(w-HISW+t)*64+b)+1;cnt++;bool ok=false;
          for(u64 d:big){if(d+3>n0)break;if(mr(n0-d)){ok=true;break;}}
          if(!ok)loc.push_back(n0);}}}
      done:;}
    surv+=cnt; if(!loc.empty()){std::lock_guard<std::mutex> g(mx);found.insert(found.end(),loc.begin(),loc.end());}
  }}
int main(int c,char**v){u64 lo=strtoull(v[1],0,10),hi=strtoull(v[2],0,10);int T=c>3?atoi(v[3]):4;
  // order: a-b = 0 mod 8 first (the only offsets useful for multiples of 255)
  std::vector<std::pair<int,u64>> o; for(int a=0;a<K;a++)for(int b=0;b<=a;b++){u64 j=(1ULL<<a)+(1ULL<<b);if(j>=(1ULL<<K))continue;o.push_back({(a-b)%8==0?0:(a-b)%4==0?1:(a-b)%2==0?2:3,j});}
  std::sort(o.begin(),o.end());for(auto&x:o)offs.push_back({(int)(x.second/64),(int)(x.second%64)});
  for(int a=1;a<62;a++)for(int b=1;b<=a;b++){u64 d=(1ULL<<a)+(1ULL<<b);if(d>=(1ULL<<(K+1)))big.push_back(d);} std::sort(big.begin(),big.end());
  LOi=(lo/2)/64*64; u64 Ni=(hi-2*LOi)/2; NSEG=(Ni+SEGW*64-1)/(SEGW*64);
  std::vector<std::thread> th;for(int i=0;i<T;i++)th.emplace_back(work);for(auto&t:th)t.join();
  std::sort(found.begin(),found.end());
  u64 end=2*(LOi+NSEG*SEGW*64); for(u64 n:found)printf("%lu\n",n);
  fprintf(stderr,"range [%lu,%lu) odd_primes %lu survivors_stage1 %lu found %zu\n",2*LOi,end,(u64)nprimes,(u64)surv,found.size());}
