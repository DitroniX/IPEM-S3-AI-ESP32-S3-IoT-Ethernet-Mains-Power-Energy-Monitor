/* DitroniX.net | IPEM S3-AI BLE Scanner | editable settings and verified pins. */
#pragma once
namespace cfg {
constexpr char VERSION[]="0.1.0-dev.1";
constexpr uint32_t SCAN_SECONDS=3,PERIOD_MS=10000;
/* Passive scanning listens. Active scanning also requests scan-response data;
 * it can reveal additional names/services but still does not connect or pair.
 */
constexpr bool ACTIVE_SCAN=false,SHOW_ADDRESSES=false;
constexpr uint8_t HEARTBEAT=2,USER=0,RGB=48,RGB_LEVEL=8;
static_assert(SCAN_SECONDS>0&&PERIOD_MS>=SCAN_SECONDS*1000u,"Period must cover the scan duration");
}
