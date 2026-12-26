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
#pragma once
#include "atm_core.h"
#include <atomic>
/*
 * Bridge between ESPHome YAML actions and the shared driver. No separate
 * receive implementation is hidden here; atm_core.h owns SPI/DMA handover.
 * Corrected ESPHome build/hardware validation remains pending.
 */
namespace wip {
static ipem::Meter meter;
static bool ready=false;
static ipem::Stats stats{};
/*
 * busy prevents YAML polling/buttons from colliding with a capture task.
 * done publishes the finished stats across tasks using release/acquire ordering.
 */
static std::atomic<bool> busy{false},done{false};
/*
 * Default fixed-passive format: mask 0x3F, 3 bytes/input, divider 4.
 * The YAML sets these before starting work; do not edit them during a capture.
 */
static uint8_t cap_mask=0x3f;
static int cap_width=3,cap_div=4;
static bool armed=false;
/*
 * Nominal register-scaled readings are separate from stats.rms raw ADC counts.
 * Calibration of the connected voltage/CT sensing chain is still required.
 */
static float volts[3],amps[3],neutral,frequency;
static bool readings_ok=false;
static float register_rate=NAN,register_errors=NAN;
/*
 * Worker performs a bounded one-second capture away from the ESPHome loop.
 * Publish done only after the result is complete, then delete this worker task.
 */
static void capture_task(void*){
  stats=meter.capture(cap_mask,cap_width,cap_div,1000,armed);
  done.store(true,std::memory_order_release);
  vTaskDelete(nullptr);
}
/*
 * Single-flight launcher: claim busy atomically, copy settings, create worker.
 * 4096 is task stack bytes, not sample-buffer size. Failed task creation releases
 * busy so the user can retry; it is not reported as a successful capture.
 */
static void start_capture(uint8_t mask=0x3f,int width=3,int div=4){
  if(!ready||busy.exchange(true))return;
  done=false;cap_mask=mask;cap_width=width;cap_div=div;
  if(xTaskCreate(capture_task,"ipem_capture",4096,nullptr,2,nullptr)!=pdPASS){busy=false;}
}
/*
 * Called by a YAML interval to consume one finished result. Acquiring done
 * makes the worker-written stats visible; only then can polling resume.
 */
static bool take_capture(){
  if(!done.exchange(false,std::memory_order_acquire))return false;
  busy=false;return true;
}
/*
 * Caller must ensure the bus is idle and in register mode. Fifty read pairs
 * produce 100 transactions; rate is transactions/s, errors is failed PAIRS.
 */
static void register_benchmark(){
  if(!ready)return;
  uint32_t bad=0;auto start=esp_timer_get_time();
  for(int n=0;n<50;n++){
    uint16_t a,b;
    if(!meter.read(0x0e,a)||!meter.read(0x0f,b)||a!=b||a==0xffff)bad++;
  }
  register_rate=100e6f/(esp_timer_get_time()-start);register_errors=bad;
}
}
