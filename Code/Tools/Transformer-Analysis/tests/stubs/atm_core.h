/*
 * Dave Williams, DitroniX 2019-2026 | https://ditronix.net
 * IPEM S3-AI Transformer Analysis utility | package 0.1.7-dev.1
 * Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
 * Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
 * Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
 * Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
 */
// Host-only reset/checksum-aware fake meter. No serial or hardware access.
#pragma once
#include <map>
#include <cstring>
#include <cmath>
#include "transformer_analysis.h"
namespace ipem {
constexpr uint8_t I1=0x20,V1=0x10,V2=0x04,V3=0x01;
inline uint32_t sclk(int){return 1638400;}
inline int32_t decode(const uint8_t *p){uint32_t x=(uint32_t(p[0])<<16)|(uint32_t(p[1])<<8)|p[2];return x&0x800000?int32_t(x)-0x1000000:int32_t(x);}
using FrameFn=void(*)(const uint8_t*,size_t,uint32_t,void*);
struct Stats {
  uint32_t frames=8000,expected=8000,shorts=0,pad_errors=0,bytes=64000;
  bool ok=true,restored=true;
  double fps()const{return 8000;} double kbps()const{return 512;}
};
class Meter {
public:
  std::map<uint16_t,uint16_t> registers;
  int failOnce=-1;
  bool shortCapture=false;
  double amplitude=1500000,actualMains=240,waveHz=50,idealGain[3]={36000,37000,38000};
  Meter(){reset();}
  void reset(){
    registers.clear();registers[0x30]=registers[0x60]=0x6886;
    for(int a=0x31;a<=0x3a;++a)registers[a]=a*7;
    registers[0x34]=0x5555;registers[0x33]=0x0187;
    for(int a=0x61;a<=0x6e;++a)registers[a]=a*13;
    registers[0x61]=30000;registers[0x01]=0;
    failOnce=-1;shortCapture=false;amplitude=1500000;actualMains=240;waveHz=50;
  }
  bool begin(int){return true;}
  bool rwTest(){return true;}
  bool armRemoved(){return true;}
  bool read(uint16_t r,uint16_t &v){
    if((r>=0xd9&&r<=0xdb)||(r>=0xe9&&r<=0xeb)){
      unsigned c=r>=0xe9?r-0xe9:r-0xd9;
      double scaled=actualMains*registers[0x61+c*4]/idealGain[c]*100;
      uint32_t q=uint32_t(scaled*256);v=r<0xe9?q/256:(q%256)<<8;return true;}
    v=registers[r];return true;
  }
  bool checked(uint16_t r,uint16_t v){
    if(failOnce==r){failOnce=-1;return false;}
    if((r==0x30||r==0x60)&&v==0x5678){
      unsigned first=r+1,last=r==0x30?0x3a:0x6e;
      for(unsigned a=first;a<=last;++a)registers[a]=0;
    }
    registers[r]=v;
    if((r==0x30||r==0x60)&&v==0x8765){
      unsigned first=r+1,count=r==0x30?10:14;uint16_t data[14]={};
      for(unsigned i=0;i<count;++i)data[i]=registers[first+i];
      if(registers[first+count]!=transformer::checksum(data,count))registers[1]|=r==0x30?0x4000:0x100;
    }
    return true;
  }
  Stats capture(uint8_t mask,int,int,unsigned,bool,FrameFn fn,void *ctx){
    for(unsigned n=0;n<8000;++n){uint8_t p[12]={};
      unsigned wire=0;const uint8_t bits[3]={V1,V2,V3};
      for(unsigned c=0;c<3;++c)if(mask&bits[c]){int32_t v=int32_t(amplitude*(1-c*.002)*sin(2*transformer::MATH_PI*waveHz*n/8000));
        uint32_t raw=uint32_t(v)&0xffffff;p[wire*4]=raw>>16;p[wire*4+1]=raw>>8;p[wire*4+2]=raw;++wire;}
      fn(p,mask==V1?4:12,n,ctx);}
    fakeMillis+=1000;Stats st;st.bytes=8000*(mask==V1?4:12);if(shortCapture)st.shorts=1;return st;
  }
};
}
