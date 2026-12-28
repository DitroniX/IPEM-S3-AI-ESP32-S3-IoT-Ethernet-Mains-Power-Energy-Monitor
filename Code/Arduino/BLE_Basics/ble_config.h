/* DitroniX.net | IPEM S3-AI BLE Basics | 0.1.0-dev.1
 * Compile one central and one peripheral. The role is a build-time choice.
 */
#pragma once
#ifndef IPEM_BLE_CENTRAL
#define IPEM_BLE_CENTRAL 0
#endif
#ifndef IPEM_BLE_INTERVAL_MS
#define IPEM_BLE_INTERVAL_MS 5000
#endif
namespace cfg {
constexpr char VERSION[]="0.1.0-dev.1";
/* All three UUIDs must match on both boards. Give your own product its own
 * UUIDs; these identify this diagnostic exercise and provide no authentication.
 */
constexpr char SERVICE[]="c4b30b10-e4eb-4cbc-a203-5e62e44e6301";
constexpr char RX[]="c4b30b11-e4eb-4cbc-a203-5e62e44e6301";
constexpr char TX[]="c4b30b12-e4eb-4cbc-a203-5e62e44e6301";
constexpr uint32_t INTERVAL_MS=IPEM_BLE_INTERVAL_MS,REPLY_TIMEOUT_MS=3000,SCAN_RETRY_MS=5000;
static_assert(INTERVAL_MS>=20,"Keep at least 20 ms between diagnostic requests");
constexpr uint8_t HEARTBEAT=2,RGB=48,RGB_LEVEL=8;
}
