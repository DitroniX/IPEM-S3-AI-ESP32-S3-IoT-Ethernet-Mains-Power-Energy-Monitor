/* DitroniX.net | IPEM S3-AI RS485 Bus Scanner | 0.1.0-dev.1
 * Upload one NODE and one HOST. Pins match the verified S3 interface.
 * This is the example's diagnostic protocol, not Modbus or DMX.
 */
#pragma once
#ifndef IPEM_RS485_HOST
#define IPEM_RS485_HOST 0
#endif
namespace cfg {
constexpr char VERSION[]="0.1.0-dev.1",TITLE[]="RS485 Bus Scanner";
constexpr char NODE_NAME[]="IPEM S3-AI Node";
constexpr bool HOST=IPEM_RS485_HOST;
constexpr uint8_t APP_KIND=1,LOCAL_ADDRESS=HOST?1:2,PEER_ADDRESS=2;
constexpr uint32_t DEFAULT_BAUD=115200,REPLY_MARGIN_MS=250;
/* UART1 carries the bus; UART0 remains the USB serial console. GPIO45 LOW
 * disables the line driver and enables receive. Start with the default baud.
 */
constexpr uint8_t TX=17,RX=18,ENABLE=45,HEARTBEAT=2,USER=0,RGB=48,RGB_LEVEL=8;
constexpr uint16_t ENABLE_SETTLE_US=10,TURNAROUND_US=100;
static_assert(LOCAL_ADDRESS>=1&&LOCAL_ADDRESS<=247,"Choose a diagnostic address 1-247");
}
