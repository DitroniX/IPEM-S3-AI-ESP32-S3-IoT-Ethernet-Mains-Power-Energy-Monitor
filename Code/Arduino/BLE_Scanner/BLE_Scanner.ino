/*
  DitroniX | IPEM S3-AI | BLE Scanner | 0.1.0-dev.1
  Dave Williams / DitroniX | https://ditronix.net | SPDX-License-Identifier: MIT
  Guide: https://docs.ditronix.net/projects/ipem-s3-ai/BLE

  List nearby Bluetooth LE advertisements using Arduino-ESP32 2.0.17.
  This does not connect, pair, scan Bluetooth Classic, access the ATM90E36A
  or measure the distance to a device. RSSI is received signal strength.
  Open this .ino in Arduino IDE; PlatformIO configuration is optional.
*/
#include <Arduino.h>
#include <atomic>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <esp32-hal-rgb-led.h>
#include "scanner_config.h"

BLEScan *scanner=nullptr;
std::atomic<bool> finished{false};
bool scanning=false,requested=false;
uint32_t started=0,greenUntil=0,scanNumber=0;

/* The completion callback only signals the main loop. Serial output and
 * releasing scan results happen in loop(), after scanning has finished.
 */
void scanComplete(BLEScanResults){finished.store(true);}
void indicators(){
  digitalWrite(cfg::HEARTBEAT,millis()%2000<80?LOW:HIGH);
  int state=scanning?1:int32_t(greenUntil-millis())>0?2:0;
  static int previous=-1;if(previous==state)return;previous=state;
  neopixelWrite(cfg::RGB,state==0?cfg::RGB_LEVEL:0,state==0?cfg::RGB_LEVEL/2:state==2?cfg::RGB_LEVEL:0,state==1?cfg::RGB_LEVEL:0);
}
void printName(const std::string &name){
  if(name.empty()){Serial.print("(not advertised)");return;}
  /* Advertisements are untrusted text. Keep terminal control characters out
   * of the serial view and cap the displayed name. Original data is untouched.
   */
  size_t n=0;for(unsigned char c:name){if(n++>=48){Serial.print("...");break;}Serial.write(c>=32&&c<127?c:'?');}
}
void showResults(){
  BLEScanResults results=scanner->getResults();
  Serial.printf("SCAN %lu complete: %d advertising addresses seen\n",(unsigned long)scanNumber,results.getCount());
  Serial.println("Index | RSSI dBm | Name | First advertised service");
  for(int i=0;i<results.getCount();++i){
    BLEAdvertisedDevice device=results.getDevice(i);
    Serial.printf("%d | %d | ",i+1,device.getRSSI());printName(device.getName());Serial.print(" | ");
    Serial.print(device.haveServiceUUID()?device.getServiceUUID().toString().c_str():"(none in advertisement)");
    if(cfg::SHOW_ADDRESSES){Serial.print(" | ");Serial.print(device.getAddress().toString().c_str());}
    Serial.println();
  }
  scanner->clearResults();greenUntil=millis()+300;
}
void startScan(){
  requested=false;finished.store(false);scanning=true;started=millis();++scanNumber;
  Serial.printf("SCAN %lu started: %u seconds, %s\n",(unsigned long)scanNumber,cfg::SCAN_SECONDS,cfg::ACTIVE_SCAN?"active":"passive");
  if(!scanner->start(cfg::SCAN_SECONDS,scanComplete,false)){
    scanning=false;Serial.println("Scan could not start; retry at the next interval.");
  }
}
void controls(){
  static bool raw=true,stable=true;static uint32_t changed=0;
  bool value=digitalRead(cfg::USER);if(value!=raw){raw=value;changed=millis();}
  if(value!=stable&&uint32_t(millis()-changed)>=40){stable=value;if(!stable)requested=true;}
  /* The single-letter serial command avoids a blocking line reader. */
  while(Serial.available()){char c=char(Serial.read());if(c=='s'||c=='S')requested=true;}
}
void setup(){
  pinMode(cfg::HEARTBEAT,OUTPUT);digitalWrite(cfg::HEARTBEAT,HIGH);pinMode(cfg::USER,INPUT_PULLUP);
  Serial.begin(115200);delay(200);
  Serial.printf("IPEM S3-AI BLE Scanner %s | DitroniX.net\n",cfg::VERSION);
  BLEDevice::init("IPEM BLE Scanner");scanner=BLEDevice::getScan();
  scanner->setActiveScan(cfg::ACTIVE_SCAN);scanner->setInterval(100);scanner->setWindow(80);
  started=millis()-cfg::PERIOD_MS;
  Serial.println("USER or serial 's' requests a scan; no pairing or connection is performed.");
}
void loop(){
  indicators();controls();
  if(scanning&&finished.exchange(false)){scanning=false;showResults();}
  if(!scanning&&(requested||uint32_t(millis()-started)>=cfg::PERIOD_MS))startScan();
  delay(2);
}
