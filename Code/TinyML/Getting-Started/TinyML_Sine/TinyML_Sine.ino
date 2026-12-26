/*
  IPEM S3-AI | TinyML Getting Started | version 0.1.4
  Dave Williams, DitroniX | https://ditronix.net
  Guide: https://docs.ditronix.net/projects/ipem-s3-ai/TinyML-Basics
  Code: https://docs.ditronix.net/code/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/Code/TinyML/Getting-Started/

  Run an existing int8 sine model with TensorFlow Lite Micro. USB serial and
  the status/RGB LEDs and optional OLED are used: no ATM90E36A, mains, CTs,
  SPI, Wi-Fi or DMA setup.
  Train on a computer; this firmware performs inference, not training.
  The included model retains its upstream TensorFlow Authors licence/header.
  This application is provided under the repository licence (see LICENSE).
*/
#include <Arduino.h>
#include <Chirale_TensorFlowLite.h>
#include <cmath>
#include <cstdlib>
#include <cstring>
#ifndef IPEM_TINYML_HOST
#include <Wire.h>
#include <GyverOLED.h>
#endif
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "model.h"

namespace {
constexpr char kVersion[] = "0.1.4";
constexpr float kTwoPi = 6.28318530718f;

/* IPEM S3-AI rev 1.2611.104: dedicated user/status LED, GPIO2 active low.
   Pin verified against the project's Bring-Up Test BoardConfig.h.
   A short pulse every two seconds shows the main loop is alive. A faster
   pulse means the model is not ready. This is not a metering-health signal.
   Set false to disable all heartbeat pin control when adapting the example. */
constexpr bool kHeartbeatEnabled = true;
constexpr uint8_t kHeartbeatPin = 2;
constexpr uint32_t kHeartbeatPeriodMs = 2000;
constexpr uint32_t kHeartbeatOnMs = 100;

/* The board's WS2812B is on GPIO48. Arduino-ESP32 supplies neopixelWrite(),
   so no extra library is needed. Keep it dim: channel values 8 out of 255,
   and off when idle. Brief colour cues are stretched for human visibility;
   they do not delay inference or represent its actual duration. During a
   sweep, the RGB indicates the latest operation, not one slow sequence/row. */
constexpr bool kRgbEnabled = true;
constexpr uint8_t kRgbPin = 48;
constexpr uint8_t kRgbLevel = 8;
enum class VisualState { Idle, Running, Done, Error };
VisualState visual = VisualState::Idle;
uint32_t visualStarted = 0;

/* Optional display: board I2C SDA=8/SCL=9, known OLED addresses 0x3C/0x3D.
   The board's bring-up reference uses SSD1306 128x32. An I2C acknowledgement
   identifies an address, not panel dimensions or a controller type. Change
   the template to SSD1306_128x64 only for a verified different panel.
   Host tests omit the physical display driver, never the model interpreter. */
constexpr bool kOledEnabled = true;
constexpr uint8_t kOledSda=8,kOledScl=9;
uint8_t oledAddress=0;
bool displayPending=false,haveDisplayedResult=false;
float displayInput=0,displayPrediction=0,displayReference=0,displayError=0;
uint32_t displayMicros=0;
const char* displayStatus="Starting";
#ifndef IPEM_TINYML_HOST
using LessonOled = GyverOLED<SSD1306_128x32, OLED_BUFFER>;
LessonOled oled3C(0x3C),oled3D(0x3D);
LessonOled* oled=nullptr;
#endif

/* The model bytes stay in flash. The tensor arena is a separate, aligned
   working RAM buffer for tensors/intermediate results, not model storage.
   Increase it only if AllocateTensors fails after changing the model.
   This small demonstration does not need external PSRAM. */
constexpr size_t kArenaBytes = 8192;
alignas(16) uint8_t arena[kArenaBytes];
tflite::MicroInterpreter* interpreter = nullptr;
TfLiteTensor* input = nullptr;
TfLiteTensor* output = nullptr;
bool ready = false;
char command[80];
size_t commandLength = 0;
bool discardLine = false;

void initOptionalDisplay() {
#ifndef IPEM_TINYML_HOST
  if (!kOledEnabled) return;
  Wire.begin(kOledSda,kOledScl);
  Wire.setClock(100000);
  Wire.setTimeOut(20);
  for (uint8_t address : {0x3C,0x3D}) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission()==0) { oledAddress=address;break; }
  }
  if (oledAddress) {
    oled=oledAddress==0x3C ? &oled3C : &oled3D;
    oled->init(kOledSda,kOledScl);
    Wire.setClock(100000);
    Wire.setTimeOut(20);
    oled->setContrast(64);
    oled->setScale(1);
    oled->clear();
    oled->setCursor(0,0);oled->print("IPEM TinyML");
    oled->setCursor(0,1);oled->print(kVersion);
    oled->setCursor(0,2);oled->print("USB serial 115200");
    oled->setCursor(0,3);oled->print("Starting model...");
    oled->update();
  }
#endif
}

/* Refresh only after a result/status change, at most four times per second.
   Model timing excludes the I2C display work. A lost display falls back to
   serial output rather than preventing inference or trapping the main loop. */
void updateDisplay() {
#ifndef IPEM_TINYML_HOST
  static uint32_t previous=0;
  if (!oled || !displayPending || millis()-previous<250) return;
  previous=millis();
  Wire.beginTransmission(oledAddress);
  if (Wire.endTransmission()!=0) {
    oled=nullptr;oledAddress=0;
    Serial.println("oled=lost; serial output continues");return;
  }
  oled->clear();
  if (haveDisplayedResult) {
    oled->setCursor(0,0);oled->print("In:");oled->print(displayInput,3);oled->print(" rad");
    oled->setCursor(0,1);oled->print("ML:");oled->print(displayPrediction,3);oled->print(" Ref:");oled->print(displayReference,3);
    oled->setCursor(0,2);oled->print("Err:");oled->print(displayError,3);oled->print(" ");oled->print(displayMicros);oled->print("us");
  } else {
    oled->setCursor(0,0);oled->print("IPEM TinyML");
  }
  oled->setCursor(0,3);oled->print(ready ? displayStatus : "Model not ready");
  oled->update();displayPending=false;
#endif
}

void updateHeartbeat() {
  if (!kHeartbeatEnabled) return;
  const uint32_t period = ready ? kHeartbeatPeriodMs : 500;
  const bool on = millis() % period < kHeartbeatOnMs;
  static bool previous = false;
  if (on != previous) {
    digitalWrite(kHeartbeatPin, on ? LOW : HIGH);
    previous = on;
  }
}

void updateRgb() {
  if (!kRgbEnabled) return;
  uint8_t r=0,g=0,b=0;
  const uint32_t elapsed = millis() - visualStarted;
  if (!ready) r=kRgbLevel;
  else if (visual == VisualState::Running || visual == VisualState::Done) {
    if (elapsed < 150) b=kRgbLevel;
    else if (elapsed < 300 || visual == VisualState::Running) { r=kRgbLevel;g=kRgbLevel/2; }
    else if (elapsed < 650) g=kRgbLevel;
    else visual=VisualState::Idle;
  } else if (visual == VisualState::Error) {
    if (elapsed < 650) r=kRgbLevel;
    else visual=VisualState::Idle;
  }
  const uint32_t colour = (static_cast<uint32_t>(r)<<16) | (static_cast<uint32_t>(g)<<8) | b;
  static uint32_t previous = 0xffffffff;
  if (colour != previous) {
    neopixelWrite(kRgbPin,r,g,b);
    previous=colour;
  }
}

void beginVisual() { visual=VisualState::Running;visualStarted=millis();updateRgb(); }
void visualError() { visual=VisualState::Error;visualStarted=millis();updateRgb();displayStatus="Input/model error";displayPending=true; }

void help() {
  Serial.println("Commands: predict <radians> | sweep | info | version | help");
  Serial.println("Example: predict 1.57   (accepted range: 0 to 6.283185 radians)");
  Serial.println("Use Newline or Both NL & CR in the serial monitor, 115200 baud.");
}

void info() {
  Serial.printf("IPEM TinyML Sine %s | TensorFlow Lite Micro\n", kVersion);
  Serial.printf("heartbeat=%s pin=GPIO2 active_low pulse_ms=100 period_ms=%lu\n",
                kHeartbeatEnabled ? "enabled" : "disabled",
                static_cast<unsigned long>(ready ? kHeartbeatPeriodMs : 500));
  Serial.printf("rgb=%s pin=GPIO48 max_channel=%u idle=off\n",
                kRgbEnabled ? "enabled" : "disabled",static_cast<unsigned>(kRgbLevel));
  if (oledAddress) Serial.printf("oled=detected address=0x%02X configured=SSD1306_128x32 sda=8 scl=9\n",oledAddress);
  else Serial.println("oled=not_found_or_disabled; serial output continues");
  if (!ready) {
    Serial.println("ERROR: model initialization failed; reset after fixing the reported error.");
    return;
  }
  Serial.printf("model_bytes=%d arena_reserved=%u arena_used=%u\n", g_model_len,
                static_cast<unsigned>(kArenaBytes),
                static_cast<unsigned>(interpreter->arena_used_bytes()));
  Serial.printf("input=int8 scale=%.9f zero_point=%d\n", input->params.scale, input->params.zero_point);
  Serial.printf("output=int8 scale=%.9f zero_point=%d\n", output->params.scale, output->params.zero_point);
  Serial.println("No sensors sampled. Inference runs locally on the ESP32-S3.");
}

/* Convert the requested real number into the model's int8 representation.
   Rounding and saturation prevent integer overflow. Print the dequantized
   input too: the model sees that nearby value, not the exact typed decimal.
   Quantization belongs to the model; it is unrelated to ATM PGA/Ugain. */
void predict(float requested) {
  if (!ready) {
    visualError();
    Serial.println("ERROR: model not ready; use info.");
    return;
  }
  if (!std::isfinite(requested) || requested < 0 || requested > kTwoPi) {
    visualError();
    Serial.println("ERROR: enter a finite value from 0 to 6.283185 radians.");
    return;
  }
  beginVisual();
  long q = std::lround(requested / input->params.scale) + input->params.zero_point;
  const bool saturated = q < -128 || q > 127;
  if (q < -128) q = -128;
  if (q > 127) q = 127;
  input->data.int8[0] = static_cast<int8_t>(q);
  const float effective = (q - input->params.zero_point) * input->params.scale;

  /* Only Invoke is timed. Serial printing and input parsing are excluded.
     Unsigned subtraction also handles micros() wrapping. Timing depends on
     the board, clock and build; it is not a guaranteed sampling throughput. */
  const uint32_t start = micros();
  const TfLiteStatus status = interpreter->Invoke();
  const uint32_t elapsed = micros() - start;
  if (status != kTfLiteOk) {
    visualError();
    Serial.println("ERROR: Invoke failed; no prediction returned.");
    return;
  }
  const float predicted = (output->data.int8[0] - output->params.zero_point) * output->params.scale;
  const float expected = std::sin(effective);
  visual=VisualState::Done;
  displayInput=requested;displayPrediction=predicted;displayReference=expected;
  displayError=std::fabs(predicted-expected);displayMicros=elapsed;
  haveDisplayedResult=true;displayPending=true;
  displayStatus=saturated ? "Done (int8 clipped)" : "Result ready";
  Serial.printf("RESULT x=%.6f used=%.6f q=%ld predicted=%.6f sin_used=%.6f abs_error=%.6f invoke_us=%lu clipped=%s\n",
                requested, effective, q, predicted, expected, std::fabs(predicted - expected),
                static_cast<unsigned long>(elapsed), saturated ? "yes" : "no");
}

void sweep() {
  Serial.println("SWEEP: 17 synthetic inputs across one mathematical cycle; not a measured AC waveform.");
  for (int i = 0; i <= 16; ++i) predict(kTwoPi * i / 16.0f);
  Serial.println("END SWEEP");
}

/* Reject invalid text rather than converting it silently to zero. Keep a
   bounded line buffer and discard an entire overlong line, so its tail cannot
   accidentally become a second command. CRLF is accepted as well as LF. */
void execute(char* line) {
  while (*line == ' ' || *line == '\t') ++line;
  size_t n = std::strlen(line);
  while (n && (line[n-1] == ' ' || line[n-1] == '\t')) line[--n] = '\0';
  if (!*line) return;
  if (!std::strcmp(line, "help")) help();
  else if (!std::strcmp(line, "version")) Serial.println(kVersion);
  else if (!std::strcmp(line, "info")) info();
  else if (!std::strcmp(line, "sweep")) sweep();
  else if (!std::strncmp(line, "predict ", 8)) {
    char* end = nullptr;
    const float value = std::strtof(line + 8, &end);
    while (*end == ' ' || *end == '\t') ++end;
    if (end == line + 8 || *end) { visualError();Serial.println("ERROR: use predict followed by one number, e.g. predict 1.57"); }
    else predict(value);
  } else { visualError();Serial.println("ERROR: unknown command; send help."); }
}
}  // namespace

void setup() {
  if (kHeartbeatEnabled) {
    pinMode(kHeartbeatPin, OUTPUT);
    digitalWrite(kHeartbeatPin, HIGH);
  }
  if (kRgbEnabled) neopixelWrite(kRgbPin,0,0,0);
  Serial.begin(115200);
  const uint32_t waiting = millis();
  while (!Serial && millis() - waiting < 3000) delay(10);
  Serial.printf("\nIPEM TinyML Sine %s starting\n", kVersion);
  initOptionalDisplay();

  /* A model is serialized data describing operations and learned weights.
     GetModel maps that read-only data. The interpreter executes it; the
     resolver deliberately registers only the FullyConnected operation used
     here, keeping unsupported model changes visible instead of hiding them. */
  const tflite::Model* model = tflite::GetModel(g_model);
  if (model->version() != TFLITE_SCHEMA_VERSION) {
    Serial.println("ERROR: model schema does not match this library.");
    return;
  }
  static tflite::MicroMutableOpResolver<1> resolver;
  if (resolver.AddFullyConnected() != kTfLiteOk) {
    Serial.println("ERROR: cannot register FullyConnected.");
    return;
  }
  static tflite::MicroInterpreter engine(model, resolver, arena, kArenaBytes);
  interpreter = &engine;
  if (engine.AllocateTensors() != kTfLiteOk) {
    Serial.println("ERROR: AllocateTensors failed; check model operators and arena size.");
    return;
  }
  input = engine.input(0);
  output = engine.output(0);
  if (engine.inputs_size() != 1 || engine.outputs_size() != 1 ||
      input->type != kTfLiteInt8 || output->type != kTfLiteInt8 ||
      input->bytes != 1 || output->bytes != 1 ||
      !std::isfinite(input->params.scale) || !std::isfinite(output->params.scale) ||
      !(input->params.scale > 0) || !(output->params.scale > 0)) {
    Serial.println("ERROR: this application requires one scalar int8 input/output with positive scales.");
    return;
  }
  ready = true;
  displayStatus="Ready";displayPending=true;
  info();
  help();
  sweep();
}

void loop() {
  updateHeartbeat();
  updateRgb();
  updateDisplay();
  while (Serial.available()) {
    const char ch = static_cast<char>(Serial.read());
    if (ch == '\r' || ch == '\n') {
      if (!discardLine) {
        command[commandLength] = '\0';
        execute(command);
      } else { visualError();Serial.println("ERROR: command too long; line discarded."); }
      commandLength = 0;
      discardLine = false;
    } else if (!discardLine) {
      if (commandLength < sizeof(command) - 1) command[commandLength++] = ch;
      else discardLine = true;
    }
  }
  delay(2);
}
