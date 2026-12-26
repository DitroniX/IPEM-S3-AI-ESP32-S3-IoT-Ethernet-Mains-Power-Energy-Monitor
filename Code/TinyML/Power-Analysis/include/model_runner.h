/* Dave Williams, DitroniX | https://ditronix.net
 * Genuine TensorFlow Lite Micro inference. The PC learner encodes centroid
 * distance comparisons as a small FullyConnected + Softmax neural graph.
 * Settings matching, input validity and unknown gates belong to the app;
 * a softmax score alone cannot establish that a new load is recognised. */
#pragma once
#include <Chirale_TensorFlowLite.h>
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/schema/schema_generated.h"
#ifdef IPEM_BENCH_MODEL
#include "../examples/bench-model/model_data.h"
#else
#include "model_data.h"
#endif
#include "power_math.h"
namespace power {
class Model {
  alignas(16) uint8_t arena[8192];
  tflite::MicroInterpreter* interpreter=nullptr;
public:
  bool ready=false;size_t used=0;
  bool begin(){
    const auto* graph=tflite::GetModel(learned::MODEL);
    if(graph->version()!=TFLITE_SCHEMA_VERSION)return false;
    static tflite::MicroMutableOpResolver<2> resolver;
    if(resolver.AddFullyConnected()!=kTfLiteOk||resolver.AddSoftmax()!=kTfLiteOk)return false;
    static tflite::MicroInterpreter instance(graph,resolver,arena,sizeof(arena));
    interpreter=&instance;
    if(interpreter->AllocateTensors()!=kTfLiteOk)return false;
    ready=interpreter->input(0)->type==kTfLiteFloat32&&interpreter->input(0)->bytes==3*sizeof(float)&&
          interpreter->output(0)->type==kTfLiteFloat32&&interpreter->output(0)->bytes==2*sizeof(float);
    used=interpreter->arena_used_bytes();return ready;
  }
  bool invoke(const Features &f,float (&score)[2],float (&distance)[2]){
    if(!ready)return false;
    const float raw[3]={f.voltage,f.current,f.currentCv};
    auto* in=interpreter->input(0)->data.f;
    for(unsigned j=0;j<3;++j){
      if(!std::isfinite(raw[j])||!std::isfinite(learned::SCALE[j])||learned::SCALE[j]<=0)return false;
      in[j]=(raw[j]-learned::MEAN[j])/learned::SCALE[j];
    }
    for(unsigned c=0;c<2;++c){distance[c]=0;for(unsigned j=0;j<3;++j){float d=in[j]-learned::CENTRES[c][j];distance[c]+=d*d;}}
    if(interpreter->Invoke()!=kTfLiteOk)return false;
    for(unsigned c=0;c<2;++c){score[c]=interpreter->output(0)->data.f[c];if(!std::isfinite(score[c]))return false;}
    return true;
  }
};
}
