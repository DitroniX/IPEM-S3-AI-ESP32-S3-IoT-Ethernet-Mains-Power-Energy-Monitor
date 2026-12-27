/*
  DitroniX | IPEM S3-AI | microSD Format and Test | 0.1.0-dev.3
  Dave Williams / DitroniX | https://ditronix.net
  Guide: https://docs.ditronix.net/projects/ipem-s3-ai/MicroSD
  Code home: Code/Arduino/MicroSD_Formatting
  SPDX-License-Identifier: MIT

  Arduino ESP32 core 2.0.17, ESP-IDF 4.4 / FatFs API.
  Standalone card utility: no ATM readings, DMA capture or network.
  Optional SSD1306 I2C OLED shows warnings, confirmation and test status.
  NO automatic format. Boot opens a confirmation window, not an erase.
  Release USER, then hold it for 3 seconds within 60 seconds of reboot.
  Optional serial 'arm format' opens a new confirmation window.
  Formatting destroys the selected card volume. Back up the card first.
  GPIO0 USER also selects download mode when held during reset.
*/
#include <Arduino.h>
#include "esp32-hal-rgb-led.h"
#include "driver/spi_master.h"
#include "driver/sdspi_host.h"
#include "sdmmc_cmd.h"
#include "ff.h"
#include "diskio_impl.h"
#include "diskio_sdmmc.h"

/* Optional panel: the ACK probe finds an address, not the display model.
   Default is the demonstration's SSD1306 128x32. Select 128x64 below for
   that panel; use ENABLE_OLED=0 if another device occupies 0x3C/0x3D. */
#ifndef ENABLE_OLED
#define ENABLE_OLED 1
#endif
#if ENABLE_OLED
#include <Wire.h>
#include <GyverOLED.h>
using CardOled=GyverOLED<SSD1306_128x32,OLED_BUFFER>;
CardOled oled3C(0x3C),oled3D(0x3D);
CardOled *oled=nullptr;
#endif

/* EDITABLE BOARD SETTINGS. Use exactly one card for this standalone test.
   Onboard CS=21; external J5 CS=3. Clock/data are shared with the ATM.
   Keep JP9 LOW, or the verified open-jumper LOW arrangement; never HIGH.
   All other devices remain deselected. GPIO42 is read, never driven.
   USB only, sensing/load disconnected for card preparation. */
#ifndef IPEM_CARD_CS
#define IPEM_CARD_CS 21
#endif
constexpr uint8_t CARD_CS=IPEM_CARD_CS, ATM_CS=4;
constexpr uint8_t SD_SCLK=7, SD_MISO=5, SD_MOSI=6, DMA_MODE=42;
constexpr uint8_t USER_BUTTON=0, HEARTBEAT=2, RGB=48, RGB_LEVEL=8;
constexpr spi_host_device_t CARD_HOST=SPI3_HOST;
constexpr uint32_t CARD_CLOCK_KHZ=400, ARM_MS=60000, HOLD_MS=3000;
constexpr bool ARM_ON_BOOT=true;
constexpr const char *VERSION="0.1.0-dev.3";

enum Indicator { READY, ARMED, FORMATTING, TESTING, PASSED, FAILED };
volatile Indicator indicator=READY;
volatile uint8_t holdPercent=0;
volatile uint32_t reportedMB=0, verifiedBytes=0;
sdmmc_card_t card{};
FATFS filesystem{};
char drivePath[4]{};
bool cardReady=false, mounted=false, armed=false, released=false;
uint32_t armedAt=0, holdAt=0;
bool holding=false;
String command;
bool inputOverflow=false;

void startDisplay() {
#if ENABLE_OLED
  Wire.begin(8,9);
  Wire.setClock(100000);
  Wire.setTimeOut(20);
  for(uint8_t address:{(uint8_t)0x3C,(uint8_t)0x3D}) {
    Wire.beginTransmission(address);
    if(Wire.endTransmission()==0){oled=address==0x3C?&oled3C:&oled3D;break;}
  }
  if(oled){oled->init(8,9);oled->setContrast(48);oled->setScale(1);}
#endif
}

/* The indicator task alone updates the optional display after startup.
   The moving formatting marker is activity, not a claimed percentage.
   The USER bar is actual hold time; verification reports compared bytes. */
void drawDisplay(Indicator state,uint32_t now) {
#if ENABLE_OLED
  if(!oled)return;
  oled->clear();oled->setCursor(0,0);oled->print("IPEM S3-AI MicroSD");
  oled->setCursor(0,1);
  switch(state) {
    case READY:oled->print("Card ");oled->print(reportedMB);oled->print(" MB");break;
    case ARMED:oled->print("ERASE CARD! USER 3s");break;
    case FORMATTING:oled->print("Formatting FAT32");break;
    case TESTING:oled->print("Verify ");oled->print(verifiedBytes);oled->print(" B");break;
    case PASSED:oled->print("Read/write PASS");break;
    case FAILED:oled->print("FAIL: see serial");break;
  }
  oled->setCursor(0,2);
  if(state==ARMED) {
    uint32_t elapsed=now-armedAt;
    oled->print("USER 3s | ");oled->print(elapsed>=ARM_MS?0:(ARM_MS-elapsed+999)/1000);oled->print("s left");
  }
  else if(state==FORMATTING || state==TESTING)oled->print("Keep power/card in");
  else oled->print("Serial:115200 ");
  oled->rect(0,25,127,31,OLED_STROKE);
  int width=state==ARMED?(int)holdPercent*125/100:(state==PASSED?125:0);
  if(width>0)oled->rect(1,26,width,30,OLED_FILL);
  if(state==FORMATTING || state==TESTING){int x=2+(now/120)%120;oled->rect(x,26,x+3,30,OLED_FILL);}
  oled->update();
#endif
}

/* A separate lightweight task keeps the heartbeat alive while FatFs blocks.
   Only this task writes the RGB, avoiding competing RMT transmissions.
   Dim brightness 8/255; colour is also explained over the serial terminal. */
void indicators(void *) {
  pinMode(HEARTBEAT,OUTPUT);
  uint32_t lastDisplay=0;
  for (;;) {
    uint32_t now=millis();
    digitalWrite(HEARTBEAT,(now%2000<45)?LOW:HIGH);
    uint8_t r=0,g=0,b=0;
    switch(indicator) {
      case READY: b=(now%2000<80)?RGB_LEVEL:0; break;
      case ARMED: r=RGB_LEVEL;g=RGB_LEVEL/2;break;
      case FORMATTING: if(now%400<200){r=RGB_LEVEL;g=RGB_LEVEL/2;}break;
      case TESTING:g=RGB_LEVEL;b=RGB_LEVEL;break;
      case PASSED:g=(now%2000<300)?RGB_LEVEL:0;break;
      case FAILED:r=(now%1000<300)?RGB_LEVEL:0;break;
    }
    neopixelWrite(RGB,r,g,b);
    if((uint32_t)(now-lastDisplay)>=200){drawDisplay(indicator,now);lastDisplay=now;}
    vTaskDelay(pdMS_TO_TICKS(25));
  }
}

void fail(const char *operation,int code) {
  armed=false;holding=false;indicator=FAILED;
  Serial.printf("FAIL: %s, code=%d. No automatic retry or format.\n",operation,code);
}

/* Mounting only reads the existing volume. No format-on-mount-failure path.
   Direct FatFs access keeps the exact registered physical drive explicit;
   this utility never guesses drive 0 and does not use internal flash. */
bool mountCard() {
  FRESULT fr=f_mount(&filesystem,drivePath,1);
  mounted=(fr==FR_OK);
  Serial.printf("Mount result=%d (0=OK, 13=no compatible FAT filesystem).\n",fr);
  return mounted;
}

void cardInfo() {
  Serial.printf("Version %s | selected CS=%u | SPI clock=%lu kHz\n",VERSION,CARD_CS,(unsigned long)CARD_CLOCK_KHZ);
  if(!cardReady){Serial.println("Card not initialized; formatting is unavailable.");return;}
  Serial.printf("Card %.5s | sectors=%llu | sector bytes=%lu | reported bytes=%llu\n",
    card.cid.name,(unsigned long long)card.csd.capacity,(unsigned long)card.csd.sector_size,
    (unsigned long long)card.csd.capacity*card.csd.sector_size);
  Serial.printf("Mounted=%d | FAT type=%u (3=FAT32)\n",mounted,mounted?filesystem.fs_type:0);
}

/* Verify a NEW 4 KiB file against a reproducible byte pattern; keep the file.
   FA_CREATE_NEW prevents overwriting a pre-existing file. This is a small
   functional check, not a full-capacity, counterfeit-card or endurance test. */
bool testCard() {
  if(!cardReady || (!mounted && !mountCard()))return false;
  indicator=TESTING;
  verifiedBytes=0;
  char filename[32];
  snprintf(filename,sizeof(filename),"%sT%07lX.BIN",drivePath,(unsigned long)(esp_random()&0x0fffffff));
  FIL file{};
  FRESULT fr=f_open(&file,filename,FA_WRITE|FA_CREATE_NEW);
  if(fr!=FR_OK){fail("create new test file",fr);return false;}
  uint8_t block[512];
  bool good=true;
  for(unsigned n=0;n<8 && good;n++) {
    for(unsigned i=0;i<sizeof(block);i++)block[i]=(uint8_t)(i*37+n*11);
    UINT count=0;
    fr=f_write(&file,block,sizeof(block),&count);
    good=(fr==FR_OK && count==sizeof(block));
  }
  if(good)good=(f_sync(&file)==FR_OK);
  FRESULT closed=f_close(&file);
  good=good && closed==FR_OK;
  if(!good){fail("write/flush/close test file",fr);return false;}
  fr=f_open(&file,filename,FA_READ);
  if(fr!=FR_OK){fail("reopen test file",fr);return false;}
  good=(f_size(&file)==4096);
  for(unsigned n=0;n<8 && good;n++) {
    UINT count=0;
    fr=f_read(&file,block,sizeof(block),&count);
    good=(fr==FR_OK && count==sizeof(block));
    for(unsigned i=0;i<sizeof(block) && good;i++)good=(block[i]==(uint8_t)(i*37+n*11));
    if(good)verifiedBytes=(n+1)*sizeof(block);
  }
  closed=f_close(&file);
  good=good && closed==FR_OK;
  indicator=good?PASSED:FAILED;
  Serial.printf("TEST %s: %s, 4096 bytes, file retained.\n",good?"PASS":"FAIL",filename);
  return good;
}

/* Destructive path, called ONLY after serial arming plus a fresh USER hold.
   FM_FAT32 requests FAT32 explicitly; allocation-unit size 0 lets FatFs
   choose. It may fail for unsuitable media/layout. Never fall back to
   formatting another drive or filesystem, and never assume a failure left
   old contents intact. This uses the pinned IDF 4.4 f_mkfs signature. */
void formatCard() {
  armed=false;holding=false;
  if(!cardReady || digitalRead(DMA_MODE)==HIGH){fail("card/mode guard",-1);return;}
  indicator=FORMATTING;
  Serial.println("FORMATTING selected card volume as FAT32. Do not remove power/card.");
  FRESULT fr=f_mount(nullptr,drivePath,0);
  mounted=false;
  if(fr!=FR_OK){fail("unmount before format",fr);return;}
  alignas(4) static uint8_t work[4096];
  fr=f_mkfs(drivePath,FM_FAT32,0,work,sizeof(work));
  if(fr!=FR_OK){fail("FAT32 format; contents may already be lost",fr);return;}
  if(!mountCard()){fail("mount after format",-1);return;}
  if(filesystem.fs_type!=FS_FAT32){fail("expected FAT32 filesystem",filesystem.fs_type);return;}
  Serial.println("FORMAT PASS: FAT32 mounted. Starting read/write verification.");
  cardInfo();
  if(!testCard())indicator=FAILED;
}

void handleCommand(String text) {
  text.trim();
  if(text=="arm format") {
    if(!cardReady || digitalRead(DMA_MODE)==HIGH){fail("cannot arm; card/mode guard",-1);return;}
    cardInfo();
    Serial.println("WARNING: formatting ERASES the selected card volume. Back up first.");
    Serial.println("Release USER, then hold USER for 3 seconds within 60 seconds. Reset is not USER.");
    Serial.println("Send cancel to disarm. Do not change cards while powered.");
    armed=true;released=false;holding=false;holdPercent=0;armedAt=millis();indicator=ARMED;
  } else {
    armed=false;holding=false;
    if(text=="test"){if(!testCard())indicator=FAILED;}
    else if(text=="info")cardInfo();
    else Serial.println("Commands: info | test | arm format | cancel | help. Formatting needs USER hold.");
    if(indicator==ARMED)indicator=READY;
  }
}

void setup() {
  const uint32_t bootStarted=millis();
  Serial.begin(115200);
  command.reserve(96);
  pinMode(USER_BUTTON,INPUT_PULLUP);
  pinMode(DMA_MODE,INPUT_PULLDOWN);
  startDisplay();
  if(xTaskCreate(indicators,"card-leds",4096,nullptr,1,nullptr)!=pdPASS) {
    Serial.println("STOP: indicator task unavailable; restart required.");return;
  }
  delay(400);
  Serial.printf("\nDitroniX IPEM S3-AI microSD Format and Test %s\n",VERSION);
  Serial.println("Startup never formats. info / test / arm format / cancel / help; 115200 baud.");
  if(CARD_CS!=21 && CARD_CS!=3){fail("unsupported chip select",CARD_CS);return;}
  for(uint8_t cs:{ATM_CS,(uint8_t)21,(uint8_t)3}){digitalWrite(cs,HIGH);pinMode(cs,OUTPUT);}
  if(digitalRead(DMA_MODE)==HIGH){fail("JP9/DMA must be LOW before SD access",-1);return;}
  spi_bus_config_t bus{};
  bus.mosi_io_num=SD_MOSI;bus.miso_io_num=SD_MISO;bus.sclk_io_num=SD_SCLK;
  bus.quadwp_io_num=-1;bus.quadhd_io_num=-1;bus.data4_io_num=-1;bus.data5_io_num=-1;
  bus.data6_io_num=-1;bus.data7_io_num=-1;bus.max_transfer_sz=4096;
  esp_err_t err=spi_bus_initialize(CARD_HOST,&bus,SPI_DMA_CH_AUTO);
  if(err!=ESP_OK){fail("SPI bus init",err);return;}
  sdmmc_host_t host=SDSPI_HOST_DEFAULT();host.max_freq_khz=CARD_CLOCK_KHZ;
  sdspi_device_config_t device=SDSPI_DEVICE_CONFIG_DEFAULT();device.host_id=CARD_HOST;device.gpio_cs=(gpio_num_t)CARD_CS;
  sdspi_dev_handle_t handle;
  err=sdspi_host_init_device(&device,&handle);
  if(err!=ESP_OK){fail("SD SPI device init",err);return;}
  host.slot=handle;
  err=sdmmc_card_init(&host,&card);
  if(err!=ESP_OK){fail("SD card init",err);return;}
  BYTE pdrv=FF_DRV_NOT_USED;
  err=ff_diskio_get_drive(&pdrv);
  if(err!=ESP_OK){fail("allocate card drive",err);return;}
  ff_diskio_register_sdmmc(pdrv,&card);
  snprintf(drivePath,sizeof(drivePath),"%u:",pdrv);
  cardReady=true;
  reportedMB=(uint64_t)card.csd.capacity*card.csd.sector_size/1000000;
  mountCard();
  cardInfo();
  /* Boot arms the confirmation ONLY after identifying the selected card.
     The deadline remains measured from setup entry, so card startup time
     consumes part of the 60 seconds. No button press means no format.
     Keep USER released at reset; GPIO0 LOW during reset selects download. */
  if(ARM_ON_BOOT) {
    handleCommand("arm format");
    armedAt=bootStarted;
    Serial.println("Boot window: 60 seconds from reboot; no serial command required.");
  }
}

void loop() {
  /* Bounded, nonblocking serial input. Any overflow cancels arming.
     The button must be released AFTER arming and held freshly; boot-time
     presses cannot confirm formatting. Debouncing is implicit in the
     uninterrupted 3-second hold. Time comparisons tolerate millis wrap. */
  while(Serial.available()) {
    char ch=(char)Serial.read();
    if(ch=='\n' || ch=='\r') {
      if(!inputOverflow && command.length())handleCommand(command);
      command="";inputOverflow=false;
    } else if(!inputOverflow) {
      if(command.length()<95)command+=ch;
      else{command="";inputOverflow=true;armed=false;holding=false;indicator=READY;Serial.println("Input too long; disarmed.");}
    }
  }
  if(armed) {
    uint32_t now=millis();
    if((uint32_t)(now-armedAt)>=ARM_MS){armed=false;holding=false;indicator=READY;Serial.println("Confirmation expired; no format.");}
    else if(digitalRead(USER_BUTTON)==HIGH){released=true;holding=false;holdPercent=0;}
    else if(released) {
      if(!holding){holding=true;holdAt=now;}
      else {holdPercent=min((uint32_t)100,(uint32_t)(now-holdAt)*100/HOLD_MS);if((uint32_t)(now-holdAt)>=HOLD_MS)formatCard();}
    }
  }
  delay(5);
}
