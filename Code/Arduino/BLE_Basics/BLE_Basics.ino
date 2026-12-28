/*
  DitroniX | IPEM S3-AI | BLE Basics | 0.1.0-dev.1
  Dave Williams / DitroniX | https://ditronix.net
  https://docs.ditronix.net/projects/ipem-s3-ai/BLE
  Code/Arduino/BLE_Basics | SPDX-License-Identifier: MIT

  Two-board communication starter using Arduino-ESP32 2.0.17's bundled BLE.
  Build one peripheral and one central. A central writes PING <sequence>;
  the peripheral replies PONG <sequence> through a subscribed characteristic.
  This is diagnostic text, with no metering, equipment control or credentials.
  It does not configure pairing, bonding or encrypted/authenticated access.
  See README for setup, roles, serial output, indicators and limitations.
*/
#include <Arduino.h>
#include <atomic>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEClient.h>
#include <BLE2902.h>
#include <esp32-hal-rgb-led.h>
#include "ble_config.h"

/* BLE callbacks run outside loop(). A protected, one-message mailbox keeps
 * callbacks short and avoids calling Serial or starting nested GATT operations.
 * Oversized messages and mailbox overruns are counted, not silently truncated.
 */
portMUX_TYPE mailboxMux=portMUX_INITIALIZER_UNLOCKED;
char mailbox[21]{};
bool mailboxFull=false;
uint32_t dropped=0;
std::atomic<bool> linkUp{false},advertiseAgain{false};
uint32_t sent=0,replies=0,timeouts=0,lastSend=0,pendingSequence=0,lastScan=0,blueUntil=0;
bool pending=false,ready=false;

void receiveBytes(const uint8_t *data,size_t length){
  portENTER_CRITICAL(&mailboxMux);
  if(!length||length>=sizeof mailbox||mailboxFull){++dropped;}
  else{memcpy(mailbox,data,length);mailbox[length]=0;mailboxFull=true;}
  portEXIT_CRITICAL(&mailboxMux);
}
bool takeMessage(char (&out)[21]){
  portENTER_CRITICAL(&mailboxMux);
  bool present=mailboxFull;
  if(present){memcpy(out,mailbox,sizeof mailbox);mailboxFull=false;}
  portEXIT_CRITICAL(&mailboxMux);return present;
}
void clearMailbox(){portENTER_CRITICAL(&mailboxMux);mailboxFull=false;portEXIT_CRITICAL(&mailboxMux);}
bool parseSequence(const char *text,const char *verb,uint32_t &value){
  size_t n=strlen(verb);if(strncmp(text,verb,n)||text[n]!=' ')return false;
  const char *digits=text+n+1;if(!*digits)return false;
  uint64_t result=0;
  for(const char *p=digits;*p;++p){
    if(*p<'0'||*p>'9')return false;
    result=result*10+uint8_t(*p-'0');if(result>UINT32_MAX)return false;
  }
  value=uint32_t(result);return value!=0;
}

#if IPEM_BLE_CENTRAL
BLEClient *client=nullptr;
BLERemoteCharacteristic *remoteRx=nullptr,*remoteTx=nullptr;
class ConnectionCallbacks:public BLEClientCallbacks{
  void onConnect(BLEClient*)override{linkUp.store(true);}
  void onDisconnect(BLEClient*)override{linkUp.store(false);}
};
void notification(BLERemoteCharacteristic*,uint8_t *data,size_t length,bool){receiveBytes(data,length);}
/* Scan only for the configured service. This synchronous three-second scan
 * and connection setup can delay the heartbeat. Results are freed every pass.
 * UUID matching identifies this exercise, not an authenticated peer.
 */
void connectPeer(){
  BLEScan *scan=BLEDevice::getScan();
  BLEScanResults found=scan->start(3,false);
  ready=false;remoteRx=nullptr;remoteTx=nullptr;
  for(int n=0;n<found.getCount();++n){
    BLEAdvertisedDevice device=found.getDevice(n);
    if(!device.haveServiceUUID()||!device.isAdvertisingService(BLEUUID(cfg::SERVICE)))continue;
    if(!client->connect(&device))break;
    BLERemoteService *service=client->getService(cfg::SERVICE);
    if(service){remoteRx=service->getCharacteristic(cfg::RX);remoteTx=service->getCharacteristic(cfg::TX);}
    if(remoteRx&&remoteRx->canWrite()&&remoteTx&&remoteTx->canNotify()){
      remoteTx->registerForNotify(notification);
      clearMailbox();pending=false;ready=true;lastSend=millis()-cfg::INTERVAL_MS;
      Serial.println("Central: service found; notifications requested.");
    }else{Serial.println("Central: required characteristics unavailable.");client->disconnect();}
    break;
  }
  scan->clearResults();lastScan=millis();
}
void startRole(){
  client=BLEDevice::createClient();client->setClientCallbacks(new ConnectionCallbacks());
  BLEDevice::getScan()->setActiveScan(true);
  lastScan=millis()-cfg::SCAN_RETRY_MS;
  Serial.println("Role CENTRAL. Looking for the example peripheral.");
}
void serviceRole(){
  if(!linkUp.load()){
    ready=false;pending=false;
    if(uint32_t(millis()-lastScan)>=cfg::SCAN_RETRY_MS)connectPeer();
    return;
  }
  char received[21];
  if(takeMessage(received)){
    uint32_t number=0;
    if(parseSequence(received,"PONG",number)&&pending&&number==pendingSequence){
      pending=false;++replies;blueUntil=millis()+100;
      Serial.printf("RX %s | matched replies %lu\n",received,(unsigned long)replies);
    }else Serial.println("RX ignored: unexpected or unmatched reply.");
  }
  if(pending&&uint32_t(millis()-lastSend)>=cfg::REPLY_TIMEOUT_MS){
    pending=false;++timeouts;Serial.println("Reply timeout; reconnecting.");client->disconnect();return;
  }
  if(ready&&!pending&&uint32_t(millis()-lastSend)>=cfg::INTERVAL_MS){
    if(++sent==0)++sent;
    char text[21];snprintf(text,sizeof text,"PING %lu",(unsigned long)sent);
    pending=true;pendingSequence=sent;lastSend=millis();
    remoteRx->writeValue((uint8_t*)text,strlen(text),true);
    Serial.printf("TX %s\n",text);
  }
}
#else
BLEServer *server=nullptr;
BLECharacteristic *localTx=nullptr;
class ConnectionCallbacks:public BLEServerCallbacks{
  void onConnect(BLEServer*)override{linkUp.store(true);}
  void onDisconnect(BLEServer*)override{linkUp.store(false);advertiseAgain.store(true);}
};
class WriteCallbacks:public BLECharacteristicCallbacks{
  void onWrite(BLECharacteristic *characteristic)override{
    std::string value=characteristic->getValue();
    receiveBytes((const uint8_t*)value.data(),value.size());
  }
};
void startRole(){
  server=BLEDevice::createServer();server->setCallbacks(new ConnectionCallbacks());
  BLEService *service=server->createService(cfg::SERVICE);
  BLECharacteristic *rx=service->createCharacteristic(cfg::RX,BLECharacteristic::PROPERTY_WRITE);
  rx->setCallbacks(new WriteCallbacks());
  localTx=service->createCharacteristic(cfg::TX,BLECharacteristic::PROPERTY_READ|BLECharacteristic::PROPERTY_NOTIFY);
  localTx->addDescriptor(new BLE2902());
  localTx->setValue("Ready");service->start();
  BLEAdvertising *advertising=BLEDevice::getAdvertising();
  advertising->addServiceUUID(cfg::SERVICE);advertising->setScanResponse(true);advertising->start();
  Serial.println("Role PERIPHERAL. Advertising the example service.");
}
void serviceRole(){
  if(advertiseAgain.exchange(false)){clearMailbox();server->startAdvertising();Serial.println("Peripheral: advertising again.");}
  char received[21];if(!takeMessage(received))return;
  uint32_t number=0;
  if(!linkUp.load()||!parseSequence(received,"PING",number)){Serial.println("RX ignored: expected PING and a positive sequence.");return;}
  char response[21];snprintf(response,sizeof response,"PONG %lu",(unsigned long)number);
  localTx->setValue(std::string(response));localTx->notify();++replies;blueUntil=millis()+100;
  Serial.printf("RX %s | TX %s\n",received,response);
}
#endif

/* Brief active-low status LED heartbeat, amber waiting, green connected and
 * blue on a reply. Low RGB brightness suits a bench. No OLED is required.
 */
void indicators(){
  digitalWrite(cfg::HEARTBEAT,millis()%2000<80?LOW:HIGH);
  int state=!linkUp.load()?0:int32_t(blueUntil-millis())>0?2:1;
  static int previous=-1;if(previous==state)return;previous=state;
  neopixelWrite(cfg::RGB,state==0?cfg::RGB_LEVEL:0,state==0?cfg::RGB_LEVEL/2:state==1?cfg::RGB_LEVEL:0,state==2?cfg::RGB_LEVEL:0);
}
void setup(){
  pinMode(cfg::HEARTBEAT,OUTPUT);digitalWrite(cfg::HEARTBEAT,HIGH);
  Serial.begin(115200);delay(200);
  Serial.printf("IPEM S3-AI BLE Basics %s | DitroniX.net\n",cfg::VERSION);
  BLEDevice::init(IPEM_BLE_CENTRAL?"IPEM BLE Central":"IPEM BLE Peripheral");startRole();
}
void loop(){indicators();serviceRole();delay(5);}
