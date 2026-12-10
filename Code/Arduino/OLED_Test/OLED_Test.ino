/*
  Dave Williams, DitroniX 2019-2026 (ditronix.net)
  IPEM S3-AI standalone OLED test.

  Select ESP32S3 Dev Module and open the Serial Monitor at 115200 baud.
  Connect the 3.3 V I2C OLED to SDA GP8, SCL GP9 and board ground.
  At reset, all pixels should light for four seconds, followed by test text.

  Distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND.
*/

#include <Arduino.h>
#include <Wire.h>
#include <GyverOLED.h>

namespace
{
constexpr uint8_t OledSda = 8;
constexpr uint8_t OledScl = 9;
constexpr uint32_t I2cClockHz = 100000;
constexpr unsigned long OledPowerUpMs = 1200;
constexpr uint8_t OledAddresses[] = {0x3C, 0x3D};

// Use a command-stream control byte and verify each I2C transaction.
bool sendCommands(uint8_t address, const uint8_t *commands, size_t size)
{
  for (unsigned attempt = 0; attempt < 3; ++attempt)
  {
    Wire.beginTransmission(address);
    Wire.write(0x00);
    const size_t queued = Wire.write(commands, size);
    const uint8_t result = Wire.endTransmission();
    if (queued == size && result == 0)
      return true;
    delay(2);
  }
  return false;
}

bool oledResponds(uint8_t address)
{
  for (unsigned attempt = 0; attempt < 3; ++attempt)
  {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0)
      return true;
    delay(2);
  }
  return false;
}
}

void setup()
{
  Serial.begin(115200);
  delay(OledPowerUpMs); // Allow the OLED supply to settle before sending commands.

  if (!Wire.begin(OledSda, OledScl, I2cClockHz))
  {
    Serial.println("FAIL - could not initialize I2C on GP8/GP9");
    return;
  }

  for (const uint8_t address : OledAddresses)
  {
    if (!oledResponds(address))
      continue;

    // Configure panel geometry with the display off. Use vertical addressing
    // to match the buffered GyverOLED renderer that sends the text below.
    const uint8_t init[] = {
        0xAE,             // Display off while programming the panel.
        0xD5, 0x80,       // Display clock.
        0xA8, 0x1F,       // 32-row multiplex.
        0xD3, 0x00, 0x40, // Zero offset and start line.
        0x8D, 0x14,       // Enable the internal charge pump.
        0x20, 0x01,       // Vertical display-RAM addressing.
        0xA1, 0xC8,       // Segment remap and COM scan direction.
        0xDA, 0x02,       // COM configuration for 128x32.
        0x81, 0x20,       // Low contrast for the all-pixels test.
        0xD9, 0xF1,       // Precharge for the internal charge pump.
        0xDB, 0x40,       // VCOMH deselect level.
        0x2E, 0xA6        // Disable scroll and select normal polarity.
    };
    const uint8_t allPixelsOn[] = {0xA5, 0xAF};
    if (!sendCommands(address, init, sizeof(init)) ||
        !sendCommands(address, allPixelsOn, sizeof(allPixelsOn)))
    {
      Serial.println("FAIL - SSD1306 initialization or display-on command rejected");
      return;
    }

    Serial.printf("OLED 0x%02X acknowledged. All pixels on for 4 seconds.\n",
                  static_cast<unsigned>(address));
    delay(4000);

    // Keep the panel on and switch to RAM only after the text has been sent.
    static GyverOLED<SSD1306_128x32, OLED_BUFFER> oled(address);
    oled.clear();
    oled.setScale(2);
    oled.setCursor(0, 0);
    oled.print("IPEM S3AI");
    oled.setCursor(0, 2);
    oled.print("OLED Test");
    oled.update(0, 0, 126, 31);

    const uint8_t showText[] = {0x81, 0x7F, 0xA4, 0xAF};
    if (sendCommands(address, showText, sizeof(showText)))
      Serial.println("Text mode command acknowledged. Verify text stays visible.");
    else
      Serial.println("FAIL - OLED rejected the text mode command");
    return;
  }

  Serial.println("FAIL - no OLED response at 0x3C or 0x3D");
}

void loop()
{
  // The OLED retains its frame. Do not clear, reinitialize or power-cycle it.
  delay(1000);
}
