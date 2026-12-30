/*
 * Dave Williams, DitroniX 2019-2026 | https://ditronix.net
 * IPEM S3-AI Transformer Analysis utility | package 0.1.7-dev.1
 * Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
 * Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
 * Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
 * Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
 */
#include <Arduino.h>
#include "version.h"
#include <ctype.h>
#include <stdlib.h>
#include "atm_core.h"
#include "transformer_analysis.h"
#include "transformer_oled.h"

using namespace ipem;
using namespace transformer;
constexpr const char *TOOL_VERSION=IPEM_TRANSFORMER_VERSION;
/*
 * Optional consumer starting reference. Leave zero to require `reference <V>`.
 * Enter an actual DVM measurement, never an assumed nominal supply voltage.
 */
constexpr double DEFAULT_REFERENCE_V=0;
constexpr unsigned PREVIEW=1600, WINDOW_READS=8, MAX_UPDATES=3;
constexpr uint32_t LIVE_TTL_MS=3000, CHECK_TTL_MS=60000, SAMPLE_INTERVAL_MS=400;
constexpr double TARGET_ERROR=.001; // 0.1% convergence, not a certified accuracy claim.
Meter meter;
bool ready=false,armed=false,prepared=false,fault=false,snapshot=false,calibrated=false;
const char *displayStage="Ready / no test";
bool haveCapture=false; // Framed capture exists; separate from calibration-quality check.
bool liveReference=false,haveReference=false,haveCheck=false;
double referenceV=DEFAULT_REFERENCE_V,declaredAdcMv=0,maximumMains=0;
unsigned selectedPhases=7; // 1 = AC1/V1 only, 7 = shared V1/V2/V3.
// Select the voltage phases; this utility never calibrates current inputs.
bool selected(unsigned c){return (selectedPhases&(1U<<c))!=0;}
// Map selected phases to the receive-core ADC channel-mask bits.
uint8_t voltageMask(){return selectedPhases==1?V1:uint8_t(V1|V2|V3);}
// Report whether this run captures AC1 only or the shared three-channel feed.
unsigned phaseCount(){return selectedPhases==1?1:3;}
unsigned voltagePga=1; // Explicit selection only; no automatic PGA ranging.
uint32_t referenceAt=0,checkAt=0;
char profile[49]="unnamed";
Block originalConfig,originalAdjust,config,adjust;
Stats lastStats;
WaveResult lastWave[3];
int32_t voltage[3][PREVIEW];
unsigned previewCount=0;
double fullPeak[3]={},captureReference=0;

/*
 * Calibration runs cooperatively so live OWON updates and abort commands are
 * processed during the settling/averaging windows. No background gain tracking.
 */
struct Calibration {
  bool active=false;
  uint16_t previousGain[3]={};
  unsigned updates=0,qualityRetries=0;
  uint32_t next=0,started=0;
  Window measured[3],ratio[3],reference;
} calibration;

// Emit a machine-readable completion marker consumed by the PC command owner.
void done(const char *command,bool pass){Serial.printf("TC_DONE,%s,%s\n",command,pass?"PASS":"FAIL");}
// Reject absent references and expired live readings before any gain adjustment.
bool refValid(){return haveReference&&mainsReference(referenceV)&&
  (!liveReference||referenceFresh(millis(),referenceAt,LIVE_TTL_MS));}
/*
 * Read/clear checksum status, not measurement registers. Read twice after a
 * commit/settle to detect a recurring fault rather than only an old latched bit.
 */
bool checksumsOkay(){uint16_t s=0;return meter.read(0x01,s)&&s!=0xffff&&(s&0x5500)==0;}
// Read coherent upper/lower RMS register words and convert the datasheet units to volts.
bool readVoltage(unsigned phase,double &v){
  for(unsigned attempt=0;attempt<3;++attempt){uint16_t a=0,b=0,c=0;
    if(!meter.read(0xd9+phase,a)||!meter.read(0xe9+phase,b)||!meter.read(0xd9+phase,c))return false;
    if(a==c&&a!=0xffff&&(b&255)==0){v=.01*(a+double(b>>8)/256);return isfinite(v)&&v>0;}}
  return false;
}
// Reinstate the gain words saved before the current calibration attempt.
bool rollbackGain(){
  for(unsigned c=0;c<3;++c)if(selected(c))adjust.values[c*4]=calibration.previousGain[c];
  return adjust.commit(meter);
}
// Cancel cooperative calibration and preserve a visible failure reason.
void abortCalibration(const char *reason){
  if(!calibration.active)return;
  bool restored=rollbackGain();calibration.active=false;calibrated=false;haveCheck=false;
  if(!restored)fault=true;
  Serial.printf("TC_ABORT,%s,gain_rollback=%d,reboot_required=%d\n",reason,restored,fault);
  displayStage="Cal stopped";
  done("calibrate",false);
}
// Restore complete original register blocks, checksums and start states, not just gains.
bool restoreOriginal(){
  if(calibration.active)abortCalibration("operator restore");
  if(!snapshot)return !fault;
  // Attempt BOTH groups even when the first restoration fails.
  bool a=originalAdjust.commit(meter,originalAdjust.originalState);
  bool b=originalConfig.commit(meter,originalConfig.originalState);
  prepared=false;calibrated=false;haveCheck=false;haveCapture=false;
  if(!a||!b)fault=true;
  if(a&&b)snapshot=false;
  Serial.printf("TC_RESTORE,adjust=%d,config=%d,reboot_required=%d\n",a,b,fault);
  displayStage=fault?"Restore failed":"Restored / idle";
  return a&&b&&!fault;
}
// Snapshot the meter and prepare channels/PGA without losing unrelated calibration words.
bool prepare(unsigned hz){
  if(!ready||fault||prepared||!inputDeclaration(declaredAdcMv,voltagePga)||!meter.rwTest())return false;
  if(!originalConfig.read(meter,0x30,0x31,10)||!originalAdjust.read(meter,0x60,0x61,14))return false;
  snapshot=true;config=originalConfig;adjust=originalAdjust;
  /*
   * Set the selected voltage PGAs; inactive channel settings remain unchanged.
   * Preserve all current gains, offsets, thresholds and energy configuration.
   */
  uint16_t pgaMask=selectedPhases==1?0x0300:0x3f00;
  config.values[0x34-0x31]&=uint16_t(~pgaMask);
  unsigned code=voltagePga==1?0:voltagePga==2?1:2;
  for(unsigned c=0;c<3;++c)if(selected(c))config.values[0x34-0x31]|=uint16_t(code<<(8+c*2));
  if(hz==60)config.values[0x33-0x31]|=0x1000;
  else config.values[0x33-0x31]&=uint16_t(~0x1000);
  for(unsigned c=0;c<3;++c)if(selected(c))if(!adjust.values[c*4])adjust.values[c*4]=0x8000;
  uint16_t discarded=0;meter.read(0x01,discarded);
  if(!config.commit(meter)||!adjust.commit(meter)){restoreOriginal();return false;}
  delay(1000);
  if(!checksumsOkay()){restoreOriginal();return false;}
  prepared=true;calibrated=false;haveCheck=false;displayStage="Prepared";
  Serial.printf("TC_PREPARED,voltage_PGA=%u,selection=%s,UgainA=%u,frequency=%u,declared_max_adc_mVrms=%.3f\n",voltagePga,selectedPhases==1?"V1":"shared3",adjust.values[0],hz,declaredAdcMv);
  return true;
}

/*
 * Short callback: three voltage slots in wire order V1,V2,V3. Accumulate
 * full-capture peaks and copy the preview without serial output or DFT work.
 * Decode each received frame into the bounded 1600-frame voltage preview.
 */
void collect(const uint8_t *p,size_t n,uint32_t,void*){
  if(n!=phaseCount()*4)return;
  unsigned wire=0;
  for(unsigned c=0;c<3;++c)if(selected(c)){int32_t v=decode(p+(wire++)*4);double peak=fabs(double(v));
    if(peak>fullPeak[c])fullPeak[c]=peak;
    if(previewCount<PREVIEW)voltage[c][previewCount]=v;}
  if(previewCount<PREVIEW)++previewCount;
}
// Qualify a framed waveform before it is allowed to support automatic calibration.
bool checkWave(){
  haveCapture=false;
  if(!prepared||!armed||fault||calibration.active)return false;
  haveCheck=false;previewCount=0;memset(fullPeak,0,sizeof fullPeak);
  captureReference=refValid()?referenceV:0;
  displayStage="DMA capture";
  transformer_oled::stage(displayStage); // Synchronous update BEFORE capture.
  lastStats=meter.capture(voltageMask(),4,4,1000,true,collect,nullptr);
  bool spi=meter.rwTest();
  if(!lastStats.ok||!lastStats.restored||!spi||lastStats.shorts||lastStats.pad_errors||previewCount!=PREVIEW){
    fault=true;displayStage="Capture failed";Serial.println("TC_CAPTURE_FAIL: stop and reboot; retain log");return false;}
  haveCapture=true; // SPI restored and preview complete, even for noise/nonperiodic input.
  bool good=true;
  for(unsigned c=0;c<3;++c)if(selected(c)){
    lastWave[c]=analyse(voltage[c],previewCount);
    double use=fullPeak[c]/CODE_LIMIT;
    /*
     * DMA magnitude changed with Ugain in the DAT01A physical test.
     * Signed-code margin is diagnostic, not evidence that the analogue pins
     * are within electrical limits. Physical range/peak checks are separate.
     */
    good=good&&lastWave[c].valid&&isfinite(lastWave[c].frequency)&&isfinite(lastWave[c].thd)&&use<=CODE_RESERVE;
    Serial.printf("TC_WAVE,V%u,rms_counts=%.3f,min=%ld,max=%ld,crest=%.5f,frequency_hz=%.5f,THD_2_15_pct=%.5f,full_code_use_pct=%.3f\n",
      c+1,lastWave[c].rms,long(lastWave[c].minimum),long(lastWave[c].maximum),lastWave[c].crest,lastWave[c].frequency,lastWave[c].thd,use*100);
    Serial.printf("TC_MARGIN,V%u,declared_analog_rms_margin_pct=%.3f,digital_code_margin_pct=%.3f,not_input_protection=1\n",
      c+1,100*(1-declaredAdcMv/(ADC_RMS_1X_MV/voltagePga)),100*(1-use));
  }
  displayStage=good?"Waveform checked":"Wave diagnostic";
  haveCheck=good;checkAt=millis();return good;
}
// Gate calibration on prepared/armed state, reference freshness and a recent valid check.
bool eligible(){
  if(!prepared||fault||!haveCheck||!referenceFresh(millis(),checkAt,CHECK_TTL_MS)||!refValid())return false;
  for(unsigned c=0;c<3;++c)if(selected(c))if(!projectedMargin(fullPeak[c]/CODE_LIMIT,referenceV,maximumMains))return false;
  return true;
}
// Start the bounded averaging/update state machine; no automatic boot calibration.
void startCalibration(){
  if(!eligible()){Serial.println("TC_REJECT: require fresh reference/check, input declaration and projected margin at maxline");done("calibrate",false);return;}
  calibration=Calibration();calibration.active=true;for(unsigned c=0;c<3;++c)if(selected(c))calibration.previousGain[c]=adjust.values[c*4];
  displayStage="Calibrating";
  calibration.started=millis();calibration.next=millis()+1000;
  Serial.println("TC_CAL_BEGIN: bounded one-shot RMS calibration; maximum three gain updates");
}
// Advance one averaging or gain-update step while continuing to process live references.
void tickCalibration(){
  if(!calibration.active)return;
  if(!eligible()||uint32_t(millis()-calibration.started)>30000){abortCalibration("reference/headroom/check expired or timeout");return;}
  if(int32_t(millis()-calibration.next)<0)return;
  calibration.next=millis()+SAMPLE_INTERVAL_MS;
  if(!checksumsOkay()||!calibration.reference.add(referenceV)){
    abortCalibration("register/reference read failed");return;}
  for(unsigned c=0;c<3;++c)if(selected(c)){double v=0;
    if(!readVoltage(c,v)||!calibration.measured[c].add(v)||!calibration.ratio[c].add(v/referenceV)){
      abortCalibration("voltage/ratio read failed");return;}}
  if(calibration.reference.count<WINDOW_READS)return;
  Serial.printf("TC_CAL_STABILITY,REF,mean_V=%.6f,min_V=%.6f,max_V=%.6f,readings=%u\n",
    calibration.reference.mean(),calibration.reference.low,calibration.reference.high,calibration.reference.count);
  Serial.printf("TC_STABILIZATION,REF,mains_variation_pct=%.6f,live_reference=%d\n",calibration.reference.variationPct(),liveReference);
  bool windowGood=true;
  for(unsigned c=0;c<3;++c)if(selected(c)){
    Serial.printf("TC_STABILIZATION,V%u,voltage_variation_pct=%.6f,ratio_variation_pct=%.6f,ratio_mean=%.9f\n",
      c+1,calibration.measured[c].variationPct(),calibration.ratio[c].variationPct(),calibration.ratio[c].mean());
    /*
     * Live reference: allow the mains and ADC readings to move together. Judge
     * their ratio, not the voltage range alone. Different conversion latencies
     * still limit tracking of abrupt steps; discard a poor window and retry.
     */
    windowGood=windowGood&&(liveReference?calibration.ratio[c].stable():calibration.measured[c].stable());
  }
  if(!windowGood){
    if(!liveReference||++calibration.qualityRetries>3){abortCalibration("reference tracking inconsistent; fixed reference cannot track mains drift");return;}
    Serial.printf("TC_CAL_RETRY,ratio_window_inconsistent,retry=%u\n",calibration.qualityRetries);
    calibration.reference=Window();for(unsigned c=0;c<3;++c)if(selected(c)){calibration.measured[c]=Window();calibration.ratio[c]=Window();}
    calibration.next=millis()+SAMPLE_INTERVAL_MS;return;
  }
  double reference=calibration.reference.mean();bool converged=true;
  uint16_t next[3]={};
  for(unsigned c=0;c<3;++c)if(selected(c)){
    Serial.printf("TC_CAL_STABILITY,V%u,mean_V=%.6f,min_V=%.6f,max_V=%.6f,readings=%u\n",
      c+1,calibration.measured[c].mean(),calibration.measured[c].low,calibration.measured[c].high,calibration.measured[c].count);
    double measured=calibration.measured[c].mean();double error=(measured/reference-1)*100;
    Serial.printf("TC_CAL_WINDOW,V%u,measured_V=%.6f,reference_V=%.6f,error_pct=%.6f,Ugain=%u,updates=%u\n",
      c+1,measured,reference,error,adjust.values[c*4],calibration.updates);
    next[c]=adjust.values[c*4];
    if(fabs(error)>TARGET_ERROR*100){converged=false;
      if(!gainFor(adjust.values[c*4],measured,reference,next[c])||next[c]==adjust.values[c*4]){
        abortCalibration("gain outside representable range or no convergence");return;}}
  }
  if(converged){calibration.active=false;calibrated=true;displayStage="Cal complete";
    Serial.printf("TC_CAL_RESULT,UgainA=%u,UgainB=%u,UgainC=%u,reference_V=%.6f,selection=%s,volatile_only=1\n",
      adjust.values[0],adjust.values[4],adjust.values[8],reference,selectedPhases==1?"V1":"shared3");
    /*
     * Copy report: keep each register address/value beside its meaning. The
     * complete MMode1 word includes preserved fields; PGA 2x is not a word of 2.
     * These are saved calibration results, not input protection or auto-ranging.
     */
    unsigned modeWord=unsigned(config.values[0x34-0x31]);
    Serial.printf("TC_CAL_REGISTER,name=MMode1,address=0x0034,value_dec=%u,value_hex=0x%04X,voltage_PGA=%u\n",
      modeWord,modeWord,voltagePga);
    const char *gainNames[3]={"UgainA","UgainB","UgainC"};
    for(unsigned c=0;c<3;++c)if(selected(c)){
      unsigned code=unsigned(adjust.values[c*4]);
      double fromStart=calibration.previousGain[c]?double(code)/calibration.previousGain[c]:NAN;
      Serial.printf("TC_CAL_REGISTER,name=%s,address=0x%04X,value_dec=%u,value_hex=0x%04X,PGA_multiplier=%u,digital_vs_default=%.9f,digital_from_start=%.9f,check_reference_over_measured=%.9f\n",
        gainNames[c],0x61U+c*4,code,code,voltagePga,double(code)/52800.0,fromStart,
        reference/calibration.measured[c].mean());
    }
    done("calibrate",true);return;}
  if(calibration.updates>=MAX_UPDATES){abortCalibration("maximum updates reached");return;}
  for(unsigned c=0;c<3;++c)if(selected(c))adjust.values[c*4]=next[c];
  if(!adjust.commit(meter)){abortCalibration("gain block write/checksum failed");return;}
  ++calibration.updates;calibration.reference=Window();
  for(unsigned c=0;c<3;++c)if(selected(c)){calibration.measured[c]=Window();calibration.ratio[c]=Window();}
  calibration.next=millis()+1000; // Allow fresh RMS values after each adjustment.
}
// Export a qualified waveform or an explicitly diagnostic-only raw capture.
void exportWave(bool diagnosticOnly=false){
  const char *completion=diagnosticOnly?"raw_wave":"wave";
  if(!haveCapture||(!diagnosticOnly&&!haveCheck)||fault||previewCount!=PREVIEW){done(completion,false);return;}
  if(diagnosticOnly)Serial.println("TC_EXPORT,diagnostic_only=1,calibration_qualified=0,units=raw_counts");
  Serial.printf("DMA,voltage,4,%lu,32,%u,%u,%u,%u,%u,%.3f,%.3f,%u,0,0,0,%d,%d\n",
    (unsigned long)sclk(4),voltageMask(),lastStats.frames,lastStats.expected,lastStats.shorts,lastStats.pad_errors,
    lastStats.fps(),lastStats.kbps(),lastStats.bytes,lastStats.ok,lastStats.restored);
  Serial.printf("WAVE_BEGIN,%u,4,%u,8000\n",voltageMask(),previewCount);
  for(unsigned n=0;n<previewCount;++n){Serial.printf("WAVE,%u",n);for(unsigned c=0;c<3;++c)if(selected(c))Serial.printf(",%ld",long(voltage[c][n]));Serial.println("");}
  Serial.println("WAVE_END");done(completion,true);
}
/*
 * Dump the registers needed for the before/prepared/calibrated cross-reference.
 * Defaults are datasheet power-on values, not a claim about fitted hardware.
 * Expose power-on defaults and actual readbacks for the settings cross-reference.
 */
void registers(){
  struct Entry{uint16_t address,reset;const char *name;};
  const Entry list[]={{0x30,0x6886,"ConfigStart"},{0x33,0x0087,"MMode0"},{0x34,0x0000,"MMode1"},{0x3b,0x421c,"CS0"},
    {0x60,0x6886,"AdjStart"},{0x61,0xce40,"UgainA"},{0x63,0,"UoffsetA"},
    {0x65,0xce40,"UgainB"},{0x67,0,"UoffsetB"},{0x69,0xce40,"UgainC"},{0x6b,0,"UoffsetC"},{0x6f,0x8ebe,"CS3"}};
  bool good=ready&&!fault;
  if(good)for(const auto &entry:list){uint16_t value=0;
    if(!meter.read(entry.address,value)){good=false;break;}
    Serial.printf("TC_REGISTER,0x%04X,%s,0x%04X,0x%04X\n",entry.address,entry.name,entry.reset,value);}
  done("registers",good);
}
// Report selected channels, volatile gains, reference mode and diagnostic limits.
void report(){
  bool good=ready&&!fault;
  Serial.printf("TC_LIMITS,convergence_error_pct=%.3f,ratio_range_limit_pct=0.5,fixed_voltage_range_limit_pct=0.5,window_readings=%u,sample_interval_ms=%lu,max_gain_updates=%u,max_quality_retries=3,calibration_timeout_ms=30000,live_ttl_ms=%lu,digital_code_use_limit_pct=80,declared_adc_rms_reserve_pct=20\n",
    TARGET_ERROR*100,WINDOW_READS,(unsigned long)SAMPLE_INTERVAL_MS,MAX_UPDATES,(unsigned long)LIVE_TTL_MS);
  Serial.printf("TC_REPORT,profile=%s,version=%s,prepared=%d,calibrated=%d,fault=%d,reference_V=%.6f,reference_live=%d,reference_fresh=%d,maxline_V=%.3f,declared_max_adc_mVrms=%.3f,selected_voltage_channels=%u\n",
    profile,TOOL_VERSION,prepared,calibrated,fault,referenceV,liveReference,refValid(),maximumMains,declaredAdcMv,selectedPhases);
  for(unsigned c=0;c<3;++c)if(selected(c)){double v=0;bool read=ready&&!fault&&readVoltage(c,v);good=good&&read;
    Serial.printf("TC_VOLTAGE,V%u,Ugain=%u,measured_V=%.6f\n",c+1,prepared?adjust.values[c*4]:0,read?v:NAN);
    if(haveCheck&&captureReference>0&&lastWave[c].rms>0)
      Serial.printf("TC_RAW_SCALE,V%u,V_per_count=%.12g,reference_at_capture_V=%.6f,reference_not_synchronized=1\n",c+1,captureReference/lastWave[c].rms,captureReference);
  }
  done("report",good);
}
// Accept a complete finite numeric token; reject partial parses and NaN/Infinity.
bool number(const String &s,double &x){char *end=nullptr;x=strtod(s.c_str(),&end);return end!=s.c_str()&&!*end&&isfinite(x);}
// List the serial protocol; commands are entered in a serial tool, not PowerShell.
void help(){
  Serial.println("version | rw | registers | profile <id> | channels <V1|shared3> | pga <1|2|4> | input_checked <worst_adc_mVrms> | maxline <V>");
  Serial.println("prepare <50|60> | arm_removed | reference <V> | reference_live <V> | check | calibrate | abort | wave | raw_wave | report | restore");
  Serial.println("Select V1 or shared3; selected voltage inputs independently calibrated. PGA defaults 1x. input_checked confirms physical RMS/peak/pin limits were checked.");
  Serial.println("Digital-code margin is not physical overload protection. No gain auto-ranging. No flash persistence.");
}
/*
 * Exact token counts prevent accepting partial commands or trailing junk.
 * Validate argument count, value and controller state before dispatching a command.
 */
void command(const String &line){
  String t[3];unsigned n=0;int pos=0;
  while(pos<int(line.length())){while(pos<int(line.length())&&isspace(line[pos]))++pos;if(pos==int(line.length()))break;
    if(n==3){Serial.println("TC_BAD_COMMAND");return;}int start=pos;while(pos<int(line.length())&&!isspace(line[pos]))++pos;t[n++]=line.substring(start,pos);}
  if(!n)return;const String &c=t[0];double x=0;bool arg=n==2&&number(t[1],x);
  // Reference updates remain available during calibration; stale live feeds fail closed.
  if((c=="reference"||c=="reference_live")&&arg&&mainsReference(x)){
    bool live=c=="reference_live";
    if(calibration.active&&(!live||!liveReference)){Serial.println("TC_REJECT: reference source locked during calibration");return;}
    referenceV=x;haveReference=true;liveReference=live;referenceAt=millis();
    if(live)Serial.printf("TC_REF,%.6f\n",x);else done("reference",true);return;
  }
  if(c=="abort"&&n==1){abortCalibration("operator/host abort");done("abort",true);return;}
  if(calibration.active){Serial.println("TC_REJECT: calibration active; only live reference updates or abort accepted");return;}
  if(c=="help"&&n==1){help();done("help",true);}
  else if(c=="version"&&n==1){Serial.printf("TC_VERSION,%s\n",TOOL_VERSION);done("version",true);}
  else if(c=="rw"&&n==1){bool pass=ready&&!fault&&meter.rwTest();Serial.println(pass?"DMACtrl R/W/restore PASS":"DMACtrl R/W/restore FAIL");done("rw",pass);}
  else if(c=="profile"&&n==2&&!prepared&&!snapshot&&t[1].length()<=48){
    bool good=true;for(unsigned i=0;i<t[1].length();++i)if(!isalnum(t[1][i])&&t[1][i]!='_'&&t[1][i]!='-')good=false;
    if(good){strcpy(profile,t[1].c_str());declaredAdcMv=maximumMains=0;voltagePga=1;selectedPhases=7;haveCheck=calibrated=false;
      referenceV=DEFAULT_REFERENCE_V;haveReference=mainsReference(referenceV);liveReference=false;}done("profile",good);
  }
  else if(c=="channels"&&n==2&&!prepared&&(t[1]=="V1"||t[1]=="shared3")){selectedPhases=t[1]=="V1"?1:7;haveCheck=false;done("channels",true);}
  else if(c=="pga"&&arg&&!prepared&&(x==1||x==2||x==4)){voltagePga=unsigned(x);declaredAdcMv=0;done("pga",true);}
  else if(c=="oled"&&n==1){Serial.printf("TC_OLED,present=%d,model_config=SSD1306_128x32,display_only=1\n",transformer_oled::present());transformer_oled::stage(displayStage);done("oled",true);}
  else if(c=="input_checked"&&arg&&!prepared&&inputDeclaration(x,voltagePga)){declaredAdcMv=x;done("input_checked",true);}
  else if(c=="maxline"&&arg&&!prepared&&mainsReference(x)){maximumMains=x;done("maxline",true);}
  else if(c=="prepare"&&arg&&(x==50||x==60))done("prepare",prepare(unsigned(x)));
  else if(c=="arm_removed"&&n==1){armed=ready&&!fault&&meter.armRemoved();Serial.println(armed?"ARMED: JP9 must be physically absent!":"ARM FAILED");done("arm_removed",armed);}
  else if(c=="check"&&n==1)done("check",checkWave());
  else if(c=="calibrate"&&n==1)startCalibration();
  else if(c=="wave"&&n==1)exportWave();
  /*
   * Noise-floor capture retains framing/SPI checks but never qualifies calibration.
   * Frequency/THD estimates printed by checkWave must not be trusted for noise.
   */
  else if(c=="raw_wave"&&n==1){checkWave();haveCheck=false;exportWave(true);}
  else if(c=="report"&&n==1)report();
  else if(c=="registers"&&n==1)registers();
  else if(c=="restore"&&n==1)done("restore",restoreOriginal());
  else {Serial.println("TC_REJECT: invalid command/value/state; help");done(c.c_str(),false);}
}
/* Optional display is serviced by the command loop only. No display task,
 * callback or I2C transfer can run inside the blocking DMA receive window.
 * During calibration it reuses the measured window; extra register polling is
 * limited to idle and does not feed back into calibration or THD calculations. */
void updateDisplay(){
  static uint32_t updated=0;static double lastVoltage=NAN;
  const uint32_t now=millis();if(uint32_t(now-updated)<1000)return;updated=now;
  if(!transformer_oled::present())return;
  if(calibration.active)lastVoltage=calibration.measured[0].count?calibration.measured[0].mean():NAN;
  else if(ready&&!fault){double value=0;lastVoltage=readVoltage(0,value)?value:NAN;}
  else lastVoltage=NAN;
  uint16_t gain=prepared?adjust.values[0]:0;
  if(!prepared&&ready&&!fault)meter.read(0x61,gain);
  const double difference=refValid()&&isfinite(lastVoltage)?100*(lastVoltage/referenceV-1):NAN;
  transformer_oled::draw(fault?"FAULT: see serial":displayStage,profile,TOOL_VERSION,
    refValid()?referenceV:NAN,lastVoltage,gain,voltagePga,prepared,difference,
    haveCheck&&lastWave[0].valid?lastWave[0].thd:NAN,calibration.active,
    calibration.measured[0].count,calibration.updates,calibrated);
}

// Initialise communications only; gain changes require explicit test commands.
void setup(){
  Serial.begin(115200);delay(700);ready=meter.begin(2);
  haveReference=mainsReference(DEFAULT_REFERENCE_V);
  Serial.printf("DitroniX IPEM S3-AI transformer comparison %s; ready=%d; JP9 removed, PM0/PM1 High required\n",TOOL_VERSION,ready);
  transformer_oled::begin();
  transformer_oled::stage(ready?"Ready / no test":"SPI unavailable");
  help(); // No automatic meter configuration or gain adjustment at boot.
}
// Bound serial input and advance cooperative calibration without a blocking gain loop.
void loop(){
  static String line;static bool overflow=false;
  while(Serial.available()){
    char c=Serial.read();if(c=='\r')continue;
    if(c=='\n'){if(overflow)Serial.println("TC_REJECT: input line too long");else command(line);line="";overflow=false;}
    else if(line.length()<127&&!overflow)line+=c;else overflow=true;
  }
  tickCalibration();updateDisplay();delay(2);
}
