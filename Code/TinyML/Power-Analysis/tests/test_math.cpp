/* DitroniX.net | Native regression checks for register units and window validity. */
#include <cassert>
#include <cmath>
#include "power_math.h"
int main(){
  using namespace power;
  assert(std::fabs(rmsWord(24298,0x8000,.01)-242.985)<1e-8);
  assert(std::fabs(rmsWord(1360,0x4000,.001)-1.36025)<1e-8);
  assert(voltageForDisplay(.199f,.2f)==0);
  assert(voltageForDisplay(.2f,.2f)==.2f);
  assert(voltageForDisplay(.201f,.2f)==.201f);
  assert(voltageForDisplay(.0181f,0)==.0181f);
  assert(std::isnan(voltageForDisplay(NAN,.2f)));
  assert(voltageForDisplay(6.2142f,10)==0);
  assert(voltageForDisplay(10,10)==10);
  assert(voltageForDisplay(240,10)==240);
  assert(currentForDisplay(2.77f,0,true)==0);
  assert(currentForDisplay(2.77f,0,false)==2.77f);
  assert(currentForDisplay(1.36f,240,true)==1.36f);
  assert(std::isnan(currentForDisplay(NAN,0,true)));
  Window window;Features f;
  for(unsigned n=0;n<7;++n)assert(!window.add(240,1,500*n,f));
  assert(window.add(240,1,3500,f));assert(f.voltage==240&&f.current==1&&f.currentCv==0);
  assert(window.count==0);assert(!window.add(240,1,4000,f));
  assert(!window.add(240,1,5000,f));assert(window.count==1);
  assert(!window.add(NAN,1,5500,f));assert(window.count==0);
  assert(!window.add(240,-1,6000,f));assert(window.count==0);
  assert(!window.add(240,1,0xffffff00U,f));assert(!window.add(240,1,244,f));assert(window.count==2);
  uint16_t words[]={0x1234,0xabcd};assert(checksum(words,2)==0x40be);
  return 0;
}
