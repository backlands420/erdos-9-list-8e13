// Referee exhaustive check of odd multiples of 255 in [LO,HI): n=510k+255.
// Sieves ONLY the 8 progressions p = r (mod 510) that can occur, own sieve, no primesieve.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
#include <thread>
#include <atomic>
#include <mutex>
typedef uint64_t u64; typedef int64_t i64; typedef unsigned __int128 u128;
static const u64 SEG=1ULL<<22, HIS=1ULL<<20, NB=SEG+HIS, NW=NB/64;
static u64 pw(u64 a,u64 e,u64 n){u64 r=1;while(e){if(e&1)r=(u128)r*a%n;a=(u128)a*a%n;e>>=1;}return r;}
static bool prime(u64 n){ if(n<2)return false; for(u64 p:{2,3,5,7,11,13,17,19,23,29,31,37,41,43,47}){if(n%p==0)return n==p;}
 u64 d=n-1;int s=__builtin_ctzll(d);d>>=s; for(u64 a:{2,3,5,7,11,13,17}){u64 x=pw(a,d,n);if(x==1||x==n-1)continue;int i=1;for(;i<s;i++){x=(u128)x*x%n;if(x==n-1)break;}if(i>=s)return false;}return true;}
int main(int argc,char**argv){
 u64 LO=strtoull(argv[1],0,10),HI=strtoull(argv[2],0,10);
 u64 K0=LO<255?0:(LO-255+509)/510, K1=(HI-255+509)/510; // n in [LO,HI)
 int res[8]; int nr=0; { u64 x=1; for(int j=0;j<8;j++){ int r0=(255-(int)x)%255; res[nr++]=(r0&1)?r0:r0+255; x=x*2%255; } }
 struct Off{int cls; u64 s;}; std::vector<Off> off; u64 maxd=0;
 std::vector<u64> first,rest;
 for(int a=1;a<60;a++)for(int b=1;b<=a;b++){u64 d=(1ULL<<a)+(1ULL<<b);
   if((a-b)%8==0){ int r0=(int)((255-d%255)%255); int r=(r0&1)?r0:r0+255; int c=-1; for(int i=0;i<8;i++)if(res[i]==r)c=i; if(c<0){fprintf(stderr,"bad class\n");exit(1);}
     i64 num=(i64)r+(i64)d-255; if(num%510||num<0){fprintf(stderr,"bad shift\n");exit(1);} u64 s=num/510; if(s<HIS){off.push_back({c,s}); if(d>maxd)maxd=d;} else first.push_back(d);} 
   else rest.push_back(d); }
 std::sort(first.begin(),first.end()); std::sort(rest.begin(),rest.end());
 // stage-2 order: every offset, useful class first
 std::vector<u64> all; for(int a=1;a<60;a++)for(int b=1;b<=a;b++){u64 d=(1ULL<<a)+(1ULL<<b); if((a-b)%8==0 && d>maxd) all.push_back(d);} std::sort(all.begin(),all.end());
 for(u64 d:rest)all.push_back(d);
 for(int a=1;a<60;a++)for(int b=1;b<=a;b++){u64 d=(1ULL<<a)+(1ULL<<b); if((a-b)%8==0 && d<=maxd) all.push_back(d);}
 if(K0<HIS || 510*(K0-HIS) < 10000000ULL){fprintf(stderr,"LO too small\n");return 1;}
 u64 R=(u64)sqrtl((long double)(510*(K1+SEG)+510))+2;
 std::vector<uint32_t> Q; std::vector<uint32_t> cq; { std::vector<char> c(R+1); for(u64 i=3;i<=R;i+=2)if(!c[i]){ for(u64 j=i*i;j<=R;j+=2*i)c[j]=1; if(i!=3&&i!=5&&i!=17){Q.push_back(i); u64 inv=pw(510%i,i-2,i); for(int k=0;k<8;k++)cq.push_back((u64)res[k]*inv%i);} } }
 size_t nsmall=0; while(Q[nsmall]<64)nsmall++;
 std::atomic<u64> nx{0},surv{0}; std::mutex mx; std::vector<u64> out;
 auto work=[&]{ std::vector<u64> P[8]; for(int c=0;c<8;c++)P[c].assign(NW+1,0); std::vector<u64> rep(SEG/64);
  for(;;){ u64 sg=nx++; u64 kb=K0+sg*SEG; if(kb>=K1)break; u64 t0=kb-HIS;
   for(int c=0;c<8;c++)memset(P[c].data(),0xff,NW*8);
   for(size_t i=0;i<Q.size();i++){ u64 q=Q[i]; u64 m=t0%q; 
     for(int c=0;c<8;c++){ u64 i0=(2*q-m-cq[8*i+c])%q; u64*p=P[c].data();
       if(i<nsmall){ u64 pat[64]; for(u64 ph=0;ph<q;ph++){u64 v=~0ULL;for(u64 b=ph;b<64;b+=q)v&=~(1ULL<<b);pat[ph]=v;}
          u64 ph=i0, step=64%q; for(u64 w=0;w<NW;w++){p[w]&=pat[ph]; ph=ph>=step?ph-step:ph+q-step;} }
       else for(u64 b=i0;b<NB;b+=q)p[b>>6]&=~(1ULL<<(b&63)); } }
   std::fill(rep.begin(),rep.end(),0);
   for(auto&o:off){ const u64*p=P[o.cls].data(); u64 start=HIS-o.s; u64 wo=start>>6; int sh=start&63;
     if(sh) for(u64 w=0;w<SEG/64;w++)rep[w]|=(p[wo+w]>>sh)|(p[wo+w+1]<<(64-sh));
     else for(u64 w=0;w<SEG/64;w++)rep[w]|=p[wo+w]; }
   std::vector<u64> loc; u64 sc=0;
   for(u64 w=0;w<SEG/64;w++){u64 m=~rep[w];while(m){int b=__builtin_ctzll(m);m&=m-1;u64 n=510*(kb+64*w+b)+255; if(n<LO||n>=HI)continue; sc++;
       bool ok=false; for(u64 d:all){ if(d<n && prime(n-d)){ok=true;break;} } if(!ok)loc.push_back(n);}}
   surv+=sc; if(!loc.empty()){std::lock_guard<std::mutex>g(mx);out.insert(out.end(),loc.begin(),loc.end());}
   if(sg%500==0)fprintf(stderr,"seg %lu/%lu\n",sg,(K1-K0)/SEG);
  }};
 std::vector<std::thread> th; for(int i=0;i<4;i++)th.emplace_back(work); for(auto&t:th)t.join();
 std::sort(out.begin(),out.end()); for(u64 n:out)printf("%lu\n",n);
 fprintf(stderr,"checked %lu odd multiples of 255 in [%lu,%lu), stage-1 offsets %zu, survivors %lu, members %zu\n",K1-K0,LO,HI,off.size(),(u64)surv,out.size());
}
