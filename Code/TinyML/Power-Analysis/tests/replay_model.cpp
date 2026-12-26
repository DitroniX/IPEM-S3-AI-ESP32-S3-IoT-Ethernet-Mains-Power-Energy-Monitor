/* DitroniX.net | Replay recorded features through the actual TFLM interpreter.
   stdin rows: mean_voltage mean_current current_cv expected_class
   Class 0=idle, 1=running, -1=unknown. Native timing is not ESP32 timing. */
#include <cassert>
#include <iostream>
#include "model_runner.h"
extern "C" void DebugLog(const char* text){std::fputs(text,stderr);}
int main(){
  power::Model model;assert(model.begin());assert(learned::TRAINED);
  power::Features f;int expected;unsigned count=0;
  while(std::cin>>f.voltage>>f.current>>f.currentCv>>expected){
    float score[2],distance[2];assert(model.invoke(f,score,distance));
    int predicted=std::fmin(distance[0],distance[1])>25||std::fabs(distance[0]-distance[1])<2?-1:int(score[1]>score[0]);
    std::cout<<"REPLAY expected="<<expected<<" prediction="<<predicted<<" scores="<<score[0]<<","<<score[1]<<"\n";
    assert(predicted==expected);++count;
  }
  std::cout<<"REAL_TFLM_REPLAY PASS rows="<<count<<" arena_used="<<model.used<<"\n";
}
