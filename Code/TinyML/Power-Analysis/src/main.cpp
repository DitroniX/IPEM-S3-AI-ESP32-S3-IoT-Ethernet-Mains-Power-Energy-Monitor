/*
 * IPEM S3-AI | TinyML Power Analysis | 0.1.0-dev.4
 * Dave Williams, DitroniX | https://ditronix.net | repository LICENSE applies.
 * Guide: https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Voltage-and-Current
 * Basics: https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics
 *
 * E36 RMS register polling on SPI3; W5500 on SPI2; optional I2C OLED.
 * Run the real TFLM classifier only after training on labelled bench data.
 * No DMA, automatic gain changes, E36 reset, energy-counter reads or switching
 * outputs. Network routes are read-only. Serial commands change only documented
 * S3 settings. Model training and firmware upload happen on a computer.
 */
#include <Arduino.h>
#include <SPI.h>
#include <Ethernet.h>
#include <Wire.h>
#include <GyverOLED.h>
#include <Preferences.h>
#include "board_config.h"
#include "meter_spi.h"
#include "model_runner.h"
#include "dashboard_html.h"

using namespace power;
namespace {
Meter meter;Model model;Reading reading;Window window;Features features;
Preferences preferences;
float voltageScale=board::DEFAULT_VOLTAGE_SCALE,currentScale=board::DEFAULT_CURRENT_SCALE;
float voltageDisplayCutoff=board::DEFAULT_DISPLAY_VOLTAGE_CUTOFF_V;
bool muteCurrentAtZeroVoltage=board::DEFAULT_MUTE_CURRENT_AT_ZERO_VOLTAGE;
unsigned phase=board::DEFAULT_PHASE;
bool featureReady=false,stream=true,networkReady=false,settingsOkay=false;
uint32_t sequence=0,featureId=0,featureAt=0,inferenceUs=0;
float scores[2]={},distances[2]={};bool haveInference=false;
char settingsId[9]="00000000";
const char* modelState="Starting";
/* Hash all measurement settings used by this example. This is a reproducibility
   identifier, not a security hash. A changed gain, multiplier or channel blocks
   use of the old model and clears the feature window. */
const uint16_t settingAddresses[]={0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x3a,0x3b,
  0x60,0x61,0x62,0x63,0x64,0x65,0x66,0x67,0x68,0x69,0x6a,0x6b,0x6c,0x6d,0x6e,0x6f};
uint16_t registerSettings[sizeof(settingAddresses)/sizeof(settingAddresses[0])]={};

bool snapshotSettings(){
  uint32_t hash=2166136261U;
  for(unsigned n=0;n<sizeof(registerSettings)/2;++n){
    if(!meter.read(settingAddresses[n],registerSettings[n])||registerSettings[n]==0xffff){settingsOkay=false;return false;}
    hash=hashWord(hash,registerSettings[n]);
  }
  uint32_t bits=0;memcpy(&bits,&voltageScale,4);hash=hashWord(hash,bits);
  memcpy(&bits,&currentScale,4);hash=hashWord(hash,bits);hash=hashWord(hash,phase);
  char next[9];snprintf(next,sizeof(next),"%08lx",(unsigned long)hash);
  if(strcmp(next,settingsId)){window.clear();featureReady=false;haveInference=false;strcpy(settingsId,next);}
  settingsOkay=true;return true;
}
bool fresh(){return reading.valid&&uint32_t(millis()-reading.at)<=1500;}
bool voltagePresent(){return fresh()&&reading.voltage[phase]>=50&&reading.voltage[phase]<=300&&reading.frequency>=45&&reading.frequency<=65;}
void chooseState(){
  if(!fresh())modelState="No valid data";
  else if(!voltagePresent())modelState="No mains reference";
  else if(!settingsOkay)modelState="Check settings";
  else if(!model.ready)modelState="Model error";
  else if(!learned::TRAINED)modelState="Not trained";
  else if(strcmp(settingsId,learned::SETTINGS))modelState="Settings changed";
  else if(!featureReady||uint32_t(millis()-featureAt)>6000)modelState="Collecting window";
  else if(!haveInference)modelState="Inference error";
  else if(fminf(distances[0],distances[1])>25||fabsf(distances[0]-distances[1])<2)modelState="Unknown";
  else modelState=scores[1]>scores[0]?"Running":"Idle";
}

/* A known SSD1306 128x32 panel is optional. Address probing cannot identify
   controller type or panel dimensions. Lost acknowledgements disable display
   output; serial acquisition and networking continue. */
using Oled=GyverOLED<SSD1306_128x32,OLED_BUFFER>;
Oled display3c(0x3c),display3d(0x3d);Oled* display=nullptr;uint8_t displayAddress=0;
void beginDisplay(){
  Wire.begin(board::SDA,board::SCL);Wire.setClock(100000);Wire.setTimeOut(20);
  for(uint8_t a:{0x3c,0x3d}){Wire.beginTransmission(a);if(Wire.endTransmission()==0){displayAddress=a;break;}}
  if(!displayAddress)return;
  display=displayAddress==0x3c?&display3c:&display3d;
  display->init(board::SDA,board::SCL);display->setContrast(64);display->setScale(1);
  Wire.setClock(100000);Wire.setTimeOut(20);
}
void updateDisplay(){
  static uint32_t previous=0;if(!display||uint32_t(millis()-previous)<1000)return;previous=millis();
  Wire.beginTransmission(displayAddress);if(Wire.endTransmission()!=0){display=nullptr;return;}
  display->clear();display->setCursor(0,0);
  if(fresh()){display->print("V");display->print(phase+1);display->print(':');display->print(voltageForDisplay(reading.voltage[phase],voltageDisplayCutoff),1);
    const float v=voltageForDisplay(reading.voltage[phase],voltageDisplayCutoff);
    display->print(" I:");display->print(currentForDisplay(reading.current[phase],v,muteCurrentAtZeroVoltage),2);
    if(muteCurrentAtZeroVoltage&&v==0)display->print('m');}
  else display->print("Meter data unavailable");
  display->setCursor(0,1);display->print("ML: ");display->print(!strcmp(modelState,"No mains reference")?"No voltage":modelState);
  display->setCursor(0,2);display->print("SPI ");display->print(reading.valid?"OK ":"FAIL ");
  if(voltagePresent()){display->print(reading.frequency,1);display->print("Hz");}else display->print("USB/no input");
  display->setCursor(0,3);
  if(networkReady)display->print(Ethernet.localIP());else display->print("Ethernet: no IP");
  display->update();
}

String number(float x,unsigned places=4){return std::isfinite(x)?String(x,places):String("null");}
String dataJson(){
  chooseState();String s; s.reserve(1400);
  s="{\"version\":\"";s+=board::VERSION;s+="\",\"schema\":1,\"seq\":";s+=sequence;
  s+=",\"uptime_ms\":";s+=millis();s+=",\"age_ms\":";s+=uint32_t(millis()-reading.at);
  s+=",\"valid\":";s+=fresh()?"true":"false";s+=",\"voltage_present\":";s+=voltagePresent()?"true":"false";
  s+=",\"calibration_verified\":false,\"phase\":";s+=phase+1;s+=",\"settings_id\":\"";s+=settingsId;
  s+="\",\"voltage\":[";
  for(unsigned n=0;n<3;++n){if(n)s+=',';s+=fresh()?number(reading.voltage[n]):"null";}
  s+="],\"display_voltage_cutoff_v\":";s+=number(voltageDisplayCutoff,2);
  s+=",\"voltage_above_threshold\":";s+=fresh()&&reading.voltage[phase]>voltageDisplayCutoff?"true":"false";
  s+=",\"mute_current_at_zero_voltage\":";s+=muteCurrentAtZeroVoltage?"true":"false";
  s+=",\"current_display_muted\":";s+=fresh()&&muteCurrentAtZeroVoltage&&voltageForDisplay(reading.voltage[phase],voltageDisplayCutoff)==0?"true":"false";
  s+=",\"display_voltage\":[";
  for(unsigned n=0;n<3;++n){if(n)s+=',';s+=fresh()?number(voltageForDisplay(reading.voltage[n],voltageDisplayCutoff)):"null";}
  s+="],\"display_current\":[";
  for(unsigned n=0;n<3;++n){if(n)s+=',';
    s+=fresh()?number(currentForDisplay(reading.current[n],voltageForDisplay(reading.voltage[n],voltageDisplayCutoff),muteCurrentAtZeroVoltage)):"null";}
  s+="],\"current\":[";
  for(unsigned n=0;n<3;++n){if(n)s+=',';s+=fresh()?number(reading.current[n]):"null";}
  s+="],\"frequency\":";s+=voltagePresent()?number(reading.frequency,2):"null";
  s+=",\"apparent_va\":";s+=voltagePresent()?number(reading.voltage[phase]*reading.current[phase],2):"null";
  s+=",\"feature_ready\":";s+=featureReady&&uint32_t(millis()-featureAt)<=6000?"true":"false";
  s+=",\"feature_id\":";s+=featureId;s+=",\"feature_age_ms\":";s+=uint32_t(millis()-featureAt);
  s+=",\"mean_voltage\":";s+=number(features.voltage);s+=",\"mean_current\":";s+=number(features.current,6);
  s+=",\"current_cv\":";s+=number(features.currentCv,6);s+=",\"window_samples\":";s+=board::WINDOW_SAMPLES;
  s+=",\"model_trained\":";s+=learned::TRAINED?"true":"false";
  s+=",\"model_sha256\":\"";s+=learned::MODEL_SHA256;s+='"';
  s+=",\"model_state\":\"";s+=modelState;s+="\",\"score_idle\":";s+=haveInference?number(scores[0],6):"null";
  s+=",\"score_running\":";s+=haveInference?number(scores[1],6):"null";
  s+=",\"inference_us\":";s+=haveInference?String(inferenceUs):"null";
  /* Preserve transport diagnostics and unscaled RMS words for investigation.
     Invalid readings remain null above; diagnostic words are never a fallback
     measurement or model input. No outlier removal is applied. */
  s+=",\"spi_echo_mismatches\":";s+=meter.echoMismatches;
  s+=",\"spi_transfers\":";s+=meter.transfers;s+=",\"rms_retries\":";s+=meter.rmsRetries;
  s+=",\"spi_last_failure\":[";s+=meter.failedAddress;s+=',';s+=meter.failedValue;s+=',';s+=meter.failedEcho;s+=']';
  const uint16_t* raw[]={reading.voltageHigh,reading.voltageLow,reading.currentHigh,reading.currentLow};
  const char* names[]={"raw_voltage_high","raw_voltage_low","raw_current_high","raw_current_low"};
  for(unsigned field=0;field<4;++field){s+=",\"";s+=names[field];s+="\":[";
    for(unsigned n=0;n<3;++n){if(n)s+=',';s+=raw[field][n];}s+=']';}
  s+=",\"raw_frequency\":";s+=reading.frequencyRaw;s+='}';return s;
}
String settingsJson(){
  String s="{\"settings_id\":\"";s+=settingsId;s+="\",\"voltage_scale\":";s+=number(voltageScale,8);
  s+=",\"current_scale\":";s+=number(currentScale,8);s+=",\"phase\":";s+=phase+1;
  s+=",\"display_voltage_cutoff_v\":";s+=number(voltageDisplayCutoff,2);
  s+=",\"mute_current_at_zero_voltage\":";s+=muteCurrentAtZeroVoltage?"true":"false";
  s+=",\"verified\":false,\"mode\":\"SPI register polling; no DMA\",\"registers\":[";
  for(unsigned n=0;n<sizeof(registerSettings)/2;++n){if(n)s+=',';s+="{\"address\":";s+=settingAddresses[n];
    s+=",\"value\":";s+=registerSettings[n];s+='}';}
  s+="]}";return s;
}

/* Arduino Ethernet uses the global SPI object (SPI2/FSPI on ESP32-S3).
   Its Server base-class signature differs on ESP32 core 2; this small adapter
   provides the required begin(port) override while retaining EthernetServer.
   One bounded, nonblocking HTTP session keeps a slow browser from owning loop(). */
class WebServer:public EthernetServer {
public:WebServer():EthernetServer(80){} void begin(uint16_t port=80)override{(void)port;EthernetServer::begin();}
} server;
EthernetClient client;
char request[1025];size_t requestLength=0,sendAt=0,sendSize=0;
String response;const char* sendBody=nullptr;uint32_t clientAt=0;bool sending=false;
uint8_t mac[6];
void closeClient(){client.stop();client=EthernetClient();sending=false;requestLength=0;response="";sendBody=nullptr;}
void beginNetwork(){
  networkReady=false;closeClient();window.clear();featureReady=false;haveInference=false;
  pinMode(board::ETH_CS,OUTPUT);digitalWrite(board::ETH_CS,HIGH);
  pinMode(board::ETH_RESET,OUTPUT);digitalWrite(board::ETH_RESET,LOW);delay(10);digitalWrite(board::ETH_RESET,HIGH);delay(150);
  SPI.begin(board::ETH_CLK,board::ETH_MISO,board::ETH_MOSI,board::ETH_CS);Ethernet.init(board::ETH_CS);
  uint64_t efuse=ESP.getEfuseMac();mac[0]=0x02;for(unsigned n=1;n<6;++n)mac[n]=efuse>>(8*(n-1));
  Serial.println("TP_NET DHCP start (up to 1500 ms plus hardware reset)");
  networkReady=Ethernet.begin(mac,1500,500)==1;
  Ethernet.setRetransmissionTimeout(200);Ethernet.setRetransmissionCount(2);
  if(networkReady){server.begin();Serial.print("TP_IP http://");Serial.println(Ethernet.localIP());}
  else Serial.printf("TP_NET no DHCP address; W5500=%d link=%d; use net start to retry\n",Ethernet.hardwareStatus(),Ethernet.linkStatus());
}
void routeRequest(){
  request[requestLength]=0;const char* content=nullptr;String body;const char* type="application/json; charset=utf-8";
  const char* status="200 OK";
  if(strncmp(request,"GET ",4)){status="405 Method Not Allowed";body="{\"error\":\"read-only GET routes\"}";}
  else if(strncmp(request,"GET / ",6)==0){content=DASHBOARD_HTML;type="text/html; charset=utf-8";}
  else if(strncmp(request,"GET /api/data ",14)==0)body=dataJson();
  else if(strncmp(request,"GET /api/settings ",18)==0)body=settingsJson();
  else if(strncmp(request,"GET /health ",12)==0)body="{\"alive\":true}";
  else {status="404 Not Found";body="{\"error\":\"route not found\"}";}
  sendSize=content?strlen(content):body.length();
  response="HTTP/1.1 ";response+=status;response+="\r\nContent-Type: ";response+=type;
  response+="\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\nConnection: close\r\nContent-Length: ";
  response+=sendSize;response+="\r\n\r\n";
  /* For small JSON responses own the body in response. The large static HTML
     stays in flash. Streaming writes are limited to 256 bytes per loop pass. */
  if(!content){response+=body;sendSize=0;}
  sendBody=content;sendAt=0;sending=true;clientAt=millis();
}
void pollNetwork(){
  static uint32_t maintenance=0;
  if(!networkReady)return;
  if(uint32_t(millis()-maintenance)>=60000){maintenance=millis();int result=Ethernet.maintain();
    if(result==1||result==3){networkReady=false;closeClient();Serial.println("TP_NET lease renewal failed; net start to retry");return;}}
  if(!client){client=server.accept();if(client){clientAt=millis();requestLength=0;sending=false;}}
  if(!client)return;
  if(!client.connected()||uint32_t(millis()-clientAt)>(sending?3000:500)){closeClient();return;}
  if(sending){
    const size_t head=response.length();const char* p=nullptr;size_t remaining=0;
    if(sendAt<head){p=response.c_str()+sendAt;remaining=head-sendAt;}
    else if(sendAt-head<sendSize){p=sendBody+(sendAt-head);remaining=sendSize-(sendAt-head);}
    else{closeClient();return;}
    const int room=client.availableForWrite();if(room<=0)return;
    size_t size=std::min(remaining,std::min(size_t(room),size_t(256)));
    sendAt+=client.write(reinterpret_cast<const uint8_t*>(p),size);return;
  }
  unsigned budget=128;
  while(client.available()&&budget--){int c=client.read();if(c<0)break;
    if(requestLength>=sizeof(request)-1){closeClient();return;}request[requestLength++]=char(c);
    if(requestLength>=4&&!memcmp(request+requestLength-4,"\r\n\r\n",4)){routeRequest();return;}}
}

char command[96];unsigned commandLength=0;bool discardLine=false;
void help(){Serial.println("TP_HELP version | info | regs | status | stream on/off | net start | scale voltage <mult> | scale current <mult> | reference voltage <DVM_V> | phase <1-3> | threshold voltage <0-300 V> | mute current on/off");}
bool numeric(const char* text,float &value){char* end=nullptr;value=strtof(text,&end);return end!=text&&*end==0&&std::isfinite(value)&&value>=0;}
void changedSettings(){
  preferences.putFloat("vscale",voltageScale);preferences.putFloat("iscale",currentScale);preferences.putUInt("phase",phase);
  window.clear();featureReady=false;haveInference=false;reading.valid=false;snapshotSettings();
  Serial.print("TP_SETTINGS ");Serial.println(settingsJson());
}
void execute(const char* line){
  float value=0;
  if(!strcmp(line,"help"))help();
  else if(!strcmp(line,"version"))Serial.printf("TP_VERSION %s\n",board::VERSION);
  else if(!strcmp(line,"info"))Serial.printf("TP_INFO E36_SPI3=50000Hz W5500_SPI2 OLED=0x%02x model_bytes=%u arena_used=%u trained=%d model_sha256=%s\n",displayAddress,unsigned(sizeof(learned::MODEL)),unsigned(model.used),learned::TRAINED,learned::MODEL_SHA256);
  else if(!strcmp(line,"status")){Serial.print("TP_DATA ");Serial.println(dataJson());}
  else if(!strcmp(line,"regs")){snapshotSettings();Serial.print("TP_SETTINGS ");Serial.println(settingsJson());}
  else if(!strcmp(line,"net start"))beginNetwork();
  else if(!strcmp(line,"stream on"))stream=true;
  else if(!strcmp(line,"stream off"))stream=false;
    else if(!strcmp(line,"mute current on")||!strcmp(line,"mute current off")){
      muteCurrentAtZeroVoltage=!strcmp(line,"mute current on");preferences.putBool("imut",muteCurrentAtZeroVoltage);
      Serial.print("TP_SETTINGS ");Serial.println(settingsJson());
    }
    /* Presentation threshold only: do not change meter calibration, learned
       feature inputs or the model's measurement-settings identifier. */
    else if(!strncmp(line,"threshold voltage ",18)&&numeric(line+18,value)&&value<=300){
      voltageDisplayCutoff=value;preferences.putFloat("vcut",value);
      Serial.print("TP_SETTINGS ");Serial.println(settingsJson());
    }
  else if(!strncmp(line,"phase ",6)&&strlen(line)==7&&line[6]>='1'&&line[6]<='3'){phase=line[6]-'1';changedSettings();}
  else if(!strncmp(line,"scale voltage ",14)&&numeric(line+14,value)&&value>=.01&&value<=100){voltageScale=value;changedSettings();}
  else if(!strncmp(line,"scale current ",14)&&numeric(line+14,value)&&value>=.01&&value<=1000){currentScale=value;changedSettings();}
  else if(!strncmp(line,"reference voltage ",18)&&numeric(line+18,value)&&value>=50&&value<=300&&fresh()&&reading.voltage[phase]>10){
    float next=voltageScale*value/reading.voltage[phase];
    if(next>=.01&&next<=100){voltageScale=next;changedSettings();}else Serial.println("TP_ERROR voltage multiplier outside allowed range");
  }
  else Serial.println("TP_ERROR invalid command/value; type help");
}
void pollSerial(){
  unsigned budget=128;while(Serial.available()&&budget--){char c=Serial.read();
    if(c=='\r'||c=='\n'){
      if(discardLine)Serial.println("TP_ERROR overlong command discarded");
      else if(commandLength){command[commandLength]=0;execute(command);}
      commandLength=0;discardLine=false;
    }else if(!discardLine){if(commandLength>=sizeof(command)-1){discardLine=true;commandLength=0;}
      else if(c>=32&&c<=126)command[commandLength++]=c;}}
}
void sample(){
  ++sequence;const uint32_t now=millis();meter.sample(reading,voltageScale,currentScale);
  static uint32_t checked=0;
  if(uint32_t(now-checked)>=5000){checked=now;snapshotSettings();}
  bool completed=false;
  if(voltagePresent()&&settingsOkay){
    completed=window.add(reading.voltage[phase],reading.current[phase],reading.at,features,board::WINDOW_SAMPLES);
    if(completed){featureReady=true;featureAt=now;++featureId;haveInference=false;
      if(learned::TRAINED&&settingsOkay&&!strcmp(settingsId,learned::SETTINGS)){
        uint32_t start=micros();haveInference=model.invoke(features,scores,distances);inferenceUs=micros()-start;}}
  }else{window.clear();featureReady=false;haveInference=false;}
  chooseState();
  if(stream){Serial.print("TP_DATA ");Serial.println(dataJson());}
  /* Dim visual feedback is a UI cue, not proof of measurement accuracy.
     Green means this window produced a recognised state; blue means a new
     valid register poll. Red marks invalid data. All colours return to off. */
  if(!fresh())neopixelWrite(board::RGB,board::RGB_LEVEL,0,0);
  else if(completed&&haveInference)neopixelWrite(board::RGB,0,board::RGB_LEVEL,0);
  else neopixelWrite(board::RGB,0,0,board::RGB_LEVEL);
}
}

void setup(){
  Serial.begin(115200);delay(700);
  pinMode(board::STATUS_LED,OUTPUT);digitalWrite(board::STATUS_LED,HIGH);neopixelWrite(board::RGB,0,0,0);
  preferences.begin("tinyml-power",false);voltageScale=preferences.getFloat("vscale",board::DEFAULT_VOLTAGE_SCALE);
  currentScale=preferences.getFloat("iscale",board::DEFAULT_CURRENT_SCALE);phase=preferences.getUInt("phase",board::DEFAULT_PHASE);
  voltageDisplayCutoff=preferences.getFloat("vcut",board::DEFAULT_DISPLAY_VOLTAGE_CUTOFF_V);
  muteCurrentAtZeroVoltage=preferences.getBool("imut",board::DEFAULT_MUTE_CURRENT_AT_ZERO_VOLTAGE);
  if(!std::isfinite(voltageDisplayCutoff)||voltageDisplayCutoff<0||voltageDisplayCutoff>300)voltageDisplayCutoff=board::DEFAULT_DISPLAY_VOLTAGE_CUTOFF_V;
  if(!std::isfinite(voltageScale)||voltageScale<.01||voltageScale>100)voltageScale=1;
  if(!std::isfinite(currentScale)||currentScale<.01||currentScale>1000)currentScale=1;
  if(phase>2)phase=0;
  const bool connected=meter.begin();if(connected)snapshotSettings();
  model.begin();beginDisplay();
  Serial.printf("\nIPEM TinyML Power Analysis %s\nTP_BOOT meter=%d model_runtime=%d trained=%d settings=%s\n",board::VERSION,connected,model.ready,learned::TRAINED,settingsId);
  Serial.println("TP_NOTE measured RMS values use existing E36 gains plus displayed multipliers; calibration not yet independently verified");
  help();beginNetwork();
}
void loop(){
  static uint32_t previous=0;
  digitalWrite(board::STATUS_LED,millis()%2000<100?LOW:HIGH);
  pollSerial();
  if(uint32_t(millis()-previous)>=board::SAMPLE_MS){previous=millis();sample();}
  if(uint32_t(millis()-previous)>=100)neopixelWrite(board::RGB,0,0,0);
  chooseState();pollNetwork();updateDisplay();delay(1);
}
