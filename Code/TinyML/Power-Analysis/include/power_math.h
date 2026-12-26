/* Dave Williams, DitroniX | https://ditronix.net
 * Host-testable measurement decoding and non-overlapping feature windows.
 * These windows describe register measurements, not raw ADC waveforms. */
#pragma once
#include <cmath>
#include <stdint.h>
namespace power {
inline double rmsWord(uint16_t high,uint16_t low,double unit){
  return unit*(double(high)+double(low>>8)/256.0);
}
inline float voltageForDisplay(float volts,float cutoff){
  return std::isfinite(volts)&&volts>=0&&volts<cutoff?0.0f:volts;
}
inline float currentForDisplay(float amps,float displayedVolts,bool mute){
  return mute&&std::isfinite(amps)&&std::isfinite(displayedVolts)&&displayedVolts==0?0.0f:amps;
}
struct Features {float voltage=0,current=0,currentCv=0;};
struct Window {
  unsigned count=0;double v=0,i=0,i2=0;uint32_t last=0;
  void clear(){count=0;v=i=i2=0;last=0;}
  bool add(float volts,float amps,uint32_t now,Features &out,unsigned target=8){
    if(!std::isfinite(volts)||!std::isfinite(amps)||volts<0||amps<0){clear();return false;}
    /* A missed poll is a gap, not another adjacent observation. Millisecond
       subtraction stays correct across the uint32_t clock wrap. */
    if(count&&uint32_t(now-last)>750)clear();
    last=now;v+=volts;i+=amps;i2+=double(amps)*amps;++count;
    if(count<target)return false;
    out.voltage=v/count;out.current=i/count;
    const double variance=std::fmax(0.0,i2/count-double(out.current)*out.current);
    out.currentCv=std::sqrt(variance)/std::fmax(double(out.current),.01);
    clear();return true;
  }
};
inline uint16_t checksum(const uint16_t* words,unsigned count){
  unsigned sum=0;uint8_t x=0;
  for(unsigned n=0;n<count;++n){sum+=(words[n]>>8)+(words[n]&255);x^=words[n]>>8;x^=words[n]&255;}
  return uint16_t(x)<<8|(sum&255);
}
inline uint32_t hashWord(uint32_t h,uint32_t word){
  for(unsigned n=0;n<4;++n){h^=uint8_t(word>>(8*n));h*=16777619U;}return h;
}
}
