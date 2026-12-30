/* Dave Williams / DitroniX | IPEM S3-AI Transformer Analysis 0.1.7-dev.1.
 * Optional demonstration panel: SSD1306 128x32, I2C SDA=8 / SCL=9.
 * Address ACK is not model detection. Disable with -DENABLE_TRANSFORMER_OLED=0
 * for another peripheral at 0x3C/0x3D. Uses the same MIT GyverOLED library and
 * pin mapping as the bench-tested optional-panel examples; LICENSE is bundled.
 * Display-only values never alter calibration, thresholds or waveform data.
 */
#pragma once
#ifndef ENABLE_TRANSFORMER_OLED
#define ENABLE_TRANSFORMER_OLED 1
#endif
#if ENABLE_TRANSFORMER_OLED
#include <Wire.h>
#include <GyverOLED.h>
namespace transformer_oled {
using Panel=GyverOLED<SSD1306_128x32,OLED_BUFFER>;
static Panel first(0x3C),second(0x3D);
static Panel *panel=nullptr;
inline bool present(){return panel!=nullptr;}
inline void begin(){
  Wire.begin(8,9);Wire.setClock(100000);Wire.setTimeOut(20);
  for(uint8_t address:{uint8_t(0x3C),uint8_t(0x3D)}){
    Wire.beginTransmission(address);
    if(Wire.endTransmission()==0){panel=address==0x3C?&first:&second;break;}
  }
  if(panel){panel->init(8,9);panel->setContrast(48);panel->setScale(1);}
  Serial.printf("TC_OLED,present=%d,model_config=SSD1306_128x32,SDA=8,SCL=9,display_only=1\n",present());
}
inline void stage(const char *text){
  if(!panel)return;
  panel->clear();panel->setCursor(0,0);panel->print("IPEM S3-AI Xfmr");
  panel->setCursor(0,1);panel->print(text);
  panel->setCursor(0,3);panel->print("SPI + DMA utility");panel->update();
}
inline void value(double number,unsigned decimals){if(isfinite(number))panel->print(number,decimals);else panel->print("--");}
inline void draw(const char *state,const char *profile,const char *version,double reference,
                 double measured,uint16_t gain,unsigned pga,bool prepared,double difference,
                 double thd,bool calibrating,unsigned samples,unsigned updates,bool calibrated){
  if(!panel)return;
  const unsigned page=(millis()/4000)%3;
  panel->clear();panel->setCursor(0,0);panel->print("IPEM S3-AI Xfmr");
  panel->setCursor(0,1);
  if(page==0){
    panel->print(state);panel->setCursor(0,2);panel->print("Ref ");value(reference,2);panel->print(" V");
    panel->setCursor(0,3);panel->print("V1  ");value(measured,2);panel->print(" V");
  }else if(page==1){
    panel->print(prepared?"PGA ":"PGA request ");panel->print(pga);panel->print("x");
    panel->setCursor(0,2);panel->print("UgainA ");panel->print(gain);
    panel->setCursor(0,3);panel->print("Diff ");value(difference,3);panel->print("%");
  }else{
    if(calibrating){panel->print("Cal ");panel->print(samples);panel->print("/8 Upd ");panel->print(updates);panel->print("/3");}
    else panel->print(calibrated?"Gain applied*":"THD estimate V1");
    panel->setCursor(0,2);panel->print("THD ");value(thd,2);panel->print("%");
    panel->setCursor(0,3);panel->print(calibrated?"*Volatile; see serial":profile);
  }
  panel->update();
}
}
#else
namespace transformer_oled {
inline bool present(){return false;}
inline void begin(){Serial.println("TC_OLED,present=0,disabled=1");}
inline void stage(const char *){}
inline void draw(const char *,const char *,const char *,double,double,uint16_t,unsigned,bool,double,double,bool,unsigned,unsigned,bool){}
}
#endif
