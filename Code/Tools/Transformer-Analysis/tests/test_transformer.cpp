/*
 * Dave Williams, DitroniX 2019-2026 | https://ditronix.net
 * IPEM S3-AI Transformer Analysis utility | package 0.1.7-dev.1
 * Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
 * Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
 * Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
 * Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
 */
/*
 * Native regression tests exercise the actual firmware controller with a fake
 * meter that resets each register block when its startup command is written.
 */
#include <cassert>
#include <iostream>
#include <fstream>
#include "transformer_compare.cpp"

void fresh(){
  fakeMillis=0;meter.reset();Serial.output.clear();Serial.input.clear();
  ready=true;armed=prepared=fault=snapshot=calibrated=false;
  liveReference=haveReference=haveCheck=haveCapture=false;declaredAdcMv=maximumMains=referenceV=0;
  voltagePga=1;selectedPhases=7;
  calibration=Calibration();originalConfig=Block();originalAdjust=Block();config=Block();adjust=Block();
}
void cmd(const char *s){command(String(s));}
void preparedTest(bool live=false){
  cmd("profile test");cmd("input_checked 400");cmd("maxline 264");cmd("prepare 50");
  assert(prepared);assert((meter.registers[0x34]&0x300)==0);
  cmd("arm_removed");cmd(live?"reference_live 240":"reference 240");cmd("check");assert(haveCheck);
}
void tick(unsigned ms,bool update=false){
  unsigned end=fakeMillis+ms;
  while(fakeMillis<end){fakeMillis+=100;if(update)cmd("reference_live 240");tickCalibration();}
}
int main(int argc,char **argv){
  uint16_t gain=0;assert(gainFor(52800,234.563,220,gain)&&gain==49522);
  assert(!gainFor(0,230,240,gain));assert(!gainFor(60000,100,240,gain));
  assert(!gainFor(1,1000,1,gain));assert(!gainFor(100,NAN,240,gain));
  assert(!mainsReference(.4));assert(!mainsReference(INFINITY));
  assert(inputDeclaration(576));assert(!inputDeclaration(577));
  assert(inputDeclaration(288,2));assert(!inputDeclaration(289,2));
  assert(inputDeclaration(144,4));assert(!inputDeclaration(145,4));
  assert(projectedMargin(.5,240,264));assert(!projectedMargin(.75,230,264));
  assert(referenceFresh(5,0xfffffff0,30));assert(!referenceFresh(50,0xfffffff0,30));
  int32_t sine[1600];
  for(unsigned i=0;i<1600;++i)sine[i]=int32_t(1000000*sin(2*MATH_PI*50*i/8000));
  auto s=analyse(sine,1600);assert(s.valid&&fabs(s.frequency-50)<.01&&s.thd<.01&&fabs(s.crest-sqrt(2.))<.001);
  for(unsigned i=0;i<1600;++i)sine[i]=int32_t(1000000*(sin(2*MATH_PI*50*i/8000)+.1*sin(2*MATH_PI*150*i/8000)));
  s=analyse(sine,1600);assert(fabs(s.thd-10)<.02);
  memset(sine,0,sizeof sine);assert(!analyse(sine,1600).valid);
  fresh();cmd("prepare 50");assert(!prepared&&!snapshot);
  fresh();auto before=meter.registers;preparedTest();
  for(int r=0x31;r<=0x3a;++r)if(r!=0x34)assert(meter.registers[r]==before[r]);
  for(int r=0x62;r<=0x6e;++r)assert(meter.registers[r]==before[r]);
  cmd("calibrate");tick(12000);assert(!calibration.active&&calibrated&&adjust.values[0]==36000);
  assert(adjust.values[4]==37000&&adjust.values[8]==38000);
  assert(Serial.output.find("TC_DONE,calibrate,PASS")!=std::string::npos);
  cmd("wave");assert(Serial.output.find("WAVE_END")!=std::string::npos);
  cmd("restore");assert(!snapshot&&!prepared&&!fault);
  for(int r=0x31;r<=0x3a;++r)assert(meter.registers[r]==before[r]);
  for(int r=0x61;r<=0x6e;++r)assert(meter.registers[r]==before[r]);
  assert(meter.registers[0x30]==before[0x30]&&meter.registers[0x60]==before[0x60]);
  fresh();preparedTest(true);cmd("calibrate");tick(4000);assert(!calibration.active&&!calibrated&&!fault&&adjust.values[0]==30000);
  fresh();preparedTest(true);cmd("calibrate");tick(12000,true);assert(calibrated&&adjust.values[0]==36000);
  // Mains variation over 0.5% is allowed when the live reference moves with it.
  fresh();preparedTest(true);cmd("calibrate");
  for(unsigned n=0;n<130;++n){fakeMillis+=100;meter.actualMains=240+2*sin(n*.1);
    char text[80];snprintf(text,sizeof text,"reference_live %.9f",meter.actualMains);cmd(text);tickCalibration();}
  assert(calibrated&&adjust.values[0]==36000);
  fresh();preparedTest();meter.failOnce=0x61;cmd("calibrate");tick(5000);
  assert(!calibration.active&&!calibrated&&!fault&&meter.registers[0x61]==30000);
  fresh();preparedTest();cmd("calibrate");tick(1000);cmd("abort");assert(!calibration.active&&!calibrated&&meter.registers[0x61]==30000);
  fresh();preparedTest();meter.amplitude=8000000;cmd("check");assert(!haveCheck);cmd("calibrate");assert(!calibration.active);
  /*
   * A non-mains periodic signal may be exported diagnostically, but cannot
   * qualify calibration; damaged frames and stale buffers still cannot export.
   */
  fresh();preparedTest();meter.waveHz=400;Serial.output.clear();cmd("raw_wave");
  assert(haveCapture&&!haveCheck&&!fault);
  assert(Serial.output.find("TC_DONE,raw_wave,PASS")!=std::string::npos);
  assert(Serial.output.find("WAVE_END")!=std::string::npos);
  cmd("calibrate");assert(!calibration.active);
  cmd("restore");assert(!haveCapture);
  Serial.output.clear();cmd("raw_wave");assert(Serial.output.find("WAVE_END")==std::string::npos);
  fresh();preparedTest();meter.shortCapture=true;Serial.output.clear();cmd("raw_wave");
  assert(fault&&!haveCapture&&!haveCheck);
  assert(Serial.output.find("WAVE_END")==std::string::npos);
  fresh();preparedTest();fakeMillis+=61000;cmd("calibrate");assert(!calibration.active);
  fresh();preparedTest();meter.actualMains=1;cmd("calibrate");tick(5000);assert(!calibrated&&meter.registers[0x61]==30000);
  fresh();preparedTest();cmd("reference nan");assert(referenceV==240);cmd("prepare 50 junk");assert(prepared);
  fresh();before=meter.registers;meter.failOnce=0x34;cmd("input_checked 400");cmd("prepare 50");
  assert(!prepared&&!snapshot&&!fault);
  for(int r=0x31;r<=0x3a;++r)assert(meter.registers[r]==before[r]);
  fresh();preparedTest();cmd("calibrate");
  for(unsigned n=0;n<50;++n){fakeMillis+=100;meter.actualMains+=1;tickCalibration();}
  assert(!calibration.active&&!calibrated&&meter.registers[0x61]==30000);
  fresh();cmd("pga 4");cmd("input_checked 145");assert(declaredAdcMv==0);
  cmd("input_checked 100");cmd("prepare 50");assert(prepared&&(meter.registers[0x34]&0x3f00)==0x2a00);
  cmd("restore");assert(!prepared&&!snapshot&&!fault);
  // AC1-only excludes floating V2/V3 and preserves their gain registers.
  fresh();cmd("profile AC1");cmd("channels V1");cmd("input_checked 200");cmd("maxline 264");cmd("prepare 50");
  uint16_t unchangedB=adjust.values[4],unchangedC=adjust.values[8];
  cmd("arm_removed");cmd("reference 240");cmd("check");assert(haveCheck&&previewCount==1600);
  cmd("calibrate");tick(12000);assert(calibrated&&adjust.values[0]==36000);
  assert(adjust.values[4]==unchangedB&&adjust.values[8]==unchangedC);
  cmd("wave");assert(Serial.output.find("WAVE_BEGIN,16,4,1600,8000")!=std::string::npos);
  // Export the actual controller's protocol for the Python parser regression.
  fresh();cmd("registers");preparedTest();cmd("registers");cmd("calibrate");tick(12000);cmd("report");cmd("registers");cmd("wave");
  assert(Serial.output.find("TC_CAL_REGISTER,name=MMode1,address=0x0034,")!=std::string::npos);
  assert(Serial.output.find("name=UgainA,address=0x0061,value_dec=36000,value_hex=0x8CA0")!=std::string::npos);
  assert(Serial.output.find("name=UgainB,address=0x0065,value_dec=37000,value_hex=0x9088")!=std::string::npos);
  assert(Serial.output.find("name=UgainC,address=0x0069,value_dec=38000,value_hex=0x9470")!=std::string::npos);
  assert(Serial.output.find("PGA_multiplier=1,digital_vs_default=")!=std::string::npos);
  if(argc>1){std::ofstream log(argv[1]);log<<Serial.output;}
  std::cout<<"PASS: calibration, protected block preservation/rollback, live-reference timeout, waveform and headroom tests\n";
}
