/* DitroniX.net | IPEM S3-AI MQTT Basics | editable, non-secret settings. */
#pragma once
#include <Arduino.h>
#if __has_include("mqtt_secrets.h")
#include "mqtt_secrets.h"
#else
#include "mqtt_secrets.example.h"
#endif

/* Build one transport at a time. Arduino IDE users may change these defaults;
 * the optional PlatformIO environments select them with build flags instead.
 */
#ifndef IPEM_USE_ETHERNET
#define IPEM_USE_ETHERNET 0
#endif
#ifndef IPEM_MQTT_TLS
#define IPEM_MQTT_TLS 0
#endif
#ifndef IPEM_ENABLE_RGB
#define IPEM_ENABLE_RGB 1
#endif
#if IPEM_USE_ETHERNET && IPEM_MQTT_TLS
#error "This example implements TLS for Wi-Fi only; no silent TCP fallback."
#endif

namespace cfg {
constexpr char VERSION[]="0.1.0-dev.1";
constexpr char DEVICE_NAME[]="IPEM S3-AI MQTT Demo";
constexpr char TOPIC_ROOT[]="ditronix/ipem_s3ai";
constexpr char DISCOVERY_PREFIX[]="homeassistant";
constexpr bool HOME_ASSISTANT_DISCOVERY=true;
constexpr uint32_t PUBLISH_MS=5000, RETRY_MS=5000;
constexpr uint8_t HEARTBEAT=2, USER=0, RGB=48, RGB_LEVEL=8;
constexpr uint8_t ETH_CLOCK=12, ETH_MISO=13, ETH_MOSI=11, ETH_CS=10, ETH_RESET=15;
static_assert(PUBLISH_MS>=1000,"Use at least one second between demo messages");
/* There is no ATM90E36A access in this communication starter. The JSON carries
 * real board diagnostics, not simulated voltage/current/power measurements.
 */
}
