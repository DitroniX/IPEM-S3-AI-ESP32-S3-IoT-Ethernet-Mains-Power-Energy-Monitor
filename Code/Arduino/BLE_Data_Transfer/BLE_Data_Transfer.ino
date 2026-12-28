/*
  DitroniX | IPEM S3-AI | BLE Data Transfer | 0.1.0-dev.1
  Dave Williams / DitroniX | https://ditronix.net | SPDX-License-Identifier: MIT
  Guide: https://docs.ditronix.net/projects/ipem-s3-ai/BLE

  Separate from BLE Basics ping-pong: transfer a 256 KiB deterministic binary
  stream, then compare byte count and CRC32 at both ends. A small buffer handles
  each block; the receiver does not retain a file or access microSD/ATM/DMA.
  Arduino-ESP32 2.0.17 bundled BLE API. One central and one peripheral required.
  Diagnostic-only link: pairing/bonding/encryption are not configured here.
*/
#include <Arduino.h>
#include <atomic>
#include <BLEDevice.h>
#include <BLEClient.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <esp_timer.h>
#include <esp32-hal-rgb-led.h>
#include "transfer_config.h"

/* Protocol, little-endian integers:
 * START: A1, run-id:u32, total-bytes:u32, expected-CRC32:u32 (13 bytes).
 * DATA:  A2, run-id:u32, absolute-offset:u32, data (up to 235 bytes).
 * END:   A3, run-id:u32 (5 bytes).
 * REPLY: B0, result:u8, run-id:u32, received-bytes:u32, CRC32:u32 (14 bytes).
 * Results: 1 ready, 2 complete/PASS, 3 rejected/FAIL. ATT writes request a
 * response; the final application reply checks the complete stream as well.
 */
std::atomic<bool> connected{false},advertiseAgain{false};
portMUX_TYPE mux=portMUX_INITIALIZER_UNLOCKED;
uint32_t blueUntil=0;
uint32_t read32(const uint8_t *p){return uint32_t(p[0])|uint32_t(p[1])<<8|uint32_t(p[2])<<16|uint32_t(p[3])<<24;}
void write32(uint8_t *p,uint32_t n){for(int i=0;i<4;++i)p[i]=uint8_t(n>>(8*i));}
uint8_t pattern(uint32_t offset){return uint8_t(offset*37u+(offset>>8)+0x5Au);}
uint32_t updateCrc(uint32_t crc,const uint8_t *data,size_t n){
  for(size_t i=0;i<n;++i){crc^=data[i];for(int b=0;b<8;++b)crc=(crc>>1)^((0u-(crc&1u))&0xEDB88320u);}
  return crc;
}
void indicators(){
  digitalWrite(cfg::HEARTBEAT,millis()%2000<80?LOW:HIGH);
  int state=!connected.load()?0:int32_t(blueUntil-millis())>0?2:1;
  static int previous=-1;if(previous==state)return;previous=state;
  neopixelWrite(cfg::RGB,state==0?cfg::RGB_LEVEL:0,state==0?cfg::RGB_LEVEL/2:state==1?cfg::RGB_LEVEL:0,state==2?cfg::RGB_LEVEL:0);
}

#if IPEM_TRANSFER_CENTRAL
BLEClient *client=nullptr;
BLERemoteCharacteristic *remoteRx=nullptr,*remoteTx=nullptr;
uint8_t reply[14]{};bool replyReady=false;
uint32_t runId=0,expectedCrc=0,offset=0,lastScan=0,lastAction=0,lastProgress=0;
uint16_t mtu=23,chunk=11;
uint64_t startUs=0;
enum Stage{IDLE,WAIT_READY,SENDING,WAIT_RESULT,DONE};Stage stage=IDLE;
bool ready=false;
class ConnectionCallbacks:public BLEClientCallbacks{
  void onConnect(BLEClient*)override{connected.store(true);}
  void onDisconnect(BLEClient*)override{connected.store(false);}
};
void notification(BLERemoteCharacteristic*,uint8_t *data,size_t n,bool){
  if(n!=14||data[0]!=0xB0)return;
  portENTER_CRITICAL(&mux);memcpy(reply,data,14);replyReady=true;portEXIT_CRITICAL(&mux);
}
void beginTransfer(){
  runId=esp_random();if(!runId)runId=1;
  offset=0;lastProgress=0;startUs=esp_timer_get_time();
  uint8_t frame[13]={0xA1};write32(frame+1,runId);write32(frame+5,cfg::TRANSFER_BYTES);write32(frame+9,expectedCrc);
  portENTER_CRITICAL(&mux);replyReady=false;portEXIT_CRITICAL(&mux);
  stage=WAIT_READY;lastAction=millis();
  remoteRx->writeValue(frame,sizeof frame,true);
  Serial.printf("TRANSFER START bytes=%lu mtu=%u chunk=%u expected_crc=%08lx\n",(unsigned long)cfg::TRANSFER_BYTES,mtu,chunk,(unsigned long)expectedCrc);
}
void connectPeer(){
  BLEScan *scan=BLEDevice::getScan();BLEScanResults found=scan->start(3,false);
  ready=false;remoteRx=nullptr;remoteTx=nullptr;
  for(int i=0;i<found.getCount();++i){
    BLEAdvertisedDevice device=found.getDevice(i);
    if(!device.haveServiceUUID()||!device.isAdvertisingService(BLEUUID(cfg::SERVICE)))continue;
    if(!client->connect(&device))break;
    client->setMTU(247);mtu=client->getMTU();
    if(mtu<23){client->disconnect();break;}
    chunk=uint16_t(min(235,int(mtu)-12));
    BLERemoteService *service=client->getService(cfg::SERVICE);
    if(service){remoteRx=service->getCharacteristic(cfg::RX);remoteTx=service->getCharacteristic(cfg::TX);}
    if(remoteRx&&remoteRx->canWrite()&&remoteTx&&remoteTx->canNotify()){
      remoteTx->registerForNotify(notification);ready=true;stage=IDLE;
      Serial.println("Central: data service connected.");
    }else client->disconnect();
    break;
  }
  scan->clearResults();lastScan=millis();
}
void startRole(){
  /* Generate the reference CRC without allocating the entire test stream.
   * The same original byte pattern is generated again when each block is sent.
   */
  uint32_t crc=0xFFFFFFFFu;uint8_t buffer[235];
  for(uint32_t pos=0;pos<cfg::TRANSFER_BYTES;){
    size_t n=min(uint32_t(sizeof buffer),cfg::TRANSFER_BYTES-pos);
    for(size_t i=0;i<n;++i)buffer[i]=pattern(pos+i);
    crc=updateCrc(crc,buffer,n);pos+=n;
  }
  expectedCrc=crc^0xFFFFFFFFu;
  client=BLEDevice::createClient();client->setClientCallbacks(new ConnectionCallbacks());
  BLEDevice::getScan()->setActiveScan(true);lastScan=millis()-5000;
  Serial.println("Role CENTRAL / sender. Automatic transfer after connection; USER requests another.");
}
void serviceRole(){
  if(!connected.load()){
    ready=false;stage=IDLE;
    if(uint32_t(millis()-lastScan)>=5000)connectPeer();return;
  }
  if(!ready)return;
  if(stage==IDLE){beginTransfer();return;}
  uint8_t response[14];bool got;
  portENTER_CRITICAL(&mux);got=replyReady;if(got){memcpy(response,reply,14);replyReady=false;}portEXIT_CRITICAL(&mux);
  if(got&&read32(response+2)==runId){
    if(response[1]==1&&stage==WAIT_READY){stage=SENDING;lastAction=millis();}
    else if(stage==WAIT_RESULT&&response[1]==2&&read32(response+6)==cfg::TRANSFER_BYTES&&read32(response+10)==expectedCrc){
      uint64_t elapsed=uint64_t(esp_timer_get_time())-startUs;
      Serial.printf("TRANSFER PASS bytes=%lu elapsed_ms=%llu payload_Bps=%.2f mtu=%u chunk=%u crc=%08lx\n",(unsigned long)cfg::TRANSFER_BYTES,(unsigned long long)(elapsed/1000),double(cfg::TRANSFER_BYTES)*1000000.0/double(elapsed),mtu,chunk,(unsigned long)expectedCrc);
      stage=DONE;blueUntil=millis()+500;
    }else if(response[1]==3){Serial.println("TRANSFER FAIL receiver rejected stream.");stage=DONE;}
  }
  if((stage==WAIT_READY||stage==WAIT_RESULT)&&uint32_t(millis()-lastAction)>3000){Serial.println("TRANSFER FAIL application reply timeout.");stage=DONE;}
  if(stage==SENDING){
    if(uint64_t(esp_timer_get_time())-startUs>180000000ULL){Serial.println("TRANSFER FAIL overall timeout.");stage=DONE;return;}
    if(offset<cfg::TRANSFER_BYTES){
      uint8_t frame[244]={0xA2};write32(frame+1,runId);write32(frame+5,offset);
      uint16_t n=uint16_t(min(uint32_t(chunk),cfg::TRANSFER_BYTES-offset));
      for(uint16_t i=0;i<n;++i)frame[9+i]=pattern(offset+i);
      remoteRx->writeValue(frame,9+n,true);offset+=n;
      if(offset-lastProgress>=32768){lastProgress=offset;Serial.printf("Sent %lu/%lu bytes\n",(unsigned long)offset,(unsigned long)cfg::TRANSFER_BYTES);}
    }else{
      uint8_t frame[5]={0xA3};write32(frame+1,runId);stage=WAIT_RESULT;lastAction=millis();remoteRx->writeValue(frame,sizeof frame,true);
    }
  }
  static bool wasPressed=false;bool pressed=digitalRead(cfg::USER)==LOW;
  if(pressed&&!wasPressed&&stage==DONE)stage=IDLE;wasPressed=pressed;
}
#else
BLEServer *server=nullptr;BLECharacteristic *localTx=nullptr;
struct ReceiveState{uint32_t id=0,total=0,received=0,expected=0,crc=0xFFFFFFFFu;uint64_t started=0;bool active=false;}rx;
uint8_t event[14]{};bool eventReady=false;uint64_t eventElapsed=0;
/* Callback processing updates only a bounded 244-byte frame. CRC32 detects
 * accidental transfer corruption; it is not authentication or encryption.
 * The main loop performs notifications and serial output outside this lock.
 */
void result(uint8_t code){
  event[0]=0xB0;event[1]=code;write32(event+2,rx.id);write32(event+6,rx.received);write32(event+10,rx.crc^0xFFFFFFFFu);
  eventElapsed=uint64_t(esp_timer_get_time())-rx.started;eventReady=true;
}
class WriteCallbacks:public BLECharacteristicCallbacks{
  void onWrite(BLECharacteristic *characteristic)override{
    std::string value=characteristic->getValue();const uint8_t *p=(const uint8_t*)value.data();size_t n=value.size();
    if(n<5||n>244)return;
    portENTER_CRITICAL(&mux);
    if(p[0]==0xA1&&n==13){
      rx.id=read32(p+1);rx.total=read32(p+5);rx.expected=read32(p+9);rx.received=0;rx.crc=0xFFFFFFFFu;rx.started=esp_timer_get_time();
      rx.active=rx.id&&rx.total>0&&rx.total<=cfg::MAX_RECEIVE_BYTES;result(rx.active?1:3);
    }else if(rx.active&&read32(p+1)==rx.id){
      if(p[0]==0xA2&&n>9&&read32(p+5)==rx.received&&n-9<=rx.total-rx.received){
        rx.crc=updateCrc(rx.crc,p+9,n-9);rx.received+=n-9;
      }else if(p[0]==0xA3&&n==5){
        bool pass=rx.received==rx.total&&(rx.crc^0xFFFFFFFFu)==rx.expected;rx.active=false;result(pass?2:3);
      }else{rx.active=false;result(3);}
    }
    portEXIT_CRITICAL(&mux);
  }
};
class ConnectionCallbacks:public BLEServerCallbacks{
  void onConnect(BLEServer*)override{connected.store(true);}
  void onDisconnect(BLEServer*)override{connected.store(false);advertiseAgain.store(true);}
};
void startRole(){
  server=BLEDevice::createServer();server->setCallbacks(new ConnectionCallbacks());
  BLEService *service=server->createService(cfg::SERVICE);
  BLECharacteristic *input=service->createCharacteristic(cfg::RX,BLECharacteristic::PROPERTY_WRITE);input->setCallbacks(new WriteCallbacks());
  localTx=service->createCharacteristic(cfg::TX,BLECharacteristic::PROPERTY_NOTIFY);localTx->addDescriptor(new BLE2902());service->start();
  BLEAdvertising *advertising=BLEDevice::getAdvertising();advertising->addServiceUUID(cfg::SERVICE);advertising->setScanResponse(true);advertising->start();
  Serial.println("Role PERIPHERAL / receiver. Waiting for binary transfer.");
}
void serviceRole(){
  if(advertiseAgain.exchange(false)){portENTER_CRITICAL(&mux);rx.active=false;eventReady=false;portEXIT_CRITICAL(&mux);server->startAdvertising();}
  uint8_t response[14];bool got;uint64_t elapsed;
  portENTER_CRITICAL(&mux);got=eventReady;elapsed=eventElapsed;if(got){memcpy(response,event,14);eventReady=false;}portEXIT_CRITICAL(&mux);
  if(!got||!connected.load())return;
  localTx->setValue(response,sizeof response);localTx->notify();
  if(response[1]==1)Serial.println("Receiver ready; byte count and CRC initialised.");
  else{
    Serial.printf("RECEIVE %s bytes=%lu elapsed_ms=%llu crc=%08lx\n",response[1]==2?"PASS":"FAIL",(unsigned long)read32(response+6),(unsigned long long)(elapsed/1000),(unsigned long)read32(response+10));
    blueUntil=millis()+500;
  }
}
#endif
void setup(){
  pinMode(cfg::HEARTBEAT,OUTPUT);digitalWrite(cfg::HEARTBEAT,HIGH);pinMode(cfg::USER,INPUT_PULLUP);
  Serial.begin(115200);delay(200);Serial.printf("IPEM S3-AI BLE Data Transfer %s | DitroniX.net\n",cfg::VERSION);
  BLEDevice::init(IPEM_TRANSFER_CENTRAL?"IPEM Data Sender":"IPEM Data Receiver");BLEDevice::setMTU(247);startRole();
}
void loop(){indicators();serviceRole();delay(2);}
