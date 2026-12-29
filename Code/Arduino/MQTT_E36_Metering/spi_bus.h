/*
 * Dave Williams, DitroniX | https://ditronix.net
 * IPEM S3-AI SPI Monitor 0.1.0 | GPL-3.0; supplied AS IS.
 * Adapted for MQTT E36 Metering 0.1.0-dev.1.
 * Ordinary register SPI only. ATM remains slave; ESP32-S3 remains master.
 * Based on the DitroniX DMA suite's ordinary-SPI transaction implementation.
 * No external ATM90E36 component, SPI-slave receiver or waveform capture.
 */
#pragma once
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include <stdint.h>
#include "esp_idf_version.h"
#include <initializer_list>
namespace ipem_spi {
constexpr gpio_num_t CS=GPIO_NUM_4, SDI=GPIO_NUM_6, SDO=GPIO_NUM_5,
                     CLK=GPIO_NUM_7, DMA=GPIO_NUM_42;
constexpr spi_host_device_t HOST=SPI3_HOST;
class RegisterBus {
  spi_device_handle_t dev=nullptr;
  bool initialized=false;
public:
  uint32_t transactions=0, transport_errors=0;
  int requested_hz=50000, actual_khz=0;
  /* Start slowly, verify the mode pin, then configure metering. GPIO42 stays
   * input-only: use JP9 LOW or the board's JP9-open default LOW for SPI.
   * Never drive a fixed HIGH shunt from firmware.
   */
  bool begin(){
    gpio_reset_pin(DMA);gpio_set_direction(DMA,GPIO_MODE_INPUT);
    gpio_set_pull_mode(DMA,GPIO_FLOATING);
    if(gpio_get_level(DMA))return false;
    for(auto pin:{GPIO_NUM_21,GPIO_NUM_3}){
      gpio_set_level(pin,1);gpio_set_direction(pin,GPIO_MODE_OUTPUT);
    }
    spi_bus_config_t b{};
    b.mosi_io_num=SDI;b.miso_io_num=SDO;b.sclk_io_num=CLK;
    b.quadwp_io_num=-1;b.quadhd_io_num=-1;
    b.data4_io_num=-1;b.data5_io_num=-1;b.data6_io_num=-1;b.data7_io_num=-1;
    b.max_transfer_sz=4;
    if(spi_bus_initialize(HOST,&b,SPI_DMA_DISABLED)!=ESP_OK)return false;
    initialized=true;
    gpio_set_level(CS,1);gpio_set_direction(CS,GPIO_MODE_OUTPUT);
    return speed(50000);
  }
  /* Public monitoring/test requests cover 200 kHz to 1 MHz. Initialization
   * starts more slowly before switching to the selected monitoring clock.
   * A balanced clock duty cycle preserves high/low timing margin.
   * Ethernet owns SPI2 independently. Changing SPI3 clock never changes it.
   */
  bool speed(int hz){
    if(!initialized||hz<50000||hz>1000000||gpio_get_level(DMA))return false;
    if(dev){if(spi_bus_remove_device(dev)!=ESP_OK)return false;dev=nullptr;}
    spi_device_interface_config_t d{};
    d.mode=0;d.clock_speed_hz=hz;d.duty_cycle_pos=128;d.spics_io_num=-1;d.queue_size=1;
    if(spi_bus_add_device(HOST,&d,&dev)!=ESP_OK)return false;
    requested_hz=hz;
#if ESP_IDF_VERSION_MAJOR>=5
    return spi_device_get_actual_freq(dev,&actual_khz)==ESP_OK;
#else
    actual_khz=spi_get_actual_clock(80000000,hz,128)/1000;
    return actual_khz>0;
#endif
  }
  bool xfer(uint16_t reg,uint16_t val,uint16_t &rx,bool rd){
    if(!dev||gpio_get_level(DMA))return false;
    spi_transaction_t t{};t.flags=SPI_TRANS_USE_TXDATA|SPI_TRANS_USE_RXDATA;t.length=32;
    uint16_t a=(reg&0x3ff)|(rd?0x8000:0);
    t.tx_data[0]=a>>8;t.tx_data[1]=a;t.tx_data[2]=val>>8;t.tx_data[3]=val;
    // Timing is in microseconds; keep these setup/hold gaps when adapting SPI code.
    gpio_set_level(CS,0);esp_rom_delay_us(4);
    esp_err_t err=spi_device_polling_transmit(dev,&t);
    esp_rom_delay_us(4);gpio_set_level(CS,1);esp_rom_delay_us(4);
    ++transactions;if(err!=ESP_OK)++transport_errors;
    rx=uint16_t(t.rx_data[2]<<8)|t.rx_data[3];return err==ESP_OK;
  }

  bool read(uint16_t reg,uint16_t &value){return xfer(reg,0,value,true);}
  bool write(uint16_t reg,uint16_t value){uint16_t ignored;return xfer(reg,value,ignored,false);}
  bool checked(uint16_t reg,uint16_t value){uint16_t got;return write(reg,value)&&read(reg,got)&&got==value;}
};
}
