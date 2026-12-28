/* DitroniX.net | IPEM S3-AI DMX Audio and Lighting Controller / Receiver | 0.1.1-dev.1 */
#pragma once
#ifndef IPEM_DMX_CONTROLLER
#define IPEM_DMX_CONTROLLER 0
#endif
#ifndef IPEM_DMX_RGB_STATUS
#define IPEM_DMX_RGB_STATUS 1
#endif
#ifndef IPEM_DMX_HEARTBEAT
#define IPEM_DMX_HEARTBEAT 1
#endif
namespace cfg {
constexpr char VERSION[]="0.1.1-dev.1",TITLE[]="DMX Audio and Lighting Controller / Receiver";
constexpr bool CONTROLLER=IPEM_DMX_CONTROLLER;
/* RGB output/status is optional. Throughput and monitor default it OFF.
 * The separate heartbeat is optional and does not carry protocol information.
 */
constexpr bool RGB_STATUS=IPEM_DMX_RGB_STATUS,HEARTBEAT_STATUS=IPEM_DMX_HEARTBEAT;
constexpr uint8_t APP_KIND=0;
constexpr uint16_t DEFAULT_SLOTS=3;
/* UART1 is the onboard, non-isolated RS485 port. USB serial is separate.
 * The DMX driver controls direction and standard framing; do not drive DE
 * manually while the driver is active. GPIO assignments match the schematic.
 */
constexpr uint8_t TX=17,RX=18,ENABLE=45,HEARTBEAT=2,USER=0,RGB=48,RGB_LEVEL=8;
}
