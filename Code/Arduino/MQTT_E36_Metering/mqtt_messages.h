/* DitroniX.net | IPEM S3-AI MQTT E36 Metering | topics, JSON and optional discovery.
 * All output is diagnostic telemetry. No incoming equipment commands are used.
 */
#pragma once
#include <ArduinoMqttClient.h>
#include <ArduinoJson.h>
#include "mqtt_transport.h"
#include "meter_reader.h"

namespace demo {
MqttClient mqtt(networkClient);
char deviceId[48],stateTopic[160],availabilityTopic[160],birthTopic[160];
uint32_t messageNo=0;
bool discoveryPending=false;

static bool makeTopics(){
  snprintf(deviceId,sizeof deviceId,"ipem-s3ai-meter-%012llx",(unsigned long long)ESP.getEfuseMac());
  if(strpbrk(cfg::TOPIC_ROOT,"+#")||strpbrk(cfg::DISCOVERY_PREFIX,"+#"))return false;
  int a=snprintf(stateTopic,sizeof stateTopic,"%s/%s/state",cfg::TOPIC_ROOT,deviceId);
  int b=snprintf(availabilityTopic,sizeof availabilityTopic,"%s/%s/availability",cfg::TOPIC_ROOT,deviceId);
  int c=snprintf(birthTopic,sizeof birthTopic,"%s/status",cfg::DISCOVERY_PREFIX);
  return a>0&&size_t(a)<sizeof stateTopic&&b>0&&size_t(b)<sizeof availabilityTopic&&c>0&&size_t(c)<sizeof birthTopic;
}
static bool publishText(const char *topic,const char *text,bool retained){
  size_t length=strlen(text);
  if(!mqtt.beginMessage(topic,(unsigned long)length,retained,0,false))return false;
  size_t written=mqtt.write((const uint8_t*)text,length);
  return mqtt.endMessage()==1&&written==length;
}
static bool publishJson(const char *topic,JsonDocument &doc,bool retained){
  if(doc.overflowed())return false;
  size_t length=measureJson(doc);
  if(!mqtt.beginMessage(topic,(unsigned long)length,retained,0,false))return false;
  size_t written=serializeJson(doc,mqtt);
  return mqtt.endMessage()==1&&written==length;
}
static bool discoveryTopic(const char *key,char *topic,size_t capacity){
  int n=snprintf(topic,capacity,"%s/sensor/%s_%s/config",cfg::DISCOVERY_PREFIX,deviceId,key);
  return n>0&&size_t(n)<capacity;
}
/* A retained discovery message describes an entity; it is not a measurement.
 * Home Assistant and compatible Domoticz discovery gateways consume it.
 */
static bool discoverSensor(const char *key,const char *name,const char *unit,const char *deviceClass){
  char topic[192],unique[80],valueTemplate[112];
  if(!discoveryTopic(key,topic,sizeof topic))return false;
  snprintf(unique,sizeof unique,"%s_%s",deviceId,key);
  snprintf(valueTemplate,sizeof valueTemplate,"{{ value_json.%s }}",key);
  JsonDocument doc;
  doc["name"]=name;doc["unique_id"]=unique;doc["state_topic"]=stateTopic;
  doc["value_template"]=valueTemplate;doc["unit_of_measurement"]=unit;
  if(strlen(deviceClass))doc["device_class"]=deviceClass;
  bool measurement=key[0]=='v'||key[0]=='i';
  if(measurement){
    doc["state_class"]="measurement";
    JsonArray availability=doc["availability"].to<JsonArray>();
    JsonObject connection=availability.add<JsonObject>();connection["topic"]=availabilityTopic;
    JsonObject readings=availability.add<JsonObject>();readings["topic"]=stateTopic;
    readings["value_template"]="{{ 'online' if value_json.meter_valid else 'offline' }}";
    doc["availability_mode"]="all";
  }else doc["entity_category"]="diagnostic";
  if(!measurement)doc["availability_topic"]=availabilityTopic;
  doc["payload_available"]="online";doc["payload_not_available"]="offline";
  doc["expire_after"]=(cfg::PUBLISH_MS+999)/1000*3+5;
  JsonObject device=doc["device"].to<JsonObject>();
  device["identifiers"].to<JsonArray>().add(deviceId);
  device["name"]=cfg::DEVICE_NAME;device["manufacturer"]="DitroniX";
  device["model"]="IPEM S3-AI MQTT E36 Metering";device["sw_version"]=cfg::VERSION;
  return publishJson(topic,doc,true);
}
static bool clearDiscovery(){
  const char *keys[]={"uptime_s","message_no","free_heap_b","rssi_dbm","v1_v","v2_v","v3_v","i1_a","i2_a","i3_a","i4_a"};
  bool ok=true;for(const char *key:keys){char topic[192];ok=discoveryTopic(key,topic,sizeof topic)&&publishText(topic,"",true)&&ok;}
  return ok;
}
static bool publishDiscovery(){
  bool ok=discoverSensor("uptime_s","Uptime","s","duration");
  ok=discoverSensor("message_no","Telemetry messages","messages","")&&ok;
  ok=discoverSensor("free_heap_b","Free heap","B","data_size")&&ok;
#if !IPEM_USE_ETHERNET
  ok=discoverSensor("rssi_dbm","Wi-Fi signal","dBm","signal_strength")&&ok;
#else
  // Remove only this device's old Wi-Fi entity after changing to Ethernet.
  char topic[192];ok=discoveryTopic("rssi_dbm",topic,sizeof topic)&&publishText(topic,"",true)&&ok;
#endif
  for(int n=0;n<3;++n){
    char key[12];snprintf(key,sizeof key,"v%d_v",n+1);
    if(meter_cfg::voltageEnabled(n))ok=discoverSensor(key,meter_cfg::VOLTAGE_NAMES[n],"V","voltage")&&ok;
    else{char topic[192];ok=discoveryTopic(key,topic,sizeof topic)&&publishText(topic,"",true)&&ok;}
  }
  for(int n=0;n<4;++n){char key[12];snprintf(key,sizeof key,"i%d_a",n+1);ok=discoverSensor(key,meter_cfg::CURRENT_NAMES[n],"A","current")&&ok;}
  return ok;
}
/* The only subscription is the discovery consumer's birth/status topic.
 * A callback queues work; it never starts nested publishes or controls hardware.
 */
static void onMessage(int messageSize){
  if(messageSize<0||messageSize>64){mqtt.stop();return;}
  char body[65]{};size_t n=0;
  while(mqtt.available()&&n<sizeof body-1)body[n++]=char(mqtt.read());
  if(mqtt.messageTopic()==birthTopic&&!strcmp(body,"online")&&cfg::HOME_ASSISTANT_DISCOVERY)discoveryPending=true;
}
static bool configureMqtt(){
  mqtt.setId(deviceId);mqtt.setCleanSession(true);
  mqtt.setKeepAliveInterval(20000);mqtt.setConnectionTimeout(3000);
  if(strlen(DEMO_MQTT_USERNAME))mqtt.setUsernamePassword(DEMO_MQTT_USERNAME,DEMO_MQTT_PASSWORD);
  mqtt.onMessage(onMessage);
  /* ArduinoMqttClient 0.1.8 returns zero from beginWill even on its normal
   * setup path. Check the payload write and endWill instead of treating that
   * return value as a beginMessage-style success flag.
   */
  mqtt.beginWill(availabilityTopic,(unsigned short)7,true,0);
  size_t written=mqtt.print("offline");return mqtt.endWill()==1&&written==7;
}
static bool connectMqtt(){
  if(!mqtt.connect(DEMO_MQTT_HOST,DEMO_MQTT_PORT)){
    Serial.printf("MQTT connection failed; code %d (see README).\n",mqtt.connectError());return false;
  }
  if(cfg::HOME_ASSISTANT_DISCOVERY&&!mqtt.subscribe(birthTopic,0)){mqtt.stop();return false;}
  discoveryPending=cfg::HOME_ASSISTANT_DISCOVERY;
  if(!publishText(availabilityTopic,"online",true)){mqtt.stop();return false;}
  Serial.println("MQTT connected; availability online.");return true;
}
static bool publishTelemetry(){
  JsonDocument doc;doc["uptime_s"]=uptimeSeconds();doc["message_no"]=messageNo+1;
  doc["free_heap_b"]=ESP.getFreeHeap();doc["transport"]=transportName();doc["firmware"]=cfg::VERSION;
#if !IPEM_USE_ETHERNET
  doc["rssi_dbm"]=WiFi.RSSI();
#endif
  doc["profile"]=meter_cfg::PROFILE_NAMES[meter_cfg::PROFILE];
  bool fresh=metering::valid&&uint32_t(millis()-metering::lastRead)<meter_cfg::READ_MS*3;
  doc["meter_valid"]=fresh;doc["meter_status"]=metering::status;
  doc["failed_read_sets"]=metering::failedReads;
  for(int n=0;n<3;++n)if(meter_cfg::voltageEnabled(n)){
    char key[12];snprintf(key,sizeof key,"v%d_v",n+1);
    if(fresh)doc[key]=metering::volts[n];else doc[key]=nullptr;
  }
  for(int n=0;n<4;++n){char key[12];snprintf(key,sizeof key,"i%d_a",n+1);
    if(fresh)doc[key]=metering::amps[n];else doc[key]=nullptr;
  }
  if(!publishJson(stateTopic,doc,false))return false;
  ++messageNo;Serial.print("TX state: ");serializeJson(doc,Serial);Serial.println();
  /* Explicit legacy Domoticz output is optional and NOT retained. A zero IDX
   * does nothing. Use a dedicated Custom sensor; this is not a switch command.
   */
  if(DEMO_DOMOTICZ_UPTIME_IDX>0){
    JsonDocument dz;dz["command"]="udevice";dz["idx"]=DEMO_DOMOTICZ_UPTIME_IDX;
    dz["nvalue"]=0;char value[32];snprintf(value,sizeof value,"%llu",(unsigned long long)uptimeSeconds());dz["svalue"]=value;
    if(!publishJson("domoticz/in",dz,false))Serial.println("Domoticz telemetry send failed; check connection.");
  }
  return true;
}
}
