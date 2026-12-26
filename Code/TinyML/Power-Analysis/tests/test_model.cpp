/* DitroniX.net | Run the actual TFLM interpreter, never a substituted classifier. */
#include <cassert>
#include <cstdio>
#include "model_runner.h"
extern "C" void DebugLog(const char* text){std::fputs(text,stderr);}
int main(){
  power::Model model;assert(model.begin());
  for(unsigned c=0;c<2;++c){
    power::Features f;
    float raw[3];for(unsigned j=0;j<3;++j)raw[j]=learned::MEAN[j]+learned::SCALE[j]*learned::CENTRES[c][j];
    f.voltage=raw[0];f.current=raw[1];f.currentCv=raw[2];
    float score[2],distance[2];assert(model.invoke(f,score,distance));
    assert(std::fabs(score[0]+score[1]-1)<.00001);
    assert(distance[c]<.00001);
    if(learned::TRAINED)assert(score[c]>.99f);
    else assert(std::fabs(score[0]-.5f)<.00001);
    std::printf("REAL_TFLM centre=%u scores=%.6f,%.6f arena_used=%u\n",c,score[0],score[1],unsigned(model.used));
  }
  power::Features invalid;invalid.current=NAN;float s[2],d[2];assert(!model.invoke(invalid,s,d));
  std::puts("MODEL_CHECK PASS (host timing is not board timing)");
}
