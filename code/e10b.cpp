// Erdos #10, method B (independent of e10a.cpp: own sieve, scalar 64-bit code, different order,
// different segment and history sizes, different Miller-Rabin bases on plain __int128, no primesieve).
// Every odd n in [LO,HI): decides whether n = p + 2^a + 2^b (a,b>=1, p odd prime).
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
#include <algorithm>
typedef uint64_t u64; typedef unsigned __int128 u128;
static std::vector<uint32_t> sp; static u64 LO,HI; static std::atomic<u64> nx; static std::mutex mx; static std::vector<u64> out;
static const u64 SEG=1ULL<<24, HIS=1ULL<<22;    // sizes in integers; bit k of word w <-> odd number base+2*(64w+k)+1
static u64 pw(u64 a,u64 e,u64 n){u64 r=1;for(;e;e>>=1){if(e&1)r=(u128)r*a%n;a=(u128)a*a%n;}return r;}
static bool isp(u64 n){if(n<2)return 0;for(u64 q=2;q<62;q++)if(n%q==0)return n==q;u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;}
  for(u64 a:{2ULL,325ULL,9375ULL,28178ULL,450775ULL,9780504ULL,1795265022ULL}){u64 x=pw(a%n,d,n);if(x<=1||x==n-1)continue;int i=1;for(;i<s;i++){x=(u128)x*x%n;if(x==n-1)break;}if(i==s)return 0;}return 1;}
static void work(){
  const u64 W=(SEG+HIS)/128; const u64 PAD=HIS/128+2; std::vector<u64> P(PAD+W+2,0); // PAD zero words = integers below the start
  // pre-sieve pattern for 3,5,7,11,13 (period 15015 words)
  std::vector<u64> pat(15015+W+2,~0ULL); for(u64 q:{3,5,7,11,13})for(u64 b=q/2;b<pat.size()*64;b+=q)pat[b>>6]&=~(1ULL<<(b&63));
  std::vector<std::pair<u64,int>> so; for(int a=1;(1ULL<<a)<HIS;a++)for(int b=1;b<=a;b++){u64 d=(1ULL<<a)+(1ULL<<b);if(d<HIS)so.push_back({d/2,(a-b)%8});}
  std::sort(so.begin(),so.end(),[](auto&x,auto&y){return (x.second!=0)!=(y.second!=0)?x.second==0:x.first<y.first;});
  std::vector<u64> bo; for(int a=1;a<60;a++)for(int b=1;b<=a;b++){u64 d=(1ULL<<a)+(1ULL<<b);if(d>=HIS)bo.push_back(d);} std::sort(bo.begin(),bo.end());
  for(;;){u64 s=nx.fetch_add(1);u64 base=LO+s*SEG;if(base>=HI)return; bool first=base<HIS;u64 st=first?0:base-HIS; // both multiples of 128
    u64 off=(st/128)%15015; u64*Q=P.data()+PAD; memcpy(Q,&pat[off],W*8);
    u64 top=st+W*128; for(uint32_t q:sp){u64 q2=(u64)q*q;if(q2>=top)break;u64 m=q2; if(m<st){m=(st+q-1)/q*q;if(!(m&1))m+=q;} for(u64 b=(m-st)>>1;b<W*64;b+=q)Q[b>>6]&=~(1ULL<<(b&63));}
    if(st==0){Q[0]&=~1ULL;for(u64 q:{3,5,7,11,13})Q[0]|=1ULL<<(q/2);}
    std::vector<u64> loc; u64 w0=(base-st)/128,w1=w0+SEG/128; 
    for(u64 w=w0;w<w1;w+=16){u64 miss[16];for(int t=0;t<16;t++)miss[t]=~0ULL;
      size_t ct=0; for(auto&x:so){u64 k=x.first,wo=k>>6;int r=k&63;const u64*z=P.data()+PAD+w-wo;
        if(r)for(int t=0;t<16;t++)miss[t]&=~((z[t]<<r)|(z[t-1]>>(64-r)));else for(int t=0;t<16;t++)miss[t]&=~z[t];
        if((++ct&7)==0){u64 q=0;for(int t=0;t<16;t++)q|=miss[t];if(!q)break;}}
      for(int t=0;t<16;t++)while(miss[t]){int b=__builtin_ctzll(miss[t]);miss[t]&=miss[t]-1;u64 n=st+128*(w+t)+2*b+1;bool ok=0;for(u64 d:bo){if(d>=n)break;if(isp(n-d)){ok=1;break;}}if(!ok)loc.push_back(n);}}
    if(!loc.empty()){std::lock_guard<std::mutex>g(mx);out.insert(out.end(),loc.begin(),loc.end());}
  }}
int main(int c,char**v){LO=strtoull(v[1],0,10)/SEG*SEG;HI=strtoull(v[2],0,10);int T=c>3?atoi(v[3]):4;
  u64 R=(u64)sqrtl((long double)(HI+2*SEG))+2;std::vector<char> cs(R+1);for(u64 i=3;i<=R;i+=2)if(!cs[i]){if(i>13)sp.push_back(i);for(u64 j=i*i;j<=R;j+=2*i)cs[j]=1;}
  std::vector<std::thread> t;for(int i=0;i<T;i++)t.emplace_back(work);for(auto&x:t)x.join();std::sort(out.begin(),out.end());for(u64 n:out)printf("%lu\n",n);
  fprintf(stderr,"B range [%lu,>=%lu) found %zu\n",LO,HI,out.size());}
