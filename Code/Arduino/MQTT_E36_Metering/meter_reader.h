/*
 * DitroniX.net | IPEM S3-AI MQTT E36 Metering 0.1.0-dev.1 | GPL-3.0-only
 * Adapted from DitroniX SPI Monitor: checked SPI and coherent RMS reads.
 * Metering and networking run sequentially in loop(); no concurrent SPI owner.
 */
#pragma once
#include <Arduino.h>
#include <cmath>
#include "meter_config.h"
#include "spi_bus.h"
#include "meter_math.h"
namespace metering {
static ipem_spi::RegisterBus bus;
static bool ready=false,valid=false;
static float volts[3]{},amps[4]{};
static uint32_t lastRead=0,failedReads=0,echoErrors=0,lowerErrors=0,incoherent=0;
static const char *status="Not initialized";
/* LastSPIData (0x0F) echoes the previous transaction; read it immediately.
 * A failed read invalidates this whole set. Do not substitute fabricated zeros.
 */
static bool read(uint16_t reg,uint16_t &value){
  uint16_t echo;
  if(!bus.read(reg,value)||!bus.read(0x0F,echo))return false;
  if(value!=echo){++echoErrors;return false;}return true;
}
static bool rms24(uint16_t reg,float scale,float &value){
  for(int attempt=0;attempt<3;++attempt){
    uint16_t hi,lo,again;
    if(!read(reg,hi)||!read(reg+0x10,lo)||!read(reg,again))return false;
    if(lo&255){++lowerErrors;return false;}
    if(hi==again){value=home_math::measurement(hi,lo,false)*scale;return true;}
  }
  ++incoherent;return false;
}
/* Opening a calibration group resets it. Rewrite every word plus checksum,
 * then seal it. Read-back checks cover configuration as well as measurements.
 */
static bool block(uint16_t start,const uint16_t *values,size_t count){
  if(!bus.checked(start,0x5678))return false;
  for(size_t n=0;n<count;++n)if(!bus.checked(start+1+n,values[n]))return false;
  return bus.checked(start+1+count,home_math::checksum(values,count))&&bus.checked(start,0x8765);
}
static void printSettings(){
  Serial.printf("Meter profile: %s; ready=%d valid=%d; SPI %d kHz; failed sets=%lu\n",meter_cfg::PROFILE_NAMES[meter_cfg::PROFILE],ready,valid,bus.actual_khz,(unsigned long)failedReads);
  Serial.printf("MMode0[0x33]=0x%04X MMode1[0x34]=0x%04X\n",0x0087|(meter_cfg::LINE_HZ==60?0x1000:0),meter_cfg::MMODE1);
  for(int n=0;n<3;++n)Serial.printf("Ugain%d[0x%02X]=%u; software x%.6f\n",n+1,0x61+4*n,meter_cfg::VOLTAGE_GAIN[n],meter_cfg::VOLTAGE_MULTIPLIER[n]);
  for(int n=0;n<4;++n)Serial.printf("Igain%d[0x%02X]=%u; software x%.6f\n",n+1,n<3?0x62+4*n:0x6D,meter_cfg::CURRENT_GAIN[n],meter_cfg::CURRENT_MULTIPLIER[n]);
}
static bool begin(){
  for(float x:meter_cfg::VOLTAGE_MULTIPLIER)if(!std::isfinite(x)||x<=0)return false;
  for(float x:meter_cfg::CURRENT_MULTIPLIER)if(!std::isfinite(x)||x<=0)return false;
  status="SPI initialization failed";
  if(!bus.begin()||!bus.write(0x70,0x789A))return false;
  delay(20);
  /* All three RMS channel engines stay enabled (3P4W mode), including in
   * single/split examples. Only RMS is published; E36 power/energy totals
   * are deliberately unused, so this is not a three-wire power algorithm.
   */
  const uint16_t config[10]={0x0861,0xC468,uint16_t(0x0087|(meter_cfg::LINE_HZ==60?0x1000:0)),meter_cfg::MMODE1,0,0,0,0,0,0};
  const uint16_t cal[12]={},harm[6]={};
  const uint16_t adj[14]={meter_cfg::VOLTAGE_GAIN[0],meter_cfg::CURRENT_GAIN[0],0,0,meter_cfg::VOLTAGE_GAIN[1],meter_cfg::CURRENT_GAIN[1],0,0,meter_cfg::VOLTAGE_GAIN[2],meter_cfg::CURRENT_GAIN[2],0,0,meter_cfg::CURRENT_GAIN[3],0};
  if(!block(0x30,config,10)||!block(0x40,cal,12)||!block(0x50,harm,6)||!block(0x60,adj,14)||!bus.speed(meter_cfg::SPI_HZ))return false;
  delay(1000);ready=true;status="Waiting for first RMS set";lastRead=millis()-meter_cfg::READ_MS;
  printSettings();return true;
}
static void service(){
  if(!ready||uint32_t(millis()-lastRead)<meter_cfg::READ_MS)return;
  lastRead=millis();valid=false;bool ok=true;
  float v[3]{},i[4]{};
  for(int n=0;n<3;++n){
    if(meter_cfg::voltageEnabled(n))ok=rms24(0xD9+n,.01f,v[n])&&ok;
    ok=rms24(0xDD+n,.001f,i[n])&&ok;
  }
  /* 0xD8 = measured fourth input IrmsN1, unsigned 16-bit, 0.001 A/LSB.
   * 0xDC is CALCULATED neutral; it is not the fourth physical CT input.
   */
  uint16_t fourth;ok=read(0xD8,fourth)&&ok;
  if(!ok){++failedReads;status="SPI format/echo check failed";return;}
  i[3]=fourth*.001f;
  for(int n=0;n<3;++n)volts[n]=v[n]*meter_cfg::VOLTAGE_MULTIPLIER[n];
  for(int n=0;n<4;++n)amps[n]=i[n]*meter_cfg::CURRENT_MULTIPLIER[n];
  valid=true;status="SPI RMS monitoring";
}
}
