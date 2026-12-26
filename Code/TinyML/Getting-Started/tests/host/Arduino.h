/* DitroniX.net | Host-test adapter only: serial and time, never model maths.
   The actual TensorFlow Lite Micro library executes the unchanged sketch. */
#pragma once
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <string>
constexpr int OUTPUT=1,LOW=0,HIGH=1;
extern bool hostUseClock;
extern uint32_t hostMs,hostRgb;
extern int hostGpio2;
inline void pinMode(uint8_t,int) {}
inline void digitalWrite(uint8_t pin,int value) { if(pin==2)hostGpio2=value; }
inline void neopixelWrite(uint8_t,uint8_t r,uint8_t g,uint8_t b) { hostRgb=(static_cast<uint32_t>(r)<<16)|(static_cast<uint32_t>(g)<<8)|b; }
struct HostSerial {
  std::deque<char> bytes;
  void begin(unsigned long) {}
  explicit operator bool() const { return true; }
  int available() const { return static_cast<int>(bytes.size()); }
  int read() { char c=bytes.front();bytes.pop_front();return c; }
  void feed(const std::string& text) { for(char c:text)bytes.push_back(c); }
  void println(const char* text) { std::puts(text); }
  template<class... Args> void printf(const char* format, Args... args) { std::printf(format,args...); }
};
extern HostSerial Serial;
inline uint32_t micros() {
  return static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
}
inline uint32_t millis() { return hostUseClock ? hostMs : micros()/1000; }
inline void delay(unsigned long) {}
