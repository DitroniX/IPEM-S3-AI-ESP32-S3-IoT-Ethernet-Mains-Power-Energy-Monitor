/*
 * Dave Williams, DitroniX 2019-2026 (ditronix.net)
 * IPEM S3-AI | ESP32-S3 | ATM90E36A | SPI / DMA waveform examples
 * Example suite version: 0.1.0-wip.1
 * Development example: verify hardware, timing and calibration before use.
 * Website: https://ditronix.net
 * Project: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor
 * DMA source: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Code/DMA
 * DMA basics: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode
 * Examples: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples
 * Home Assistant / ESPHome: https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI
 * Repository licence and notices apply; supplied AS IS.
 */
#pragma once
#include "version.h"
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "driver/spi_slave.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// IPEM S3-AI rev 1.2611.104, ATM SPI3, Ethernet SPI2.
// POLICY 0 fixed LOW; 1 fixed HIGH passive; 2 JP9 REMOVED.
namespace ipem {
constexpr gpio_num_t CS=GPIO_NUM_4, SDI=GPIO_NUM_6, SDO=GPIO_NUM_5, CLK=GPIO_NUM_7, DMA=GPIO_NUM_42;
constexpr spi_host_device_t HOST=SPI3_HOST;
constexpr uint32_t SAMPLE_HZ=8000, SYS_HZ=16384000;
constexpr uint8_t I4=0x40,I1=0x20,V1=0x10,I2=0x08,V2=0x04,I3=0x02,V3=0x01;
constexpr uint8_t CH[7]={I4,I1,V1,I2,V2,I3,V3};
constexpr const char *NAMES[7]={"I4","I1","V1","I2","V2","I3","V3"};
inline int nch(uint8_t m){return __builtin_popcount((unsigned)m);}
inline uint32_t sclk(int div){return SYS_HZ/(2*(div+1));}
inline bool fits(uint8_t m,int w,int div){
  return m && div>=4 && div<=15 && (w==3||w==4) &&
    (uint64_t)(nch(m)*w*8+2)*SAMPLE_HZ<=sclk(div);
}
// Lab receiver budget, not an ATM datasheet limit. Leave >=15 us for rearming.
// Pair divider 13 passed; divider 14 and 6x32 at divider 4 had short frames.
inline bool receiverFits(uint8_t m,int w,int div){
  return fits(m,w,div) && uint64_t(nch(m)*w*8)*1000000ULL<=uint64_t(sclk(div))*110;
}
inline int32_t decode(const uint8_t *p){
  uint32_t v=(uint32_t(p[0])<<16)|(uint32_t(p[1])<<8)|p[2];
  return (v&0x800000)?int32_t(v)-0x1000000:int32_t(v);
}
inline void input(gpio_num_t p,bool pull=false){
  gpio_reset_pin(p); gpio_set_direction(p,GPIO_MODE_INPUT);
  gpio_set_pull_mode(p,pull?GPIO_PULLUP_ONLY:GPIO_FLOATING);
}
inline void out(gpio_num_t p,int v){
  gpio_set_level(p,v); gpio_set_direction(p,GPIO_MODE_OUTPUT); gpio_set_level(p,v);
}
struct Profile{const char *name;uint8_t mask;};
constexpr Profile PROFILES[]={{"pair",I1|V1},{"single",I1|V1|I2|I3|I4},
 {"split",I1|V1|I2|V2},{"three",I1|V1|I2|V2|I3|V3},{"neutral",I4|V1},{"all",0x7f}};
struct Stats{
  uint32_t frames=0,shorts=0,pad_errors=0,bytes=0,expected=0;
  uint64_t elapsed_us=0;
  double sum[7]={},sq[7]={};
  bool ok=false,restored=false;
  uint8_t preview[4][32]={},previewCount=0,previewLen=0;
  double rms(int i)const{
    if(!frames)return NAN; double mean=sum[i]/frames;
    double variance=sq[i]/frames-mean*mean;return sqrt(variance>0?variance:0);
  }
  double fps()const{return elapsed_us?frames*1e6/elapsed_us:0;}
  double kbps()const{return elapsed_us?bytes*8e3/elapsed_us:0;}
};
using FrameFn=void(*)(const uint8_t*,size_t,uint32_t,void*);
class Meter {
  spi_device_handle_t dev=nullptr;
  bool master=false,slave=false,blocked=false;
  bool dynamic=false; int policy=-1;
  int hz=50000;
  static constexpr int Q=12;
  // Internal DRAM, 4-byte aligned; queued descriptors must outlive driver.
  struct alignas(4) Slot{spi_slave_transaction_t t; alignas(4) uint8_t data[32];};
  Slot slots[Q]{};
  bool startMaster(int clock){
    if(blocked||slave||gpio_get_level(DMA))return false;
    if(master)stopMaster();
    if(master||blocked)return false;
    spi_bus_config_t b{}; b.mosi_io_num=SDI;b.miso_io_num=SDO;b.sclk_io_num=CLK;
    b.quadwp_io_num=-1;b.quadhd_io_num=-1;b.data4_io_num=-1;b.data5_io_num=-1;b.data6_io_num=-1;b.data7_io_num=-1;b.max_transfer_sz=32;
    if(spi_bus_initialize(HOST,&b,SPI_DMA_DISABLED)!=ESP_OK)return false;
    out(CS,1);
    spi_device_interface_config_t d{};d.mode=0;d.clock_speed_hz=clock;d.spics_io_num=-1;d.queue_size=1;
    if(spi_bus_add_device(HOST,&d,&dev)!=ESP_OK){spi_bus_free(HOST);input(CS,true);return false;}
    master=true;hz=clock;return true;
  }
  void stopMaster(){
    if(!master)return;
    if(spi_bus_remove_device(dev)!=ESP_OK||spi_bus_free(HOST)!=ESP_OK){blocked=true;return;}
    master=false;dev=nullptr;input(CS,true);input(CLK);input(SDI);input(SDO);
  }
  bool xfer(uint16_t reg,uint16_t val,uint16_t &rx,bool rd){
    if(!master||blocked||gpio_get_level(DMA))return false;
    spi_transaction_t t{};t.flags=SPI_TRANS_USE_TXDATA|SPI_TRANS_USE_RXDATA;t.length=32;
    uint16_t a=(reg&0x3ff)|(rd?0x8000:0);
    t.tx_data[0]=a>>8;t.tx_data[1]=a;t.tx_data[2]=val>>8;t.tx_data[3]=val;
    gpio_set_level(CS,0);esp_rom_delay_us(4);
    esp_err_t err=spi_device_polling_transmit(dev,&t);
    esp_rom_delay_us(4);gpio_set_level(CS,1);esp_rom_delay_us(4);
    rx=uint16_t(t.rx_data[2]<<8)|t.rx_data[3];return err==ESP_OK;
  }
  bool startSlave(bool espdma){
    if(master||blocked)return false;
    if(slave)return !espdma; // passive only; same FIFO configuration
    spi_bus_config_t b{};// Verified on the IPEM board: PIN_DIR_SEL=0 streams on ATM SDO/GPIO5.
    // SPI-slave MOSI is the ESP receive input; MISO stays disconnected.
    b.mosi_io_num=SDO;b.miso_io_num=-1;b.sclk_io_num=CLK;
    b.quadwp_io_num=-1;b.quadhd_io_num=-1;b.data4_io_num=-1;b.data5_io_num=-1;b.data6_io_num=-1;b.data7_io_num=-1;b.max_transfer_sz=32;
    spi_slave_interface_config_t s{};s.mode=0;s.spics_io_num=CS;s.queue_size=Q;
    input(SDO);input(CS,true);
    if(spi_slave_initialize(HOST,&b,&s,espdma?SPI_DMA_CH_AUTO:SPI_DMA_DISABLED)!=ESP_OK)return false;
    slave=true;return true;
  }
public:
  bool begin(int p){
    policy=p;dynamic=p==2;
    input(DMA);input(CLK);input(SDI);input(SDO);input(CS,true);
    out(GPIO_NUM_21,1);out(GPIO_NUM_3,1); // SD and expansion deselect
    // No reset or drive of DMA in passive/fixed policies.
    if(p==1)return gpio_get_level(DMA)==1;
    if(dynamic){gpio_set_pull_mode(DMA,GPIO_PULLDOWN_ONLY);esp_rom_delay_us(100);}
    if(gpio_get_level(DMA))return false;
    // GPIO42 stays input until explicitly armed in switchable build.
    return startMaster(50000);
  }
  bool armRemoved(){
    if(!dynamic||blocked||!master||gpio_get_level(DMA))return false;
    out(DMA,0);gpio_set_direction(DMA,GPIO_MODE_INPUT_OUTPUT);return gpio_get_level(DMA)==0;
  }
  bool read(uint16_t r,uint16_t &v){return xfer(r,0,v,true);}
  bool write(uint16_t r,uint16_t v){uint16_t unused;return xfer(r,v,unused,false);}
  bool checked(uint16_t r,uint16_t v){uint16_t q;return write(r,v)&&read(r,q)&&q==v;}
  bool speed(int clock){return policy!=1 && clock>=50000 && clock<=1000000 && startMaster(clock);}
  bool rwTest(){
    uint16_t save=0; if(!read(0x0e,save)||save==0xffff)return false;
    uint16_t test=(save&0xfff0)|5; if(test==save)test=(save&0xfff0)|4;
    bool pass=checked(0x0e,test); bool restore=checked(0x0e,save);
    return pass&&restore;
  }
  // Optional WIP calibration setup: leave config and adjustment groups in calibration state.
  // Not a revenue-meter configuration. Gains must be established with a reference.
  bool setupGains(uint16_t vg,uint16_t ig,bool sixty){
    if(!master||!checked(0x30,0x5678)||!checked(0x33,sixty?0x1187:0x0187)
       ||!checked(0x34,0x5555)||!checked(0x60,0x5678))return false;
    for(int a=0x61;a<=0x69;a+=4)if(!checked(a,vg)||!checked(a+1,ig))return false;
    return checked(0x6d,ig);
  }
  bool readings(float *v,float *i,float &neutral,float &freq){
    uint16_t x; for(int j=0;j<3;j++){if(!read(0xd9+j,x)||x==0xffff)return false;v[j]=x*.01f;
      if(!read(0xdd+j,x)||x==0xffff)return false;i[j]=x*.001f;}
    if(!read(0xd8,x)||x==0xffff)return false;neutral=x*.001f;
    if(!read(0xf8,x)||x==0xffff)return false;freq=x*.01f;return true;
  }
  Stats capture(uint8_t mask,int width,int div,uint32_t ms,bool armed,FrameFn fn=nullptr,void *ctx=nullptr){
    Stats st{}; bool passive=policy==1;
    if(blocked||ms<100||ms>120000)return st;
    // Passive power-on default 0x7E44: 6 channels x 24 bits, FIFO RX (18 bytes).
    if(passive){if(mask!=0x3f||width!=3||div!=4||!gpio_get_level(DMA))return st;}
    else if(!dynamic||!armed||!master||!fits(mask,width,div))return st;
    const size_t len=nch(mask)*width;
    if(len>32||!len||!receiverFits(mask,width,div))return st;
    bool espdma=(len%4==0);
    uint16_t old=0;
    if(!passive){
      if(!read(0x0e,old)||old==0xffff)return st;
      uint16_t word=(uint16_t(mask)<<9)|(width==3?0x40:0)|div;
      if(!checked(0x0e,word))return st;
      stopMaster();if(blocked)return st;
    }
    if(!startSlave(espdma)){
      if(!passive){startMaster(50000);checked(0x0e,old);}return st;
    }
    int pending=0;
    for(int n=0;n<Q;n++){
      memset(&slots[n],0,sizeof slots[n]);auto &t=slots[n].t;
      t.length=32*8;t.rx_buffer=slots[n].data;
      if(spi_slave_queue_trans(HOST,&t,0)!=ESP_OK)break;
      pending++;
    }
    if(!passive && pending)gpio_set_level(DMA,1);
    int64_t now=esp_timer_get_time(),start=now,deadline=now+ms*1000LL;
    int64_t drainDeadline=deadline+300000;
    bool timedout=false;
    while(pending){
      now=esp_timer_get_time();
      if(now>drainDeadline|| (now>start+500000 && st.frames+st.shorts==0)){timedout=true;break;}
      spi_slave_transaction_t *t=nullptr;
      auto err=spi_slave_get_trans_result(HOST,&t,pdMS_TO_TICKS(20));
      if(err==ESP_ERR_TIMEOUT)continue;
      if(err!=ESP_OK){timedout=true;break;}
      pending--;
      // Exact CS transaction length required. 32-bit word includes 8 zero pad bits.
      if(t->trans_len!=len*8){st.shorts++;}
      else{
        auto p=static_cast<const uint8_t*>(t->rx_buffer);
        if(st.previewCount<4){memcpy(st.preview[st.previewCount++],p,len);st.previewLen=len;}
        int j=0;
        for(int c=0;c<7;c++)if(mask&CH[c]){
          int32_t x=decode(p+j*width);st.sum[c]+=x;st.sq[c]+=double(x)*x;
          if(width==4 && p[j*width+3]!=0)st.pad_errors++;j++;
        }
        if(fn)fn(p,len,st.frames,ctx);
        st.frames++;st.bytes+=len;
      }
      now=esp_timer_get_time();
      if(now<deadline){
        if(spi_slave_queue_trans(HOST,t,0)!=ESP_OK){timedout=true;break;}pending++;
      }
    }
    st.elapsed_us=esp_timer_get_time()-start;
    st.expected=uint32_t((st.elapsed_us*SAMPLE_HZ+500000)/1000000);
    if(!passive){gpio_set_level(DMA,0);esp_rom_delay_us(300);}
    // Never switch bus roles with outstanding transactions. Reboot after stalled capture.
    if(timedout||pending){blocked=true;return st;}
    st.ok=st.frames>0&&st.shorts==0&&st.pad_errors==0;
    if(!passive){
      if(spi_slave_free(HOST)!=ESP_OK){blocked=true;return st;}
      slave=false; input(CS,true);input(CLK);input(SDI);input(SDO);
      st.restored=startMaster(50000)&&checked(0x0e,old);
    }
    return st;
  }
};
} // namespace ipem
