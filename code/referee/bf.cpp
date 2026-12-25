// Referee brute force: per-n scalar lookup in an own-sieved prime bitmap. stdin: "lo hi" lines.
// Prints every odd n in [lo,hi) that is not p+2^a+2^b (p prime, a,b>=1).
#include <cstdint>
#include <cstdio>
#include <vector>
#include <algorithm>
#include <thread>
#include <atomic>
#include <mutex>
#include <cmath>
#include <set>
typedef uint64_t u64; typedef unsigned __int128 u128;
static std::vector<uint32_t> base;
static u64 pw(u64 a,u64 e,u64 n){u64 r=1;while(e){if(e&1)r=(u128)r*a%n;a=(u128)a*a%n;e>>=1;}return r;}
static bool prime(u64 n){ if(n<2)return false; static const u64 B[]={2,3,5,7,11,13,17,19,23,29,31,37};
 for(u64 p:B){if(n%p==0)return n==p;} u64 d=n-1;int s=0;while(!(d&1))d>>=1,s++;
 for(u64 a:B){u64 x=pw(a,d,n);if(x==1||x==n-1)continue;bool w=true;for(int i=1;i<s&&w;i++){x=(u128)x*x%n;if(x==n-1)w=false;}if(w)return false;}return true;}
int main(){
 const u64 LIM=7000000; std::vector<char> c(LIM+1); for(u64 i=3;i<=LIM;i+=2) if(!c[i]){base.push_back(i);for(u64 j=i*i;j<=LIM;j+=2*i)c[j]=1;}
 std::set<u64> S; for(int a=1;a<60;a++)for(int b=1;b<=a;b++)S.insert((1ULL<<a)+(1ULL<<b)); std::vector<u64> off(S.begin(),S.end());
 std::vector<std::pair<u64,u64>> win; u64 lo,hi; while(scanf("%lu %lu",&lo,&hi)==2){ for(u64 x=lo;x<hi;x+=(1ULL<<25)) win.push_back({x,std::min<u64>(hi,x+(1ULL<<25))}); }
 std::atomic<size_t> nx{0}; std::mutex mx; std::vector<u64> out; std::atomic<u64> tested{0};
 const u64 D=1ULL<<21;
 auto work=[&]{ std::vector<u64> bm; std::vector<u64> loc;
  for(;;){size_t i=nx++; if(i>=win.size())break; u64 L=win[i].first,H=win[i].second;
   u64 s=L>D? (L-D)|1 : 1; u64 nbits=(H-s)/2+1; bm.assign(nbits/64+1,~0ULL);
   auto clr=[&](u64 k){bm[k>>6]&=~(1ULL<<(k&63));};
   if(s==1)clr(0);
   for(u64 p:base){ if(p*p>=H)break; u64 m=p*p; if(m<s){m=(s+p-1)/p*p; if(!(m&1))m+=p;} for(u64 k=(m-s)/2;k<nbits;k+=p)clr(k); }
   u64 first=L|1; tested+=(H-first+1)/2;
   for(u64 n=first;n<H;n+=2){ bool ok=false; 
     for(u64 d:off){ if(d>=n)break; u64 q=n-d; if(q>=s){u64 k=(q-s)/2; if(bm[k>>6]>>(k&63)&1){ok=true;break;}} else if(prime(q)){ok=true;break;} }
     if(!ok)loc.push_back(n); }
  }
  std::lock_guard<std::mutex> g(mx); out.insert(out.end(),loc.begin(),loc.end()); };
 std::vector<std::thread> t; for(int i=0;i<4;i++)t.emplace_back(work); for(auto&x:t)x.join();
 std::sort(out.begin(),out.end()); for(u64 n:out)printf("%lu\n",n); fprintf(stderr,"odd n tested %lu, non-representable %zu\n",(u64)tested,out.size());
}
