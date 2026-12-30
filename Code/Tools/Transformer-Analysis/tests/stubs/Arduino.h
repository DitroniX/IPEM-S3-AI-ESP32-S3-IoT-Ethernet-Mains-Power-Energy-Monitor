/*
 * Dave Williams, DitroniX 2019-2026 | https://ditronix.net
 * IPEM S3-AI Transformer Analysis utility | package 0.1.7-dev.1
 * Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
 * Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
 * Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
 * Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
 */
// Host-only Arduino test shim; never included in a device firmware build.
#pragma once
#include <string>
#include <deque>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <stdint.h>
static uint32_t fakeMillis=0;
inline uint32_t millis(){return fakeMillis;}
inline void delay(uint32_t n){fakeMillis+=n;}
class String {
  std::string value;
public:
  String(){} String(const char *s):value(s){} String(const std::string &s):value(s){}
  unsigned length()const{return value.size();}
  const char *c_str()const{return value.c_str();}
  char operator[](unsigned n)const{return value[n];}
  String substring(unsigned a,unsigned b)const{return String(value.substr(a,b-a));}
  String &operator+=(char c){value+=c;return *this;}
  bool operator==(const char *s)const{return value==s;}
};
struct FakeSerial {
  std::string output;std::deque<char> input;
  void begin(unsigned){}
  void println(const char *s){output+=s;output+='\n';}
  void printf(const char *fmt,...){char buffer[2048];va_list args;va_start(args,fmt);vsnprintf(buffer,sizeof(buffer),fmt,args);va_end(args);output+=buffer;}
  int available(){return input.size();}
  int read(){char c=input.front();input.pop_front();return c;}
} Serial;
