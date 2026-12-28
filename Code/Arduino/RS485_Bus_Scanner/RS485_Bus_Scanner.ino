/*
  DitroniX | IPEM S3-AI | RS485 Bus Scanner | 0.1.0-dev.1
  Dave Williams / DitroniX | https://ditronix.net | SPDX-License-Identifier: MIT
  https://docs.ditronix.net/projects/ipem-s3-ai/RS485-Interface-and-Termination

  Standalone Arduino sketch with optional pinned PlatformIO builds.
  rs485_config.h selects host/node, address, pins and timing.
  rs485_app.h implements the commented application; wire_format.h documents
  its addressed, numbered COBS/CRC32 diagnostic frames. This is not DMX/Modbus.
  No ATM90E36A, DMA, network or external equipment control is used.
  USER/status heartbeat and dim RGB indicate activity; see README for details.
*/
#include <Arduino.h>
#include "rs485_app.h"
void setup(){demo::begin();}
void loop(){demo::service();}
