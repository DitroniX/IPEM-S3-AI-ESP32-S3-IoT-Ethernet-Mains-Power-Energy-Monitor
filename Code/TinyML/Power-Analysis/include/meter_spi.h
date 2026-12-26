/* Dave Williams, DitroniX | https://ditronix.net
 * Ordinary ATM90E36A SPI register access on SPI3. No DMA role changes.
 * Read-only acquisition preserves the existing E36 configuration. GPIO42
 * remains an input with a pull-down; never attempt to override a High shunt.
 * Source: validated DitroniX Transformer-Analysis SPI transaction sequence.
 */
#pragma once
#include "board_config.h"
#include "power_math.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_rom_sys.h"
namespace power {
struct Reading {
  float voltage[3]={},current[3]={},frequency=0;bool valid=false;uint32_t at=0;
  uint16_t voltageHigh[3]={},voltageLow[3]={},currentHigh[3]={},currentLow[3]={},frequencyRaw=0;
};
class Meter {
  spi_device_handle_t dev=nullptr;
public:
  bool ready=false;
  uint32_t transfers=0,echoMismatches=0,rmsRetries=0;
  uint16_t failedAddress=0,failedValue=0,failedEcho=0;
  bool begin(){
    gpio_set_direction(gpio_num_t(board::ATM_DMA),GPIO_MODE_INPUT);
    gpio_set_pull_mode(gpio_num_t(board::ATM_DMA),GPIO_PULLDOWN_ONLY);
    delayMicroseconds(100);
    if(digitalRead(board::ATM_DMA))return false;
    /* Check the bus role before enabling even CS as an ESP output. In fixed
       DMA mode the E36 can drive CS, so configuring it first would contend. */
    for(auto pin:{board::SD_CS,board::PANEL_SD_CS,board::ATM_CS}){digitalWrite(pin,HIGH);pinMode(pin,OUTPUT);}
    spi_bus_config_t b{};b.mosi_io_num=board::ATM_MOSI;b.miso_io_num=board::ATM_MISO;b.sclk_io_num=board::ATM_CLK;
    b.quadwp_io_num=-1;b.quadhd_io_num=-1;b.data4_io_num=-1;b.data5_io_num=-1;b.data6_io_num=-1;b.data7_io_num=-1;b.max_transfer_sz=4;
    if(spi_bus_initialize(SPI3_HOST,&b,SPI_DMA_DISABLED)!=ESP_OK)return false;
    spi_device_interface_config_t d{};d.mode=0;d.clock_speed_hz=50000;d.spics_io_num=-1;d.queue_size=1;
    if(spi_bus_add_device(SPI3_HOST,&d,&dev)!=ESP_OK){spi_bus_free(SPI3_HOST);return false;}
    uint16_t first=0,echo=0;
    ready=read(0x33,first)&&first!=0&&first!=0xffff&&read(0x0f,echo)&&echo==first;
    return ready;
  }
  bool transfer(uint16_t address,uint16_t &value){
    if(!dev||digitalRead(board::ATM_DMA))return false;
    spi_transaction_t t{};t.flags=SPI_TRANS_USE_TXDATA|SPI_TRANS_USE_RXDATA;t.length=32;
    address|=0x8000;t.tx_data[0]=address>>8;t.tx_data[1]=address;t.tx_data[2]=t.tx_data[3]=0;
    gpio_set_level(gpio_num_t(board::ATM_CS),0);esp_rom_delay_us(4);
    const auto err=spi_device_polling_transmit(dev,&t);
    esp_rom_delay_us(4);gpio_set_level(gpio_num_t(board::ATM_CS),1);esp_rom_delay_us(4);
    ++transfers;value=uint16_t(t.rx_data[2])<<8|t.rx_data[3];return err==ESP_OK;
  }
  /* LastSPIData (0x0F) logs the previous SPI register value. Check it directly
     after each read, before any other transaction can replace it. This rejects
     inconsistent transport data; it does not smooth or subtract input noise.
     Datasheet section 6.2.4 and application note Atmel-46104 describe this check. */
  bool read(uint16_t address,uint16_t &value){
    if(!transfer(address,value))return false;
    if(address==0x0f)return true;
    uint16_t echo=0;if(!transfer(0x0f,echo))return false;
    if(echo==value)return true;
    ++echoMismatches;failedAddress=address;failedValue=value;failedEcho=echo;return false;
  }
  /* Upper/lower/upper protects against an upper-word rollover while reading.
     Lower eight bits are reserved; a nonzero value is a framing/data error.
     Zero RMS is a legitimate no-input reading, not an SPI error. */
  bool rms(uint16_t address,double unit,float &value,uint16_t &rawHigh,uint16_t &rawLow){
    for(unsigned attempt=0;attempt<3;++attempt){uint16_t hi=0,lo=0,again=0;
      if(!read(address,hi)||!read(address+0x10,lo)||!read(address,again))return false;
      rawHigh=hi;rawLow=lo;
      if(hi==again&&hi!=0xffff&&!(lo&255)){value=rmsWord(hi,lo,unit);return true;}
      ++rmsRetries;
    }return false;
  }
  bool sample(Reading &r,float vScale,float iScale){
    r=Reading{};r.at=millis();uint16_t hz=0;
    bool okay=ready&&!digitalRead(board::ATM_DMA);
    for(unsigned phase=0;phase<3&&okay;++phase){
      okay=rms(0xd9+phase,.01,r.voltage[phase],r.voltageHigh[phase],r.voltageLow[phase])&&
           rms(0xdd+phase,.001,r.current[phase],r.currentHigh[phase],r.currentLow[phase]);
      r.voltage[phase]*=vScale;r.current[phase]*=iScale;
    }
    okay=okay&&read(0xf8,hz)&&hz!=0xffff;
    r.frequencyRaw=hz;r.frequency=hz*.01f;r.valid=okay;return okay;
  }
};
}
