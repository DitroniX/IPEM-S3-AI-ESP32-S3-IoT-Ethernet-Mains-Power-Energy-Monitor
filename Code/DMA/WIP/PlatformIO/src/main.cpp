/*
 * Dave Williams, DitroniX 2019-2026 (ditronix.net)
 * IPEM S3-AI | ESP32-S3 | ATM90E36A | SPI / DMA waveform examples
 * Example suite version: 0.1.0-wip.1
 * Development example: verify hardware, timing and calibration before use.
 * Website: https://ditronix.net
 * Project: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor
 * DMA source: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Code/DMA
 * DMA basics: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode
 * Examples: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples
 * Home Assistant / ESPHome: https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI
 * Repository licence and notices apply; supplied AS IS.
 */
#include <Arduino.h>
#include <initializer_list>
#include <SPI.h>
#include <Ethernet.h>
#include <EthernetUdp.h>
#include <esp_system.h>
#include "atm_core.h"
using namespace ipem;
/*
 * Choose the matching PlatformIO environment; default 1 is a conservative
 * fixed-passive policy if this file is compiled outside that project. Never infer
 * the physical JP9 position from the build flag alone.
 */
#ifndef MODE_POLICY
#define MODE_POLICY 1
#endif
/*
 * Application state: ready means the host initialised, armed is the operator
 * acknowledgement, and net means Ethernet/UDP setup succeeded. They are distinct.
 */
Meter atm;
bool ready=false,armed=false,net=false;
EthernetUDP udp; IPAddress dest;
/*
 * USER SETTINGS: destination port and maximum payload bytes per UDP packet.
 * Keep PAYLOAD consistent with the PC validator and below the network MTU.
 */
constexpr uint16_t PORT=5000;
constexpr size_t PAYLOAD=1200;
/*
 * IPD1 wire header is exactly 32 bytes. ESP integers are sent little-endian;
 * PC receive.py uses the matching struct layout. width is bytes/input, first is
 * the first accepted-frame ordinal, us is ESP uptime in microseconds, kind 0 is
 * ATM data and kind 1 is synthetic Ethernet-test payload. See protocol notes.
 */
struct __attribute__((packed)) Header {
  char magic[4];uint8_t version,kind,mask,width;uint16_t frames,bytes;
  uint32_t session,seq,first;uint64_t us;
};
static_assert(sizeof(Header)==32,"wire header mismatch");
struct Packet{Header h;uint8_t data[PAYLOAD];};
/*
 * A bounded queue separates time-critical capture from slower W5500 sends.
 * Queue overflow is counted, never hidden; it means the PC stream is incomplete.
 */
QueueHandle_t packets=nullptr;SemaphoreHandle_t finished=nullptr;
TaskHandle_t sender=nullptr;
uint32_t sent=0,sendErrors=0,dropped=0,session=0,seq=0;
Packet batch{};
/*
 * Runs on core 0, copying queued packets to UDP. kind 255 is an internal stop
 * sentinel, not a transmitted packet. Completion wakes endStream for cleanup.
 */
void sendWorker(void*){
  Packet p;
  while(xQueueReceive(packets,&p,portMAX_DELAY)==pdTRUE){
    if(p.h.kind==255)break;
    bool ok=udp.beginPacket(dest,PORT)==1;
    if(ok){size_t w=udp.write(reinterpret_cast<const uint8_t*>(&p),sizeof(Header)+p.h.bytes);
      bool end=udp.endPacket()==1;ok=w==sizeof(Header)+p.h.bytes&&end;}
    if(ok)sent+=p.h.bytes;else sendErrors++;
  }
  xSemaphoreGive(finished);vTaskDelete(nullptr);
}
/*
 * Allocate a new session ID, queue and sender task for one capture/test.
 * A new random session keeps separate runs distinct at the PC receiver.
 */
bool startStream(){
  if(!net)return false;
  session=esp_random();seq=sent=sendErrors=dropped=0;batch={};
  packets=xQueueCreate(24,sizeof(Packet));finished=xSemaphoreCreateBinary();
  if(!packets||!finished||xTaskCreatePinnedToCore(sendWorker,"udp_tx",6144,nullptr,2,&sender,0)!=pdPASS){
    if(packets)vQueueDelete(packets);if(finished)vSemaphoreDelete(finished);packets=nullptr;return false;}
  return true;
}
/*
 * Nonblocking producer: count a queue drop instead of delaying DMA reception.
 * Sequence is assigned before enqueue so a dropped packet leaves an observable gap.
 */
void enqueue(Packet &p){
  p.h.seq=seq++;
  if(xQueueSend(packets,&p,0)!=pdTRUE)dropped++;
}
// Send a partially filled batch at the capture end; never send an empty batch.
void flush(){
  if(batch.h.bytes){enqueue(batch);batch={};}
}
/*
 * Drain all queued sends after capture, then stop the worker. Reset on a stuck
 * worker rather than deleting queue storage while that worker might still use it.
 */
void endStream(){
  flush();Packet stop{};stop.h.kind=255;
  if(xQueueSend(packets,&stop,pdMS_TO_TICKS(10000))!=pdTRUE||
     xSemaphoreTake(finished,pdMS_TO_TICKS(15000))!=pdTRUE){
    Serial.println("UDP sender stalled; resetting (DMA already stopped or fixed passive).");delay(150);ESP.restart();}
  vQueueDelete(packets);vSemaphoreDelete(finished);packets=nullptr;
}
/*
 * Fill common packet metadata. Per-packet frame/byte counts are added by the
 * producer; the protocol carries raw ADC samples without engineering-unit gains.
 */
void header(Packet &p,uint8_t kind,uint8_t mask,uint8_t width,uint32_t first){
  memcpy(p.h.magic,"IPD1",4);p.h.version=1;p.h.kind=kind;
  p.h.mask=mask;p.h.width=width;p.h.session=session;p.h.first=first;
  p.h.us=esp_timer_get_time();
}
struct CaptureContext{uint8_t mask,width;};
/*
 * Bounded 0.2-second sample preview, emitted over serial only after DMA stops.
 * USER PREVIEW LENGTH: 1600 frames is nominally 0.2 s at 8 kHz. The fixed
 * 1600 x 32 buffer costs 51,200 bytes; increasing it needs a RAM/timing review.
 */
constexpr uint32_t WAVE_FRAMES=1600;
uint8_t waveData[WAVE_FRAMES][32];uint32_t waveCount=0;
/*
 * Fast callback copies only the bounded preview. Serial output is deliberately
 * deferred until the receive loop has stopped and normal SPI has been restored.
 */
void saveWave(const uint8_t *p,size_t len,uint32_t ordinal,void*){
  if(ordinal<WAVE_FRAMES){memcpy(waveData[ordinal],p,len);waveCount=ordinal+1;}
}

/*
 * Pack only complete frames into each datagram. Never split an ADC group across
 * packets; the PC can then validate payload size from mask, width and frame count.
 */
void onFrame(const uint8_t*p,size_t len,uint32_t ordinal,void*arg){
  auto &c=*static_cast<CaptureContext*>(arg);
  if(batch.h.bytes+len>PAYLOAD)flush();
  if(!batch.h.bytes)header(batch,0,c.mask,c.width,ordinal);
  memcpy(batch.data+batch.h.bytes,p,len);batch.h.bytes+=len;batch.h.frames++;
}
/*
 * Set the PC IPv4 destination, reset W5500 and request a DHCP address.
 * This command does not validate physical Ethernet throughput; eth tests that
 * separately with synthetic bytes. W5500 pins below belong to this board revision.
 */
void network(const char* ip){
  if(!dest.fromString(ip)){Serial.println("Invalid IPv4");return;}
  // Arduino global SPI = FSPI/SPI2 on ESP32-S3; meter owns SPI3.
  pinMode(15,OUTPUT);digitalWrite(15,LOW);delay(20);digitalWrite(15,HIGH);delay(150);
  SPI.begin(12,13,11,10);Ethernet.init(10);
  /*
   * Derive a locally administered MAC from the ESP identity for this example.
   * For deployment, ensure the resulting address is unique on your own network.
   */
  uint8_t mac[]={2,0x44,0x58,0,0,0};uint64_t ef=ESP.getEfuseMac();
  mac[3]=ef>>16;mac[4]=ef>>8;mac[5]=ef;
  if(!Ethernet.begin(mac,10000,4000)){Serial.println("DHCP failed; check LAN and PoE.");net=false;return;}
  net=udp.begin(PORT)!=0;
  Serial.print("Board IP: ");Serial.println(Ethernet.localIP());Serial.print("Destination: ");Serial.println(dest);
}
/*
 * Read nominal meter RMS/frequency registers while SPI is available.
 * Printed V/A/Hz are not an accuracy claim until the sensing chain is calibrated.
 */
void regs(){
  float v[3],i[3],n,f;
  if(!atm.readings(v,i,n,f)){Serial.println("Invalid register values; check PM0/PM1, JP9 and SPI.");return;}
  Serial.printf("RMS (uncalibrated until verified): V1 %.2f V2 %.2f V3 %.2f | I1 %.3f I2 %.3f I3 %.3f I4 %.3f A | %.2f Hz\n",v[0],v[1],v[2],i[0],i[1],i[2],n,f);
}
/*
 * Prove register communication at several requested SPI clocks. For each
 * setting, compare DMACtrl with LastSPIData echoes over 200 read pairs, then
 * return to the conservative 50 kHz register clock. Rates include call overhead.
 */
void benchmark(){
  for(int hz:{50000,100000,200000,400000,600000,800000,1000000}){
    if(!atm.speed(hz)){Serial.printf("SPI,%d,0,0,0,0,FAIL\n",hz);continue;}
    const unsigned N=200;unsigned bad=0;uint16_t a,b;auto t=esp_timer_get_time();
    for(unsigned i=0;i<N;i++){
      // DMACtrl stable, LastSPIData echoes the preceding read.
      if(!atm.read(0x0e,a)||!atm.read(0x0f,b)||a!=b||a==0xffff)bad++;
    }
    double s=(esp_timer_get_time()-t)/1e6;
    Serial.printf("SPI,%d,%u,%u,%.3f,%.3f,%s\n",hz,N*2,bad,(N*2)/s,(N*2*32)/s/1000,bad?"FAIL":"PASS");
  }
  atm.speed(50000);
}
/*
 * Stable comma-separated diagnostic format consumed by PC tools. Keep column
 * order in sync with help(), graphs.py and the serial validators if you extend it.
 */
void report(const char* name,int div,int w,uint8_t mask,const Stats &s,bool streaming){
  Serial.printf("DMA,%s,%d,%lu,%d,%u,%u,%u,%u,%u,%.3f,%.3f,%u,%u,%u,%u,%d,%d\n",name,div,(unsigned long)sclk(div),w*8,mask,s.frames,s.expected,s.shorts,s.pad_errors,s.fps(),s.kbps(),s.bytes,sent,dropped,sendErrors,s.ok,s.restored);
  for(int n=0;n<s.previewCount;n++){
    Serial.printf("RAW_FRAME,%d,",n);
    for(int j=0;j<s.previewLen;j++)Serial.printf("%02X",s.preview[n][j]);
    Serial.println();
  }
  for(int c=0;c<7;c++)if(mask&CH[c])Serial.printf("RAW_RMS,%s,%.3f counts\n",NAMES[c],s.rms(c));
  if(streaming){
    char summary[280];int n=snprintf(summary,sizeof summary,"STAT,%lu,%s,%d,%lu,%u,%u,%u,%u,%u,%u,%u,%llu",
      (unsigned long)session,name,div,(unsigned long)sclk(div),s.frames,s.expected,s.shorts,s.pad_errors,s.bytes,sent,dropped,(unsigned long long)s.elapsed_us);
    if(n>0&&n<int(sizeof summary)&&udp.beginPacket(dest,PORT)){udp.write((uint8_t*)summary,n);udp.endPacket();}
  }
}
/*
 * Command wrapper: translate profile/units, check limits, optionally stream,
 * call the shared bus-handover driver, then report and export any serial preview.
 * sec is seconds; use24 forces packed slots; stream enables UDP, not serial.
 */
bool capture(const char* profile,int div,int sec,bool stream,bool use24=false,bool serialWave=false){
  if(!ready||sec<1||sec>120){Serial.println("Not ready or duration must be 1..120 s");return false;}
  uint8_t mask=0;int w=4;
  if(MODE_POLICY==1){mask=0x3f;w=3;div=4;profile="passive-default";}
  else for(auto p:PROFILES)if(!strcmp(p.name,profile))mask=p.mask;
  /*
   * All seven inputs require packed 24-bit slots in this example. Three 32-bit
   * pairs fit the ATM wire budget but fail the measured ESP rearm-margin guard.
   */
  if(mask==0x7f||use24)w=3;
  if(!mask||!fits(mask,w,div)){Serial.println("Channel/width/divider combination does not fit 125us frame at rated clock.");return false;}
  if(!receiverFits(mask,w,div)){
    Serial.println("Receiver timing margin too small: use 24-bit slots or a faster valid clock (e.g. cap24 three 4 3 0).");return false;
  }
  if(MODE_POLICY==0|| (MODE_POLICY==2&&!armed)){Serial.println("Capture unavailable: use passive high or removed-JP9 armed firmware.");return false;}
  /*
   * Snapshot register values before and after switched capture. They are useful
   * comparisons, not a replacement for calibration against a reference instrument.
   */
  float beforeV[3]={},beforeI[3]={},beforeN=0,beforeF=0;
  bool beforeOK=MODE_POLICY==2&&atm.readings(beforeV,beforeI,beforeN,beforeF);
  if(beforeOK)Serial.printf("BEFORE_RMS,%.2f,%.2f,%.2f,%.3f,%.3f,%.3f,%.3f,%.2f\n",beforeV[0],beforeV[1],beforeV[2],beforeI[0],beforeI[1],beforeI[2],beforeN,beforeF);
  sent=dropped=sendErrors=0;
  if(stream&&!startStream()){Serial.println("Use net <PC IPv4> first");return false;}
  CaptureContext ctx{mask,uint8_t(w)};
  Serial.printf("DMA_RX_PIN,%d\n",int(SDO));
  waveCount=0;
  /*
   * Select one sink: a serial preview stores frames; UDP batching queues them.
   * No sink still collects receive-format statistics and raw RMS in the driver.
   */
  FrameFn callback=serialWave?saveWave:(stream?onFrame:nullptr);
  auto s=atm.capture(mask,w,div,sec*1000,armed,callback,&ctx);
  if(stream)endStream();
  report(profile,div,w,mask,s,stream);
  if(!s.ok)Serial.println("Capture failed or framing suspect; if stalled reboot before retry. Probe CS/SCLK, PM0+PM1.");
  if(MODE_POLICY==2&&s.restored){
    float afterV[3],afterI[3],afterN,afterF;
    if(atm.readings(afterV,afterI,afterN,afterF)){
      Serial.printf("AFTER_RMS,%.2f,%.2f,%.2f,%.3f,%.3f,%.3f,%.3f,%.2f\n",afterV[0],afterV[1],afterV[2],afterI[0],afterI[1],afterI[2],afterN,afterF);
      if(beforeOK&&s.ok){
        float pre[]={beforeN,beforeI[0],beforeV[0],beforeI[1],beforeV[1],beforeI[2],beforeV[2]};
        float post[]={afterN,afterI[0],afterV[0],afterI[1],afterV[1],afterI[2],afterV[2]};
        for(int c=0;c<7;c++)if(mask&CH[c]){
          double raw=s.rms(c);bool voltage=(c==2||c==4||c==6);
          /*
           * Do not estimate a current scale from unloaded CT noise. The thresholds only
           * suppress misleading ratios; RMS_COMPARE is illustrative and not calibration.
           */
          bool valid=voltage ? (pre[c]>10&&post[c]>10) : (pre[c]>0.1&&post[c]>0.1);
          double scale=(valid&&raw>1)?(pre[c]+post[c])*0.5/raw:NAN;
          Serial.printf("RMS_COMPARE,%s,%s,%.6f,%.6f,%.3f,%.9g\n",NAMES[c],voltage?"V":"A",pre[c],post[c],raw,scale);
        }
      }
    }
    else Serial.println("Post-capture register read failed.");
  }
  /*
   * Print sample rows only after successful format/restoration checks. WAVE_BEGIN
   * announces mask, byte width, saved count and nominal rate; WAVE_END marks a
   * complete export. The PC parser requires a complete block with consecutive rows.
   */
  if(serialWave&&s.ok&&(MODE_POLICY==1||s.restored)){
    Serial.printf("WAVE_BEGIN,%u,%d,%u,8000\n",mask,w,waveCount);
    for(uint32_t n=0;n<waveCount;n++){
      Serial.printf("WAVE,%u",n);int j=0;
      for(int c=0;c<7;c++)if(mask&CH[c])Serial.printf(",%ld",(long)decode(waveData[n]+(j++)*w));
      Serial.println();
    }
    Serial.println("WAVE_END");
  }
  return s.ok&&(MODE_POLICY==1||s.restored);
}
/*
 * Synthetic network-only workload: measures delivered queued payload without
 * claiming ATM sample capture. Use it to distinguish network limits from DMA RX.
 */
void ethTest(int sec){
  if(sec<1||sec>120||!startStream()){Serial.println("net <PC IPv4> then eth 1..120");return;}
  Packet p{};header(p,1,0,0,0);p.h.bytes=PAYLOAD;
  for(size_t n=0;n<PAYLOAD;n++)p.data[n]=uint8_t(n);
  auto start=esp_timer_get_time();
  while(esp_timer_get_time()-start<sec*1000000LL){
    p.h.us=esp_timer_get_time();p.h.seq=seq++;
    if(xQueueSend(packets,&p,pdMS_TO_TICKS(10))!=pdTRUE)dropped++;
  }
  endStream();auto elapsed=esp_timer_get_time()-start;
  Serial.printf("ETH,%u,%u,%u,%.3f\n",sent,dropped,sendErrors,sent*8e3/elapsed);
}
/*
 * Command reference and output-column key. Durations accepted by this firmware
 * are 1..120 seconds; serial_capture.py uses shorter fixed response timeouts.
 */
void help(){
  Serial.println("help | version | net <PC IPv4> | eth <seconds> | regs | rw | speed | init <vg> <ig> <50|60>");
  Serial.println("arm_removed | cap <pair|single|split|three|neutral|all> <div 4..15> <seconds> <0 local/1 udp>");
  Serial.println("wave <profile> <div> <seconds> (first 1600 raw frames over serial after capture)");
  Serial.println("cap24 <profile> <div> <seconds> <0/1> (matching fixed DMA frame format)");
  Serial.println("sweep <profile> <seconds> <0 local/1 udp> | passive <seconds> <0/1>");
  Serial.println("DMA columns: profile,div,sclk,wordbits,mask,frames,expected,short,pad_errors,fps,kbps,bytes,sent,queue_drops,send_errors,format_ok,restored");
  Serial.println("SPI columns: requested_hz,transactions,failed_pairs,transactions_per_s,wire_kbps,result");
}
/*
 * Boot into the hardware-matching policy; print the suite version for logs.
 * ready=1 only means host setup succeeded: run rw to prove the meter answers.
 */
void setup(){
  Serial.begin(115200);delay(700);
  Serial.printf("\nDitroniX IPEM S3-AI DMA v%s. Mode policy=%d\n",IPEM_DMA_VERSION,MODE_POLICY);
  ready=atm.begin(MODE_POLICY);
  Serial.printf("GPIO42 DMA=%d; ready=%d (check JP9, PM0/PM1)\n",gpio_get_level(DMA),ready);
  help();if(ready&&MODE_POLICY!=1)regs();
}
/*
 * Serial command dispatcher: enter one complete line and wait for its result.
 * Typical switched workflow: rw -> arm_removed -> cap pair 4 3 0 -> rw -> regs.
 * arm_removed is an acknowledgement, never automatic shunt detection.
 */
void loop(){
  if(!Serial.available()){delay(10);return;}
  String l=Serial.readStringUntil('\n');l.trim();char p[24]={},ip[32]={};int div=4,sec=3,stream=0,vg=0,ig=0,f=50;
  if(l=="version")Serial.println(IPEM_DMA_VERSION);
  else if(l=="help")help();
  else if(sscanf(l.c_str(),"net %31s",ip)==1)network(ip);
  else if(sscanf(l.c_str(),"eth %d",&sec)==1)ethTest(sec);
  else if(l=="regs"&&ready&&MODE_POLICY!=1)regs();
  else if(l=="rw"&&ready&&MODE_POLICY!=1)Serial.println(atm.rwTest()?"DMACtrl R/W/restore PASS":"DMACtrl R/W/restore FAIL");
  else if(l=="speed"&&ready&&MODE_POLICY!=1)benchmark();
  else if(sscanf(l.c_str(),"init %d %d %d",&vg,&ig,&f)==3&&ready&&MODE_POLICY!=1&&vg>0&&vg<=65535&&ig>0&&ig<=65535&&(f==50||f==60)){
    Serial.println(atm.setupGains(vg,ig,f==60)?"WIP register config OK":"WIP config FAIL");
  }
  else if(l=="arm_removed"&&MODE_POLICY==2){armed=ready&&atm.armRemoved();Serial.println(armed?"ARMED: JP9 must be physically absent!":"ARM FAILED");}
  else if(sscanf(l.c_str(),"wave %23s %d %d",p,&div,&sec)==3)capture(p,div,sec,false,false,true);
  else if(sscanf(l.c_str(),"cap24 %23s %d %d %d",p,&div,&sec,&stream)==4)capture(p,div,sec,stream==1,true);
  else if(sscanf(l.c_str(),"cap %23s %d %d %d",p,&div,&sec,&stream)==4)capture(p,div,sec,stream==1);
  else if(sscanf(l.c_str(),"passive %d %d",&sec,&stream)==2&&MODE_POLICY==1)capture("passive",4,sec,stream==1);
  else if(sscanf(l.c_str(),"sweep %23s %d %d",p,&sec,&stream)==3&&MODE_POLICY==2){
    uint8_t mask=0;for(auto profile:PROFILES)if(!strcmp(profile.name,p))mask=profile.mask;
    if(!mask){Serial.println("Unknown profile");return;}
    int width=mask==0x7f?3:4;
    /*
     * Sweep requested clocks while keeping nominal sample cadence unchanged.
     * Skip unsupported timing combinations and stop immediately on a failed capture.
     */
    for(int d=4;d<=15;d++){
      if(!receiverFits(mask,width,d)){Serial.printf("DMA_SKIP,%s,%d,frame or receiver timing budget\n",p,d);continue;}
      if(!capture(p,d,sec,stream==1)){Serial.println("SWEEP_ABORT: capture failed; further tests stopped");break;}
    }
    Serial.println("SWEEP_DONE");
  }
  else Serial.println("Unknown or unavailable command; help");
}
