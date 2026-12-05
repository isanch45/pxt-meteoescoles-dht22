#include "../decoder.h"
#include <vector>
#include <cassert>
#include <cstdio>
using std::vector;
static void run(vector<uint8_t>& s,int level,int n) { s.insert(s.end(),n,(uint8_t)level); }
static vector<uint8_t> frame(int t,int h,bool bad=false,int scale=1) {
  unsigned u=t<0?(-t)|0x8000:t;
  uint8_t d[5]={(uint8_t)(h>>8),(uint8_t)h,(uint8_t)(u>>8),(uint8_t)u,0};
  d[4]=(uint8_t)(d[0]+d[1]+d[2]+d[3]+(bad?1:0));
  vector<uint8_t> s;
  run(s,1,30*scale);run(s,0,80*scale);run(s,1,80*scale);
  for(int i=0;i<40;i++){run(s,0,50*scale);run(s,1,((d[i/8]>>(7-i%8))&1?70:26)*scale);}
  run(s,0,50*scale);run(s,1,100*scale);return s;
}
static int dec(const vector<uint8_t>& s){return dht22detail::decode(s.data(),s.size());}
int main(){
 int cases=0;
 for(int t: {-400,-123,0,245,800}) for(int h:{0,535,1000}) {
  assert(dec(frame(t,h))==(t+400)*1024+h);cases++;
 }
 assert(dec(frame(245,535,true))==-3);cases++;
 assert(dec(frame(245,1080))==-4);cases++;
 assert(dec(frame(900,535))==-4);cases++;
 assert(dec(vector<uint8_t>(8000,1))==-1);cases++;
 auto shortFrame=frame(245,535);shortFrame.resize(1000);
 assert(dec(shortFrame)==-2);cases++;
 auto noisy=frame(245,535);noisy.insert(noisy.begin(),{0,1,0});
 assert(dec(noisy)==(245+400)*1024+535);cases++;
 printf("%d decoder cases passed\n",cases);
}
