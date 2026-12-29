/* DitroniX.net | IPEM S3-AI MQTT E36 Metering | network transport, separate from MQTT.
 * The W5500 uses SPI2 and its verified board pins. The ATM uses SPI3 independently; SD chip selects stay HIGH.
 */
#pragma once
#include "mqtt_config.h"
#include <esp_timer.h>
#include <time.h>
#if IPEM_USE_ETHERNET
#include <SPI.h>
#include <Ethernet.h>
#else
#include <WiFi.h>
#if IPEM_MQTT_TLS
#include <WiFiClientSecure.h>
#endif
#endif

namespace demo {
#if IPEM_USE_ETHERNET
EthernetClient networkClient;
uint8_t ethernetMac[6];
#elif IPEM_MQTT_TLS
WiFiClientSecure networkClient;
#else
WiFiClient networkClient;
#endif
uint32_t lastNetworkAttempt=0;

static const char *transportName(){return IPEM_USE_ETHERNET?"Ethernet":"Wi-Fi";}
static uint64_t uptimeSeconds(){return uint64_t(esp_timer_get_time())/1000000ULL;}
static bool settingsReady(){
  if(!strlen(DEMO_MQTT_HOST)||!strcmp(DEMO_MQTT_HOST,"CHANGE_ME"))return false;
#if !IPEM_USE_ETHERNET
  if(!strlen(DEMO_WIFI_SSID)||!strcmp(DEMO_WIFI_SSID,"CHANGE_ME"))return false;
#if IPEM_MQTT_TLS
  if(!strlen(DEMO_MQTT_ROOT_CA))return false;
#endif
#endif
  return DEMO_MQTT_PORT>0;
}
static bool networkReady(){
#if IPEM_USE_ETHERNET
  return Ethernet.hardwareStatus()!=EthernetNoHardware &&
    Ethernet.linkStatus()!=LinkOFF && Ethernet.localIP()!=IPAddress(0,0,0,0);
#else
  return WiFi.status()==WL_CONNECTED;
#endif
}
static bool clockReady(){
#if IPEM_MQTT_TLS
  return time(nullptr)>1700000000;  // TLS needs a plausible clock for certificates.
#else
  return true;
#endif
}
static void beginNetwork(){
#if IPEM_USE_ETHERNET
  uint64_t unique=ESP.getEfuseMac();
  for(uint8_t n=0;n<6;++n)ethernetMac[n]=uint8_t(unique>>(8*n));
  ethernetMac[0]=(ethernetMac[0]|0x02)&0xFE; // Unique local unicast MAC.
  pinMode(cfg::ETH_RESET,OUTPUT);digitalWrite(cfg::ETH_RESET,LOW);delay(50);
  digitalWrite(cfg::ETH_RESET,HIGH);delay(150);
  SPI.begin(cfg::ETH_CLOCK,cfg::ETH_MISO,cfg::ETH_MOSI,cfg::ETH_CS);
  Ethernet.init(cfg::ETH_CS);
  (void)Ethernet.begin(ethernetMac,3000,500);
#else
  WiFi.mode(WIFI_STA);WiFi.setAutoReconnect(true);
  WiFi.begin(DEMO_WIFI_SSID,DEMO_WIFI_PASSWORD);
#if IPEM_MQTT_TLS
  networkClient.setCACert(DEMO_MQTT_ROOT_CA);
  networkClient.setHandshakeTimeout(3);
  configTime(0,0,DEMO_NTP_SERVER);
#endif
#endif
  lastNetworkAttempt=millis();
}
static void serviceNetwork(){
#if IPEM_USE_ETHERNET
  if(networkReady())Ethernet.maintain();
#endif
  if(networkReady()||uint32_t(millis()-lastNetworkAttempt)<15000)return;
  lastNetworkAttempt=millis();
#if IPEM_USE_ETHERNET
  if(Ethernet.linkStatus()!=LinkOFF)(void)Ethernet.begin(ethernetMac,3000,500);
#else
  WiFi.begin(DEMO_WIFI_SSID,DEMO_WIFI_PASSWORD);
#endif
}
}
