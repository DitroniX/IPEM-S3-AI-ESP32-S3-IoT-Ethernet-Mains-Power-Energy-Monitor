/*
  DitroniX | IPEM S3-AI | shared diagnostic RS485 application | 0.1.0-dev.1
  Dave Williams / DitroniX | https://ditronix.net | SPDX-License-Identifier: MIT
  Identical reviewed core is included in each standalone example folder.
  User configuration is in rs485_config.h; wire fields are in wire_format.h.
*/
#pragma once
#include <Arduino.h>
#include <atomic>
#include <esp_timer.h>
#include <esp32-hal-rgb-led.h>
#include <driver/uart.h>
#include <soc/uart_struct.h>
#include "rs485_config.h"
#include "wire_format.h"
namespace demo {
uint8_t encodedRx[wire::MAX_ENCODED],rawRx[wire::MAX_RAW],rawTx[wire::MAX_RAW],encodedTx[wire::MAX_ENCODED];
size_t encodedLength=0;bool discard=false,selfTestOk=false,paused=false,debug=false;
uint32_t baud=cfg::DEFAULT_BAUD,sequence=0,rxFrames=0,crcErrors=0,formatErrors=0,txBytes=0,rxBytes=0;
std::atomic<uint32_t> uartErrors{0},uartFraming{0},uartOverflow{0};
uint32_t lastValid=0,lastAuto=0,blueUntil=0;
uint8_t userRed=0,userGreen=0,userBlue=0;
bool userColour=false;
struct Pending{bool active=false;uint8_t type=0,destination=0;uint32_t seq=0;uint16_t size=0;uint64_t started=0,timeout=0;}pending;
struct Performance{bool active=false;uint32_t requested=0,sent=0,good=0,timeouts=0,rejected=0;uint16_t size=0;uint64_t started=0,rttTotal=0;uint32_t rttMin=UINT32_MAX,rttMax=0,crcBase=0,formatBase=0,uartBase=0;}perf;
bool scanning=false;uint16_t scanAddress=1,scanEnd=16;uint32_t scanFound=0;
char command[96]{};uint8_t commandLength=0;bool commandOverflow=false;
void dump(const char *label,const uint8_t *bytes,size_t n){
  Serial.printf("%s length=%u ",label,unsigned(n));
  for(size_t i=0;i<n&&i<64;++i)Serial.printf("%02X ",bytes[i]);
  if(n>64)Serial.print("...");Serial.println();
}

/* GPIO45 controls both driver enable and receive policy on this board:
 * LOW = driver disabled / receive, HIGH = transmit. Keep receive as the idle
 * state. flush(true) waits for the final stop bit, without clearing RX data.
 */
bool sendFrame(uint8_t type,uint8_t destination,uint32_t seq,const uint8_t *payload,uint16_t n){
  if(!selfTestOk||n>wire::MAX_PAYLOAD)return false;
  rawTx[0]=wire::VERSION;rawTx[1]=type;rawTx[2]=cfg::LOCAL_ADDRESS;rawTx[3]=destination;
  wire::write32(rawTx+4,seq);wire::write16(rawTx+8,n);
  if(n)memcpy(rawTx+wire::HEADER,payload,n);
  size_t rawLength=wire::HEADER+n;wire::write32(rawTx+rawLength,wire::crc32(rawTx,rawLength));rawLength+=4;
  size_t encoded=wire::encode(rawTx,rawLength,encodedTx,sizeof encodedTx-1);if(!encoded)return false;
  encodedTx[encoded++]=0;
  if(debug)dump("TX_BYTES",encodedTx,encoded);
  digitalWrite(cfg::ENABLE,HIGH);delayMicroseconds(cfg::ENABLE_SETTLE_US);
  size_t written=Serial1.write(encodedTx,encoded);Serial1.flush(true);digitalWrite(cfg::ENABLE,LOW);
  txBytes+=written;return written==encoded;
}
uint8_t dataPattern(uint32_t seq,uint16_t index){return uint8_t(seq+uint32_t(index)*37u);}
void request(uint8_t type,uint8_t destination,const uint8_t *payload,uint16_t n){
  if(pending.active)return;
  if(++sequence==0)++sequence;
  pending.active=true;pending.type=type;pending.destination=destination;pending.seq=sequence;pending.size=n;
  pending.started=esp_timer_get_time();
  /* Include request/possible echo wire time, so a large frame at 9600 baud
   * is not mistaken for a timeout. The extra margin covers task turnaround.
   */
  pending.timeout=uint64_t(2*(n+24))*10u*1000000u/baud+uint64_t(cfg::REPLY_MARGIN_MS)*1000u;
  if(!sendFrame(type,destination,sequence,payload,n))pending.active=false;
}
void printPerformance(){
  uint64_t elapsed=uint64_t(esp_timer_get_time())-perf.started;
  Serial.printf("RS485_RUN baud=%lu actual_baud=%lu payload=%u requested=%lu good=%lu timeouts=%lu rejected=%lu crc_errors=%lu format_errors=%lu uart_errors=%lu elapsed_us=%llu payload_Bps=%.2f rtt_min_us=%lu rtt_max_us=%lu rtt_mean_us=%.2f\n",
    (unsigned long)baud,(unsigned long)Serial1.baudRate(),perf.size,(unsigned long)perf.requested,(unsigned long)perf.good,(unsigned long)perf.timeouts,(unsigned long)perf.rejected,
    (unsigned long)(crcErrors-perf.crcBase),(unsigned long)(formatErrors-perf.formatBase),(unsigned long)(uartErrors.load()-perf.uartBase),
    (unsigned long long)elapsed,elapsed?double(perf.good)*perf.size*1000000.0/double(elapsed):0.0,
    (unsigned long)(perf.good?perf.rttMin:0),(unsigned long)perf.rttMax,perf.good?double(perf.rttTotal)/perf.good:0.0);
  perf.active=false;
}
void onResponse(uint8_t type,uint8_t source,uint32_t seq,const uint8_t *payload,uint16_t n){
  if(!pending.active||source!=pending.destination||seq!=pending.seq||type!=(pending.type|wire::RESPONSE))return;
  uint32_t rtt=uint32_t(uint64_t(esp_timer_get_time())-pending.started);
  bool good=true;
  if(pending.type==wire::PING){
    good=n==pending.size;
    for(uint16_t i=0;good&&i<n;++i)good=payload[i]==dataPattern(seq,i);
    Serial.printf("PONG source=%u sequence=%lu payload=%u integrity=%s rtt_us=%lu\n",source,(unsigned long)seq,n,good?"PASS":"FAIL",(unsigned long)rtt);
  }else if(pending.type==wire::DISCOVER){
    ++scanFound;Serial.printf("FOUND address=%u rtt_us=%lu info=",source,(unsigned long)rtt);
    for(uint16_t i=0;i<n&&i<80;++i)Serial.write(payload[i]>=32&&payload[i]<127?payload[i]:'?');Serial.println();
  }else if(pending.type==wire::SET_RGB){
    good=n==3;Serial.printf("CONTROL source=%u acknowledged=%s\n",source,good?"yes":"no");
  }else if(pending.type==wire::DATA){
    good=n==1&&payload[0]==0;
  }
  if(perf.active){
    if(good){++perf.good;perf.rttTotal+=rtt;perf.rttMin=min(perf.rttMin,rtt);perf.rttMax=max(perf.rttMax,rtt);}
    else ++perf.rejected;
  }
  pending.active=false;lastValid=millis();blueUntil=millis()+60;
}
void processFrame(size_t n){
  if(n<wire::HEADER+4||rawRx[0]!=wire::VERSION){++formatErrors;return;}
  uint16_t length=wire::read16(rawRx+8);
  if(length>wire::MAX_PAYLOAD||size_t(length)+wire::HEADER+4!=n){++formatErrors;return;}
  if(wire::read32(rawRx+n-4)!=wire::crc32(rawRx,n-4)){++crcErrors;return;}
  ++rxFrames;if(rawRx[3]!=cfg::LOCAL_ADDRESS)return;
  uint8_t type=rawRx[1],source=rawRx[2];uint32_t seq=wire::read32(rawRx+4);uint8_t *payload=rawRx+wire::HEADER;
  lastValid=millis();
  if(cfg::HOST){onResponse(type,source,seq,payload,length);return;}
  if(type&wire::RESPONSE)return;
  /* Only one host transmits at a time in this exercise. The node leaves a
   * small guard interval for the host to release its half-duplex driver.
   */
  delayMicroseconds(cfg::TURNAROUND_US);
  if(type==wire::PING)sendFrame(type|wire::RESPONSE,source,seq,payload,length);
  else if(type==wire::DISCOVER){
    char text[80];snprintf(text,sizeof text,"%s | %s | %s",cfg::NODE_NAME,cfg::TITLE,cfg::VERSION);
    sendFrame(type|wire::RESPONSE,source,seq,(const uint8_t*)text,strlen(text));
  }else if(type==wire::SET_RGB&&length==3){
    userColour=true;
    userRed=uint16_t(payload[0])*cfg::RGB_LEVEL/255;userGreen=uint16_t(payload[1])*cfg::RGB_LEVEL/255;userBlue=uint16_t(payload[2])*cfg::RGB_LEVEL/255;
    sendFrame(type|wire::RESPONSE,source,seq,payload,3);
    Serial.printf("RGB requested=%u,%u,%u limited_level=%u\n",payload[0],payload[1],payload[2],cfg::RGB_LEVEL);
  }else if(type==wire::DATA){
    uint8_t result=0;for(uint16_t i=0;i<length;++i)if(payload[i]!=dataPattern(seq,i)){result=1;break;}
    sendFrame(type|wire::RESPONSE,source,seq,&result,1);
  }
  blueUntil=millis()+30;
}
void readBus(){
  unsigned work=0;
  while(Serial1.available()&&work++<8192){
    uint8_t byte=uint8_t(Serial1.read());++rxBytes;
    if(!byte){
      if(!discard&&encodedLength){
        if(debug)dump("RX_BYTES",encodedRx,encodedLength);
        size_t n=wire::decode(encodedRx,encodedLength,rawRx,sizeof rawRx);
        if(n)processFrame(n);else ++formatErrors;
      }
      encodedLength=0;discard=false;
    }else if(!discard){
      if(encodedLength<sizeof encodedRx)encodedRx[encodedLength++]=byte;
      else{discard=true;++formatErrors;}
    }
  }
}
void configureBaud(uint32_t value){
  digitalWrite(cfg::ENABLE,LOW);pending.active=false;perf.active=false;scanning=false;
  encodedLength=0;discard=false;Serial1.updateBaudRate(value);while(Serial1.available())Serial1.read();baud=value;lastAuto=millis();
  Serial.printf("BAUD requested=%lu actual=%lu framing=8N1\n",(unsigned long)baud,(unsigned long)Serial1.baudRate());
}
void status(){
  Serial.printf("RS485_STATUS role=%s address=%u selftest=%s baud=%lu actual_baud=%lu rx_frames=%lu crc_errors=%lu format_errors=%lu uart_errors=%lu framing_errors=%lu overflow_errors=%lu tx_wire_bytes=%lu rx_wire_bytes=%lu partial_bytes=%u\n",
    cfg::HOST?"host":"node",cfg::LOCAL_ADDRESS,selfTestOk?"PASS":"FAIL",(unsigned long)baud,(unsigned long)Serial1.baudRate(),(unsigned long)rxFrames,(unsigned long)crcErrors,(unsigned long)formatErrors,
    (unsigned long)uartErrors.load(),(unsigned long)uartFraming.load(),(unsigned long)uartOverflow.load(),(unsigned long)txBytes,(unsigned long)rxBytes,unsigned(encodedLength));
  if(debug&&encodedLength)dump("RX_PARTIAL",encodedRx,encodedLength);
  if(debug)Serial.printf("UART_CONFIG data_bits_code=%u stop_bits_code=%u parity_enabled=%u tx_invert=%u rx_invert=%u loopback=%u rx_idle=%d\n",
    unsigned(UART1.conf0.bit_num),unsigned(UART1.conf0.stop_bit_num),unsigned(UART1.conf0.parity_en),unsigned(UART1.conf0.txd_inv),unsigned(UART1.conf0.rxd_inv),unsigned(UART1.conf0.loopback),digitalRead(cfg::RX));
}
void commandLine(){
  unsigned long number=0;unsigned size=0,r=0,g=0,b=0;
  if(!strcmp(command,"status")){status();return;}
  if(!strcmp(command,"version")){Serial.println(cfg::VERSION);return;}
  if(sscanf(command,"debug %lu",&number)==1){debug=number!=0;Serial.printf("DEBUG %s (small frames only; disable for throughput)\n",debug?"on":"off");return;}
  if(sscanf(command,"loopback %lu",&number)==1){
    pending.active=false;encodedLength=0;discard=false;
    esp_err_t result=uart_set_loop_back(UART_NUM_1,number!=0);
    Serial.printf("UART_LOOPBACK enabled=%u result=%d (internal UART only)\n",number!=0,int(result));return;
  }
  if(!strcmp(command,"testtx")){
    uint8_t payload[16];for(unsigned i=0;i<sizeof payload;++i)payload[i]=uint8_t(i*17u);
    bool ok=sendFrame(0x70,cfg::HOST?cfg::PEER_ADDRESS:1,++sequence,payload,sizeof payload);
    Serial.printf("TEST_TX %s no reply expected\n",ok?"sent":"failed");return;
  }
  if(!strcmp(command,"pause")||!strcmp(command,"halt")){paused=true;pending.active=false;perf.active=false;scanning=false;Serial.println("Host sending paused; receiver remains active.");return;}
  if(!strcmp(command,"resume")){paused=false;lastAuto=millis()-2000;return;}
  if(sscanf(command,"baud %lu",&number)==1){if(number>=1200&&number<=5000000)configureBaud(number);else Serial.println("Choose a baud rate from 1200 to the SDK limit of 5000000.");return;}
  if(!cfg::HOST){Serial.println("Node commands: status, version, baud <rate>");return;}
  if(cfg::APP_KIND==0&&(!strcmp(command,"ping"))&&!pending.active){
    uint8_t payload[16];uint32_t next=sequence+1;if(!next)next=1;for(uint16_t i=0;i<sizeof payload;++i)payload[i]=dataPattern(next,i);
    request(wire::PING,cfg::PEER_ADDRESS,payload,sizeof payload);return;
  }
  if(cfg::APP_KIND==0&&sscanf(command,"led %u %u %u",&r,&g,&b)==3&&r<=255&&g<=255&&b<=255&&!pending.active){
    uint8_t payload[]={uint8_t(r),uint8_t(g),uint8_t(b)};request(wire::SET_RGB,cfg::PEER_ADDRESS,payload,3);return;
  }
  if(cfg::APP_KIND==1&&sscanf(command,"scan %lu %u",&number,&size)==2&&number>=1&&size<=247&&number<=size&&!pending.active){
    scanAddress=number;scanEnd=size;scanFound=0;scanning=true;return;
  }
  if(cfg::APP_KIND==2&&sscanf(command,"run %lu %u",&number,&size)==2&&number>=1&&number<=100000&&size>=1&&size<=wire::MAX_PAYLOAD&&!pending.active){
    perf=Performance();perf.active=true;perf.requested=number;perf.size=size;perf.started=esp_timer_get_time();perf.crcBase=crcErrors;perf.formatBase=formatErrors;perf.uartBase=uartErrors.load();return;
  }
  Serial.println(cfg::APP_KIND==0?"Host: ping, led <R> <G> <B>, pause/resume, baud <rate>, status":cfg::APP_KIND==1?"Host: scan <first> <last>, halt, baud <rate>, status":"Host: run <frames> <payload-bytes>, halt, baud <rate>, status");
}
void readCommands(){
  while(Serial.available()){
    char c=char(Serial.read());if(c=='\r')continue;
    if(c=='\n'){
      if(!commandOverflow){command[commandLength]=0;if(commandLength)commandLine();}
      commandLength=0;commandOverflow=false;
    }else if(!commandOverflow){if(commandLength<sizeof command-1)command[commandLength++]=c;else commandOverflow=true;}
  }
}
void indicators(){
  digitalWrite(cfg::HEARTBEAT,millis()%2000<80?LOW:HIGH);
  uint8_t r=userRed,g=userGreen,b=userBlue;
  if(!userColour){
    if(!selfTestOk)r=cfg::RGB_LEVEL;
    else if(int32_t(blueUntil-millis())>0)b=cfg::RGB_LEVEL;
    else if(lastValid&&uint32_t(millis()-lastValid)<5000)g=cfg::RGB_LEVEL;
    else{r=cfg::RGB_LEVEL;g=cfg::RGB_LEVEL/2;}
  }
  static uint32_t previous=UINT32_MAX;uint32_t colour=uint32_t(r)<<16|uint32_t(g)<<8|b;
  if(colour!=previous){neopixelWrite(cfg::RGB,r,g,b);previous=colour;}
}
void begin(){
  digitalWrite(cfg::ENABLE,LOW);pinMode(cfg::ENABLE,OUTPUT);pinMode(cfg::HEARTBEAT,OUTPUT);digitalWrite(cfg::HEARTBEAT,HIGH);pinMode(cfg::USER,INPUT_PULLUP);
  Serial.begin(115200);delay(200);Serial.printf("IPEM S3-AI %s %s | DitroniX.net\n",cfg::TITLE,cfg::VERSION);
  selfTestOk=wire::selfTest();Serial.println(selfTestOk?"SELFTEST PASS CRC32 and framing vectors":"SELFTEST FAIL - bus transmit disabled");
  Serial1.setRxBufferSize(8192);Serial1.begin(baud,SERIAL_8N1,cfg::RX,cfg::TX);Serial1.setRxFIFOFull(64);Serial1.setRxTimeout(1);
  Serial1.onReceiveError([](hardwareSerial_error_t error){
    if(error==UART_NO_ERROR)return;++uartErrors;
    if(error==UART_FRAME_ERROR||error==UART_PARITY_ERROR)++uartFraming;
    if(error==UART_FIFO_OVF_ERROR||error==UART_BUFFER_FULL_ERROR)++uartOverflow;
  });
  if(cfg::HOST&&cfg::APP_KIND==1){scanning=true;scanAddress=1;scanEnd=16;}
  status();
}
void service(){
  indicators();readCommands();readBus();
  if(!cfg::HOST||!selfTestOk){delay(1);return;}
  if(pending.active&&uint64_t(esp_timer_get_time())-pending.started>pending.timeout){
    if(perf.active)++perf.timeouts;
    if(pending.type!=wire::DISCOVER)Serial.printf("TIMEOUT address=%u sequence=%lu\n",pending.destination,(unsigned long)pending.seq);
    pending.active=false;
  }
  if(!pending.active){
    if(perf.active){
      if(perf.sent>=perf.requested)printPerformance();
      else{
        uint8_t payload[wire::MAX_PAYLOAD];uint32_t next=sequence+1;if(!next)next=1;
        for(uint16_t i=0;i<perf.size;++i)payload[i]=dataPattern(next,i);
        ++perf.sent;request(wire::DATA,cfg::PEER_ADDRESS,payload,perf.size);
      }
    }else if(scanning){
      while(scanAddress==cfg::LOCAL_ADDRESS&&scanAddress<=scanEnd)++scanAddress;
      if(scanAddress>scanEnd){scanning=false;Serial.printf("SCAN_DONE found=%lu\n",(unsigned long)scanFound);}
      else request(wire::DISCOVER,uint8_t(scanAddress++),nullptr,0);
    }else if(cfg::APP_KIND==0&&!paused&&uint32_t(millis()-lastAuto)>=2000){
      lastAuto=millis();strcpy(command,"ping");commandLine();
    }
  }
  /* USER on the host toggles a DIM onboard-RGB command on its peer. It does
   * not switch relays, mains or external equipment. Do not hold USER at reset.
   */
  static bool raw=true,stable=true,toggle=false;static uint32_t changed=0;
  bool value=digitalRead(cfg::USER);if(value!=raw){raw=value;changed=millis();}
  if(value!=stable&&uint32_t(millis()-changed)>=40){stable=value;if(!stable&&cfg::APP_KIND==0&&!pending.active){toggle=!toggle;strcpy(command,toggle?"led 0 255 0":"led 0 0 0");commandLine();}}
  delay(1);
}
}
