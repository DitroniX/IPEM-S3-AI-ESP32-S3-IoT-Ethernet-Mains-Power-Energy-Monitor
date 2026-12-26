/* DitroniX.net | Execute the real sketch with console input on a computer.
   This is a host verification run, not an ESP32-S3 measurement or timing. */
#include <iostream>
#include <cassert>
#include "../../TinyML_Sine/TinyML_Sine.ino"
HostSerial Serial;
bool hostUseClock=false;
uint32_t hostMs=0,hostRgb=0;
int hostGpio2=HIGH;
extern "C" void DebugLog(const char* text) { std::fputs(text,stderr); }
int main(int argc,char** argv) {
  setup();
  if(argc>1 && std::string(argv[1])=="--led-check") {
    hostUseClock=true;hostMs=2000;updateHeartbeat();assert(hostGpio2==LOW);
    hostMs=2100;updateHeartbeat();assert(hostGpio2==HIGH);
    hostMs=4000;updateHeartbeat();assert(hostGpio2==LOW);
    hostMs=0;beginVisual();assert(hostRgb==kRgbLevel);
    hostMs=150;updateRgb();assert(hostRgb==((static_cast<uint32_t>(kRgbLevel)<<16)|(static_cast<uint32_t>(kRgbLevel/2)<<8)));
    visual=VisualState::Done;hostMs=300;updateRgb();assert(hostRgb==(static_cast<uint32_t>(kRgbLevel)<<8));
    hostMs=650;updateRgb();assert(hostRgb==0);
    hostMs=651;visualError();assert(hostRgb==(static_cast<uint32_t>(kRgbLevel)<<16));
    hostMs=1301;updateRgb();assert(hostRgb==0);
    std::puts("LED_LOGIC_CHECK,PASS");return 0;
  }
  std::string line;
  while(std::getline(std::cin,line)) { Serial.feed(line+"\n");loop(); }
  return ready ? 0 : 1;
}
