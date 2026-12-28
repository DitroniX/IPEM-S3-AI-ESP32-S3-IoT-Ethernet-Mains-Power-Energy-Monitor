/*
  DitroniX | IPEM S3-AI | MQTT Basics | 0.1.0-dev.1
  Dave Williams / DitroniX | https://ditronix.net
  Guide: https://docs.ditronix.net/projects/ipem-s3-ai/MQTT
  Code: Code/Arduino/MQTT_Basics | SPDX-License-Identifier: MIT

  A small communication example: publish REAL board diagnostics to a broker.
  Optional retained discovery describes Home Assistant entities. Compatible
  Domoticz discovery gateways can use that format; a dedicated Custom sensor
  can alternatively receive an optional domoticz/in uptime update.

  This firmware does not read the ATM90E36A, acquire DMA, control equipment or
  write a microSD card. Uptime, free heap and Wi-Fi RSSI are not power readings.
  Open this .ino in Arduino IDE. PlatformIO configuration is optional.
  See README for libraries, private settings, expected output and limitations.
*/
#include <Arduino.h>
#include <esp_arduino_version.h>
#include "mqtt_messages.h"
#if IPEM_ENABLE_RGB
#include "esp32-hal-rgb-led.h"
#endif

bool configured=false,publishRequested=false;
uint32_t lastMqttAttempt=0,lastPublish=0,blueUntil=0;
char command[40]{};uint8_t commandLength=0;

/* Active-low USER LED pulses briefly every two seconds. Dim RGB shows red for
 * network unavailable, amber for broker/clock wait, green for MQTT connected,
 * and a short blue cue after a state publish. Connection calls can briefly block
 * the loop; the heartbeat is a liveness cue, not a real-time timing guarantee.
*/
void indicators(){
  bool pulse=millis()%2000<80;static int previousPulse=-1;
  if(int(pulse)!=previousPulse){digitalWrite(cfg::HEARTBEAT,pulse?LOW:HIGH);previousPulse=pulse;}
#if IPEM_ENABLE_RGB
  int state=!configured||!demo::networkReady()?0:!demo::mqtt.connected()?1:
    int32_t(blueUntil-millis())>0?3:2;
  static int previous=-1;if(state==previous)return;previous=state;
  uint8_t r=state<2?cfg::RGB_LEVEL:0,g=state==1?cfg::RGB_LEVEL/2:state==2?cfg::RGB_LEVEL:0,b=state==3?cfg::RGB_LEVEL:0;
#if ESP_ARDUINO_VERSION_MAJOR>=3
  rgbLedWrite(cfg::RGB,r,g,b);
#else
  neopixelWrite(cfg::RGB,r,g,b);
#endif
#endif
}
void serialCommands(){
  while(Serial.available()){
    char c=char(Serial.read());if(c=='\r')continue;
    if(c=='\n'){
      command[commandLength]=0;
      if(!strcmp(command,"version"))Serial.println(cfg::VERSION);
      else if(!strcmp(command,"publish"))publishRequested=true;
      else if(!strcmp(command,"discovery"))demo::discoveryPending=cfg::HOME_ASSISTANT_DISCOVERY;
      else if(!strcmp(command,"clear-discovery"))Serial.println(demo::mqtt.connected()&&demo::clearDiscovery()?"This device's discovery removed.":"Not connected or cleanup failed.");
      else if(!strcmp(command,"status"))Serial.printf("Network %s; MQTT %s; outgoing telemetry %lu.\n",demo::networkReady()?"ready":"waiting",demo::mqtt.connected()?"connected":"waiting",(unsigned long)demo::messageNo);
      else if(commandLength)Serial.println("Commands: version, status, publish, discovery, clear-discovery");
      commandLength=0;
    }else if(commandLength<sizeof command-1)command[commandLength++]=c;
    else commandLength=0;
  }
  /* A debounced press requests one publish. Holding USER during reset enters
   * the ESP's bootloader, so press it only after this example has started.
   */
  static bool raw=true,stable=true;static uint32_t changed=0;
  bool value=digitalRead(cfg::USER);if(value!=raw){raw=value;changed=millis();}
  if(value!=stable&&uint32_t(millis()-changed)>=40){stable=value;if(!stable)publishRequested=true;}
}
void setup(){
  pinMode(cfg::HEARTBEAT,OUTPUT);digitalWrite(cfg::HEARTBEAT,HIGH);pinMode(cfg::USER,INPUT_PULLUP);
  Serial.begin(115200);delay(200);
  Serial.printf("IPEM S3-AI MQTT Basics %s | DitroniX.net\n",cfg::VERSION);
  configured=demo::settingsReady()&&demo::makeTopics()&&demo::configureMqtt();
  if(!configured){Serial.println("Copy mqtt_secrets.example.h to mqtt_secrets.h and configure your network/broker.");return;}
  Serial.printf("Transport: %s. State topic: %s\n",demo::transportName(),demo::stateTopic);
  Serial.println("Real board diagnostics only. No metering or equipment control.");
  demo::beginNetwork();lastMqttAttempt=millis()-cfg::RETRY_MS;
  lastPublish=millis()-cfg::PUBLISH_MS;
}
void loop(){
  indicators();serialCommands();
  if(!configured){delay(5);return;}
  demo::serviceNetwork();
  if(!demo::networkReady()||!demo::clockReady()){delay(2);return;}
  if(!demo::mqtt.connected()){
    if(uint32_t(millis()-lastMqttAttempt)>=cfg::RETRY_MS){lastMqttAttempt=millis();if(demo::connectMqtt())publishRequested=true;}
    delay(2);return;
  }
  demo::mqtt.poll();
  if(demo::discoveryPending){
    demo::discoveryPending=!demo::publishDiscovery();
    if(demo::discoveryPending){demo::mqtt.stop();return;}
    Serial.println("Retained discovery published for this device.");
  }
  if(publishRequested||uint32_t(millis()-lastPublish)>=cfg::PUBLISH_MS){
    publishRequested=false;lastPublish=millis();
    if(demo::publishTelemetry())blueUntil=millis()+80;
    else{Serial.println("Telemetry send failed; reconnecting.");demo::mqtt.stop();}
  }
  delay(2);
}
