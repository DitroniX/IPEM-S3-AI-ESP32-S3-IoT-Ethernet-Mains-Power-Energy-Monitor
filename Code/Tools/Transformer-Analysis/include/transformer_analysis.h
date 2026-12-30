/*
 * Dave Williams, DitroniX 2019-2026 | https://ditronix.net
 * IPEM S3-AI Transformer Analysis utility | package 0.1.7-dev.1
 * Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
 * Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
 * Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
 * Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
 */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include <cmath>

namespace transformer {
using std::isfinite;
constexpr double CODE_LIMIT = 8388607.0; // Positive limit of signed 24-bit encoding.
constexpr double CODE_RESERVE = 0.80;   // Conservative software diagnostic policy.
constexpr double ADC_RMS_1X_MV = 720.0; // Datasheet input range at PGA=1, not an absolute pin rating.
constexpr double MATH_PI = 3.14159265358979323846;

/*
 * Keep statistics for a bounded calibration window. Range/mean is a stability
 * check, not an uncertainty estimate; repeated ADC refreshes are not independent.
 */
struct Window {
  unsigned count=0;
  double sum=0, low=0, high=0;
  bool add(double x) {
    if(!isfinite(x)||x<=0)return false;
    if(!count)low=high=x;
    if(x<low)low=x;if(x>high)high=x;sum+=x;++count;return true;
  }
  double mean()const{return count?sum/count:NAN;}
  double variationPct()const{return count&&mean()>0?100*(high-low)/mean():NAN;}
  bool stable(double fraction=0.005)const {
    return count>=8 && mean()>0 && (high-low)/mean()<=fraction;
  }
};

/*
 * Use the real reference voltage, not an assumed nominal supply. Reject an
 * unrepresentable result instead of silently clamping a calibration register.
 */
inline bool gainFor(uint16_t oldGain,double measured,double reference,uint16_t &next) {
  if(!oldGain||!isfinite(measured)||!isfinite(reference)||measured<=0||reference<=0)return false;
  double candidate=oldGain*reference/measured;
  if(!isfinite(candidate)||candidate<1||candidate>65535)return false;
  next=uint16_t(floor(candidate+0.5));return next!=0;
}
inline bool referenceFresh(uint32_t now,uint32_t updated,uint32_t ttl=5000) {
  return uint32_t(now-updated)<=ttl; // Wrap-safe millisecond age.
}
inline bool mainsReference(double v){return isfinite(v)&&v>=10&&v<=600;}
inline bool validPga(unsigned pga){return pga==1||pga==2||pga==4;}
inline bool inputDeclaration(double mv,unsigned pga=1){return validPga(pga)&&isfinite(mv)&&mv>0&&mv<=ADC_RMS_1X_MV/pga*CODE_RESERVE;}
inline bool projectedMargin(double codeUse,double reference,double maximum){
  return isfinite(codeUse)&&codeUse>=0&&mainsReference(reference)&&
    isfinite(maximum)&&maximum>=reference&&maximum<=600&&
    codeUse*maximum/reference<=CODE_RESERVE;
}

// ATM checksums are byte-sum in the low byte and byte-XOR in the high byte.
inline uint16_t checksum(const uint16_t *values,size_t count) {
  uint32_t sum=0;uint8_t x=0;
  for(size_t i=0;i<count;++i){uint8_t a=values[i]>>8,b=values[i]&255;sum+=a+b;x^=a^b;}
  return (uint16_t(x)<<8)|(sum&255);
}

/*
 * Bus supplies read(), checked() and write(). Opening a block with 0x5678
 * RESETS its associated registers. Therefore every write rewrites the complete
 * saved block, recomputes the checksum and then restores/sets its start state.
 * A failed transaction must be followed by an explicit rollback by the caller.
 */
struct Block {
  uint16_t start=0, first=0, originalState=0, values[14]={};
  size_t count=0;
  template<class Bus> bool read(Bus &bus,uint16_t command,uint16_t firstReg,size_t n) {
    if(!n||n>14)return false;
    start=command;first=firstReg;count=n;
    if(!bus.read(start,originalState) ||
       (originalState!=0x5678&&originalState!=0x6886&&originalState!=0x8765))return false;
    for(size_t i=0;i<count;++i)if(!bus.read(first+i,values[i]))return false;
    return true;
  }
  template<class Bus> bool commit(Bus &bus,uint16_t state=0x8765)const {
    if(!count||(state!=0x5678&&state!=0x6886&&state!=0x8765)||!bus.checked(start,0x5678))return false;
    for(size_t i=0;i<count;++i)if(!bus.checked(first+i,values[i]))return false;
    if(!bus.checked(first+count,checksum(values,count)))return false;
    // Writing 5678 again here would reset all the data we just restored.
    return state==0x5678 || bus.checked(start,state);
  }
};

/*
 * Analyse the saved preview after capture stops, never inside the DMA callback.
 * Frequency is estimated from hysteresis-qualified positive zero crossings.
 * Harmonics use a Hann-windowed projection at that estimated frequency. These
 * short-record results are illustrative, not certified power-quality readings.
 */
struct WaveResult {
  double mean=NAN,rms=NAN,peakAc=NAN,crest=NAN,frequency=NAN,thd=NAN;
  double codeUse=NAN;
  int32_t minimum=0,maximum=0;
  unsigned nearRail=0;
  bool valid=false;
};
inline WaveResult analyse(const int32_t *samples,size_t count,double sampleHz=8000) {
  WaveResult r;
  if(!samples||count<64||!isfinite(sampleHz)||sampleHz<=0)return r;
  double sum=0,sq=0,largest=0;
  r.minimum=r.maximum=samples[0];
  for(size_t i=0;i<count;++i){double x=samples[i];sum+=x;sq+=x*x;
    if(samples[i]<r.minimum)r.minimum=samples[i];if(samples[i]>r.maximum)r.maximum=samples[i];
    if(fabs(x)>largest)largest=fabs(x);if(fabs(x)>=CODE_LIMIT*.98)++r.nearRail;}
  r.mean=sum/count;r.rms=sqrt(fmax(0.0,sq/count-r.mean*r.mean));
  r.peakAc=fmax(fabs(r.maximum-r.mean),fabs(r.minimum-r.mean));
  r.codeUse=largest/CODE_LIMIT;
  if(r.rms<=1)return r;
  r.crest=r.peakAc/r.rms;r.valid=true;
  bool armed=false;double first=0,last=0;unsigned crossings=0;
  for(size_t i=1;i<count;++i){double a=samples[i-1]-r.mean,b=samples[i]-r.mean;
    if(b < -r.peakAc*.05)armed=true;
    if(armed&&a<=0&&b>0){double at=(i-1)+(-a)/(b-a);if(!crossings)first=at;last=at;++crossings;armed=false;}}
  if(crossings<4||last<=first)return r;
  r.frequency=(crossings-1)*sampleHz/(last-first);
  if(r.frequency<45||r.frequency>65)return r;
  double fundamental=0,harmonicPower=0;
  for(unsigned h=1;h<=15;++h){double real=0,imag=0;
    for(size_t i=0;i<count;++i){double weight=.5-.5*cos(2*MATH_PI*i/(count-1));
      double angle=2*MATH_PI*h*r.frequency*i/sampleHz;
      double x=(samples[i]-r.mean)*weight;real+=x*cos(angle);imag+=x*sin(angle);}
    double power=real*real+imag*imag;
    if(h==1)fundamental=power;else harmonicPower+=power;}
  if(fundamental>0)r.thd=sqrt(harmonicPower/fundamental)*100;
  return r;
}
} // namespace transformer
