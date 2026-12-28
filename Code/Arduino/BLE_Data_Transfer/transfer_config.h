/* DitroniX.net | IPEM S3-AI BLE Data Transfer | 0.1.0-dev.1 */
#pragma once
#ifndef IPEM_TRANSFER_CENTRAL
#define IPEM_TRANSFER_CENTRAL 0
#endif
namespace cfg {
constexpr char VERSION[]="0.1.0-dev.1";
/* Separate identifiers keep this binary exercise distinct from BLE Basics. */
constexpr char SERVICE[]="c4b30b20-e4eb-4cbc-a203-5e62e44e6301";
constexpr char RX[]="c4b30b21-e4eb-4cbc-a203-5e62e44e6301";
constexpr char TX[]="c4b30b22-e4eb-4cbc-a203-5e62e44e6301";
constexpr uint32_t TRANSFER_BYTES=256u*1024u,MAX_RECEIVE_BYTES=1024u*1024u;
static_assert(TRANSFER_BYTES>0&&TRANSFER_BYTES<=MAX_RECEIVE_BYTES,"Choose a test stream up to 1 MiB");
constexpr uint8_t HEARTBEAT=2,USER=0,RGB=48,RGB_LEVEL=8;
}
