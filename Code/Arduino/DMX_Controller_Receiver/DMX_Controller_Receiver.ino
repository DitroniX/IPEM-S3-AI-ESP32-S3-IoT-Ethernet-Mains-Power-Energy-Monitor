/*
  DitroniX | IPEM S3-AI | DMX Audio and Lighting Controller / Receiver | 0.1.1-dev.1
  Dave Williams / DitroniX | https://ditronix.net | SPDX-License-Identifier: MIT
  https://docs.ditronix.net/projects/ipem-s3-ai/DMX-Lighting-Control

  Ordinary DMX carries audio/lighting EQUIPMENT CONTROL, not audio samples.
  This demo maps three DMX slots to the peer board RGB.
  The commented application is in dmx_app.h; user settings are in dmx_config.h.
  Uses pinned esp_dmx4.1.0 for baud, break/MAB and direction handling.
  RX idle pull-up is configured explicitly; see README and version notes.
  Throughput fixture patterns/CRC are application data, not native DMX checksums.
  Open this .ino in Arduino IDE; PlatformIO configuration is optional.
*/
#include <Arduino.h>
#include "dmx_app.h"
void setup(){demo::begin();}
void loop(){demo::service();}
