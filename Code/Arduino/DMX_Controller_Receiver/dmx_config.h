/* DitroniX.net | IPEM S3-AI DMX Audio and Lighting Controller / Receiver | 0.1.0-dev.1 */
#pragma once
#ifndef IPEM_DMX_CONTROLLER
#define IPEM_DMX_CONTROLLER 0
#endif
namespace cfg {
constexpr char VERSION[]="0.1.0-dev.1",TITLE[]="DMX Audio and Lighting Controller / Receiver";
constexpr bool CONTROLLER=IPEM_DMX_CONTROLLER;
constexpr uint8_t APP_KIND=0;
constexpr uint16_t DEFAULT_SLOTS=3;
/* UART1 is the onboard, non-isolated RS485 port. USB serial is separate.
 * The DMX driver controls direction and standard framing; do not drive DE
 * manually while the driver is active. GPIO assignments match the schematic.
 */
constexpr uint8_t TX=17,RX=18,ENABLE=45,HEARTBEAT=2,USER=0,RGB=48,RGB_LEVEL=8;
}
