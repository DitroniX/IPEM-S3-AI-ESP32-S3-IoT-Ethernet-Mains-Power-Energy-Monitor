/*
  DitroniX | IPEM S3-AI | DMX audio/lighting diagnostic examples | 0.1.1-dev.1
  Dave Williams / DitroniX | https://ditronix.net | SPDX-License-Identifier: MIT
  Uses the pinned MIT-licensed esp_dmx 4.1.0 library for UART/break/direction.
  Configuration is in dmx_config.h. USB Serial remains at115200 baud.

  Ordinary DMX is one-way control, not audio samples or file transport. The
  throughput fixture reserves eight slots for sequence/CRC; DMX itself does
  not add this CRC. No metering, external loads, Ethernet or microSD is used.
*/
#pragma once
#include <Arduino.h>
#include <esp_timer.h>
#include <esp32-hal-rgb-led.h>
#include <esp_dmx.h>
#include <driver/gpio.h>
#include "dmx_config.h"
#include "integrity.h"
namespace demo {
constexpr dmx_port_t PORT=DMX_NUM_1;
uint8_t data[DMX_PACKET_SIZE]{},previous[DMX_PACKET_SIZE]{};
bool ready=false,continuous=cfg::CONTROLLER&&cfg::APP_KIND==0,burst=false,haveSequence=false;
bool monitorRearm=true;
uint16_t slots=cfg::DEFAULT_SLOTS,lastSlots=0;
uint32_t frames=0,otherCodes=0,slotErrors=0,crcBad=0,patternBad=0,sequenceGaps=0,sequenceBackwards=0;
uint32_t firstSequence=0;
uint32_t sequence=0,lastSequence=0,remaining=0,sent=0,blueUntil=0,lastValidMs=0,lastViewMs=0;
/* Begin with a modest 20 Hz refresh. The throughput controller's period
 * command can shorten this for bounded measurements; verify receiver counts.
 */
uint32_t periodUs=50000;
uint64_t firstUs=0,lastUs=0,lastSendUs=0,burstStartUs=0;
uint8_t red=0,green=0,blue=0;
char command[96]{};uint8_t commandLength=0;bool overflow=false;
void indicators(){
  if(cfg::HEARTBEAT_STATUS)digitalWrite(cfg::HEARTBEAT,millis()%2000<80?LOW:HIGH);
  if(!cfg::RGB_STATUS)return;
  uint8_t r=0,g=0,b=0;
  if(!ready)r=cfg::RGB_LEVEL;
  else if(cfg::APP_KIND==0&&(cfg::CONTROLLER||lastValidMs&&uint32_t(millis()-lastValidMs)<1000)){
    r=uint16_t(red)*cfg::RGB_LEVEL/255;g=uint16_t(green)*cfg::RGB_LEVEL/255;b=uint16_t(blue)*cfg::RGB_LEVEL/255;
  }else if(burst||int32_t(blueUntil-millis())>0)b=cfg::RGB_LEVEL;
  else if(lastValidMs&&uint32_t(millis()-lastValidMs)<1000)g=cfg::RGB_LEVEL;
  else{r=cfg::RGB_LEVEL;g=cfg::RGB_LEVEL/2;}
  static uint32_t previousColour=UINT32_MAX;uint32_t colour=uint32_t(r)<<16|uint32_t(g)<<8|b;
  if(colour!=previousColour){neopixelWrite(cfg::RGB,r,g,b);previousColour=colour;}
}
void stats(){
  uint64_t elapsed=frames>1?lastUs-firstUs:0;
  double rate=elapsed?double(frames-1)*1000000.0/double(elapsed):0.0;
  Serial.printf("DMX_STATS role=%s baud=%lu slots=%u received_frames=%lu sent_frames=%lu other_start_codes=%lu slot_errors=%lu crc_bad=%lu pattern_bad=%lu sequence_gaps=%lu sequence_backwards=%lu span_us=%llu frames_per_second=%.3f slot_Bps=%.2f fixture_data_Bps=%.2f configured_break_us=%lu configured_mab_us=%lu first_sequence=%lu last_sequence=%lu\n",
    cfg::CONTROLLER?"controller":"receiver",(unsigned long)dmx_get_baud_rate(PORT),lastSlots,(unsigned long)frames,(unsigned long)sent,(unsigned long)otherCodes,(unsigned long)slotErrors,(unsigned long)crcBad,(unsigned long)patternBad,(unsigned long)sequenceGaps,(unsigned long)sequenceBackwards,
    (unsigned long long)elapsed,rate,rate*lastSlots,rate*(lastSlots>=8?lastSlots-8:0),(unsigned long)dmx_get_break_len(PORT),(unsigned long)dmx_get_mab_len(PORT),(unsigned long)firstSequence,(unsigned long)lastSequence);
}
/* A counted capture starts from a fresh packet boundary. Call only between
 * test bursts: an incomplete old packet is deliberately discarded here.
 * Clearing the application counters alone does not reset driver assembly.
 */
bool armReceiver(){
  if(cfg::CONTROLLER)return true;
  if(!dmx_driver_disable(PORT))return false;
  xTaskNotifyStateClear(nullptr);
  ulTaskNotifyValueClear(nullptr,UINT32_MAX);
  if(!dmx_driver_enable(PORT))return false;
  dmx_packet_t ignored{};
  dmx_receive_num(PORT,&ignored,slots+1,0);  // Seed the selected length, no waiting.
  monitorRearm=false;
  return true;
}
void resetStats(){
  if(burst){Serial.println("Stop the transmit burst before resetting counters.");return;}
  if(!armReceiver()){Serial.println("DMX_RESET receiver rearm failed");return;}
  firstSequence=lastSequence=0;
  frames=otherCodes=slotErrors=crcBad=patternBad=sequenceGaps=sequenceBackwards=0;
  sent=0;firstUs=lastUs=0;haveSequence=false;Serial.println("DMX_RESET done");
}
void buildPacket(){
  memset(data,0,sizeof data);
  if(cfg::APP_KIND==2){
    integrity::write32(data+1,++sequence);
    for(uint16_t i=5;i<=slots-4;++i)data[i]=uint8_t(sequence+uint32_t(i)*37u);
    integrity::write32(data+slots-3,integrity::crc32(data,slots-3));
  }else{if(slots>=1)data[1]=red;if(slots>=2)data[2]=green;if(slots>=3)data[3]=blue;}
}
void transmit(){
  if(!cfg::CONTROLLER||!(continuous||burst))return;
  uint64_t now=esp_timer_get_time();if(now-lastSendUs<periodUs)return;
  buildPacket();lastSendUs=esp_timer_get_time();
  size_t expected=slots+1;
  if(dmx_write(PORT,data,expected)!=expected||dmx_send_num(PORT,expected)!=expected||!dmx_wait_sent(PORT,pdMS_TO_TICKS(100))){
    ++slotErrors;continuous=false;burst=false;Serial.println("DMX_SEND stopped: driver write/send/wait did not complete.");return;
  }
  ++sent;blueUntil=millis()+25;
  if(burst&&!--remaining){
    burst=false;uint64_t elapsed=uint64_t(esp_timer_get_time())-burstStartUs;
    Serial.printf("DMX_SENT frames=%lu slots=%u elapsed_us=%llu break_us=%lu mab_us=%lu baud=%lu\n",(unsigned long)sent,slots,(unsigned long long)elapsed,(unsigned long)dmx_get_break_len(PORT),(unsigned long)dmx_get_mab_len(PORT),(unsigned long)dmx_get_baud_rate(PORT));
  }
}
void receive(){
  if(cfg::CONTROLLER)return;
  dmx_packet_t packet{};
  /* A fifty-millisecond wait covers a complete full-universe frame. No-data
   * timeout is normal when no controller is sending; it is not a board fault.
   * Monitor mode waits longer for the next break and lets the library retain
   * its learned short-packet length. Reapplying 513 on every call would undo
   * that adaptation. Use "slots 512" to relearn when a stream's length changes.
   */
  size_t n;
  if(cfg::APP_KIND==1){
    if(monitorRearm){monitorRearm=false;n=dmx_receive_num(PORT,&packet,slots+1,pdMS_TO_TICKS(100));}
    else n=dmx_receive(PORT,&packet,pdMS_TO_TICKS(100));
  }else n=dmx_receive_num(PORT,&packet,slots+1,pdMS_TO_TICKS(50));
  if(!n)return;
  bool shortMonitor=cfg::APP_KIND==1&&packet.err==DMX_ERR_NOT_ENOUGH_SLOTS;
  if((packet.err!=DMX_OK&&!shortMonitor)||n>sizeof data){++slotErrors;return;}
  if(dmx_read(PORT,data,n)!=n){++slotErrors;return;}
  if(data[0]!=0||packet.is_rdm){++otherCodes;return;}
  if(n<2){++slotErrors;return;}
  uint16_t channelCount=n-1;uint64_t now=esp_timer_get_time();
  if(!frames)firstUs=now;lastUs=now;++frames;lastSlots=channelCount;lastValidMs=millis();blueUntil=millis()+25;
  if(cfg::APP_KIND==2){
    if(n<9){++patternBad;return;}
    uint32_t seq=integrity::read32(data+1);
    if(integrity::read32(data+n-4)!=integrity::crc32(data,n-4))++crcBad;
    for(size_t i=5;i<n-4;++i)if(data[i]!=uint8_t(seq+uint32_t(i)*37u)){++patternBad;break;}
    if(!haveSequence)firstSequence=seq;
    if(haveSequence){if(seq>lastSequence+1)sequenceGaps+=seq-lastSequence-1;else if(seq!=lastSequence+1)++sequenceBackwards;}
    haveSequence=true;lastSequence=seq;
  }else if(cfg::APP_KIND==0&&channelCount>=3){red=data[1];green=data[2];blue=data[3];}
  else if(cfg::APP_KIND==1&&uint32_t(millis()-lastViewMs)>=1000){
    uint16_t changed=0;for(uint16_t i=1;i<=channelCount;++i)if(data[i]!=previous[i])++changed;
    memcpy(previous,data,n);lastViewMs=millis();
    Serial.printf("DMX_FRAME slots=%u start_code=0 changed_since_view=%u first_values=",channelCount,changed);
    for(uint16_t i=1;i<=min(uint16_t(8),channelCount);++i)Serial.printf("%s%u",i==1?"":",",data[i]);Serial.println();
  }
}
void commandLine(){
  unsigned a=0,b=0,c=0;unsigned long count=0;
  if(!strcmp(command,"version")){Serial.println(cfg::VERSION);return;}
  if(!strcmp(command,"stats")){stats();return;}
  if(!strcmp(command,"reset")){resetStats();return;}
  if(!strcmp(command,"stop")){continuous=burst=false;Serial.println("DMX_SEND stopped by user");return;}
  if(sscanf(command,"slots %u",&a)==1&&a>=(cfg::APP_KIND==1?1:3)&&a<=512&&(cfg::APP_KIND!=2||a>=24)){
    slots=a;monitorRearm=true;Serial.printf("DMX_CONFIG slots=%u\n",slots);return;
  }
  if(cfg::CONTROLLER&&cfg::APP_KIND==2&&sscanf(command,"period %lu",&count)==1&&count>=1204&&count<=1000000){periodUs=count;Serial.printf("DMX_CONFIG period_us=%lu\n",count);return;}
  if(cfg::CONTROLLER&&cfg::APP_KIND==0&&sscanf(command,"color %u %u %u",&a,&b,&c)==3&&a<=255&&b<=255&&c<=255){
    red=a;green=b;blue=c;continuous=true;Serial.printf("DMX_COLOR %u,%u,%u\n",a,b,c);return;
  }
  if(cfg::CONTROLLER&&cfg::APP_KIND==2&&sscanf(command,"run %lu %u",&count,&a)==2&&count>=1&&count<=100000&&a>=24&&a<=512){
    slots=a;remaining=count;sent=0;sequence=0;burst=true;burstStartUs=esp_timer_get_time();lastSendUs=0;
    Serial.printf("DMX_RUN frames=%lu slots=%u\n",count,a);return;
  }
  if(!cfg::CONTROLLER&&sscanf(command,"show %u %u",&a,&b)==2&&a>=1&&a<=lastSlots&&b>=1&&b<=32&&b<=lastSlots-a+1){
    Serial.printf("DMX_VIEW first=%u count=%u values=",a,b);for(unsigned i=a;i<a+b;++i)Serial.printf("%s%u",i==a?"":",",data[i]);Serial.println();return;
  }
  Serial.println("Commands: stats, reset, show <first> <count>; RGB app: slots <3-512>, color <R> <G> <B>; throughput: slots <24-512>, run <frames> <slots>, period <microseconds>, stop");
}
void readCommands(){
  while(Serial.available()){
    char c=char(Serial.read());if(c=='\r')continue;
    if(c=='\n'){if(!overflow){command[commandLength]=0;if(commandLength)commandLine();}commandLength=0;overflow=false;}
    else if(!overflow){if(commandLength<sizeof command-1)command[commandLength++]=c;else overflow=true;}
  }
}
void begin(){
  digitalWrite(cfg::ENABLE,LOW);pinMode(cfg::ENABLE,OUTPUT);pinMode(cfg::HEARTBEAT,OUTPUT);digitalWrite(cfg::HEARTBEAT,HIGH);pinMode(cfg::USER,INPUT_PULLUP);
  Serial.begin(115200);delay(200);Serial.printf("IPEM S3-AI %s %s | DitroniX.net\n",cfg::TITLE,cfg::VERSION);
  if(integrity::crc32((const uint8_t*)"123456789",9)!=0xCBF43926u){Serial.println("CRC32 self-test failed; driver not started.");return;}
  /* Clear the optional RGB once before starting the communications driver.
   * With RGB_STATUS false there are no RGB updates during packet transfer.
   */
  neopixelWrite(cfg::RGB,0,0,0);
  dmx_config_t config=DMX_CONFIG_DEFAULT;config.software_version_label=cfg::VERSION;config.queue_size_max=0;
  dmx_personality_t personalities[]={{3,"IPEM RGB diagnostic"}};
  ready=dmx_driver_install(PORT,&config,personalities,1)&&dmx_set_pin(PORT,cfg::TX,cfg::RX,cfg::ENABLE);
  if(!ready){digitalWrite(cfg::ENABLE,LOW);Serial.println("DMX driver/pin setup did not complete; no sending.");return;}
  /* DE and /RE share the direction pin. During transmit, RO is high-impedance.
   * Hold the MCU's logic RX input at UART idle HIGH so it cannot float and
   * produce false receive/Break events inside the DMX driver's TX state.
   * Change pull settings only: pinMode() could alter the UART pin routing.
   * This is NOT A/B bus bias and does not replace the 120-ohm termination.
   */
  if(gpio_pulldown_dis(gpio_num_t(cfg::RX))!=ESP_OK||gpio_pullup_en(gpio_num_t(cfg::RX))!=ESP_OK){
    dmx_driver_disable(PORT);ready=false;Serial.println("DMX RX idle configuration failed; sending disabled.");return;
  }
  dmx_set_break_len(PORT,176);dmx_set_mab_len(PORT,12);
  Serial.printf("DMX_READY role=%s slots=%u baud=%lu framing=8N2 break_us=%lu mab_us=%lu\n",cfg::CONTROLLER?"controller":"receiver",slots,(unsigned long)dmx_get_baud_rate(PORT),(unsigned long)dmx_get_break_len(PORT),(unsigned long)dmx_get_mab_len(PORT));
}
void service(){
  indicators();readCommands();if(!ready){delay(10);return;}
  if(cfg::CONTROLLER)transmit();else receive();
  static bool raw=true,stable=true;static uint32_t changed=0;static unsigned colour=0;
  bool value=digitalRead(cfg::USER);if(value!=raw){raw=value;changed=millis();}
  if(value!=stable&&uint32_t(millis()-changed)>=40){stable=value;if(!stable&&cfg::CONTROLLER&&cfg::APP_KIND==0){
    colour=(colour+1)%4;red=colour==1?255:0;green=colour==2?255:0;blue=colour==3?255:0;continuous=true;
  }}
  delayMicroseconds(20);yield();
}
}
