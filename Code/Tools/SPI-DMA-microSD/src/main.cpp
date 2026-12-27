/*
 * Dave Williams, DitroniX | https://ditronix.net | GPL-3.0; supplied AS IS.
 * IPEM S3-AI SPI -> DMA -> microSD example; see logger_version.h.
 * Production PCB1.2612.104: ATM and SD share SPI3; Ethernet is on SPI2.
 * Guides: https://docs.ditronix.net/projects/ipem-s3-ai/DMA-Overview
 * PRIVATE: do not publish before hardware/file-integrity validation.
 *
 * The ATM is master during DMA. SD writes require ESP-master mode: capture into
 * bounded RAM, stop DMA, verify register SPI, release that driver, mount/write SD,
 * unmount/free SD, then prove register SPI again. This is deliberately BURST
 * logging with measured gaps, not continuous or simultaneous capture and writing.
 */
#include <Arduino.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include "esp_vfs_fat.h"
#include "driver/sdspi_host.h"
#include "sdmmc_cmd.h"
#include "ff.h"
#include "diskio_sdmmc.h"
#include "atm_core.h"
#include "logger_version.h"
using namespace ipem;

/* USER SETTINGS. 200 ms at nominal8 kHz needs about1600 four-input frames.
 * Extra storage covers queued boundary frames; overflow invalidates the block.
 * Change duration/storage together and revalidate memory/timing. No PSRAM needed.
 * UART115200 is for commands and results, never raw streaming while sampling.
 */
constexpr uint32_t CAPTURE_MS=200,MAX_FRAMES=2048;
constexpr uint8_t MASK=I1|V1|I2|I3;
constexpr size_t FRAME_BYTES=16;
constexpr int DIVIDER=4,SD_CLOCK_KHZ=400;
/* Editable bring-up codes, NOT a calibration claim. Applied after SD startup
 * so a cold power cycle does not leave the meter at unrelated reset defaults.
 * Current code is common to all inputs here; calibrate for each actual CT.
 */
constexpr uint16_t VOLTAGE_GAIN=20200,CURRENT_GAIN=33500;
constexpr bool SIXTY_HZ=false;
constexpr gpio_num_t SD_CS=GPIO_NUM_21,EXT_CS=GPIO_NUM_3;
static Meter meter;
static uint8_t samples[MAX_FRAMES][FRAME_BYTES];
static uint32_t stored=0;
static bool overflow=false,ready=false,armed=false,fault=false;
static bool export_ready=false;
static bool sd_boot_checked=false;
static uint64_t previous_capture_end=0;

struct Snapshot{float v[3]{},i[3]{},neutral=0,hz=0;bool ok=false;uint64_t us=0;};
static Snapshot snapshot(){
  Snapshot s;s.us=esp_timer_get_time();
  s.ok=meter.readings(s.v,s.i,s.neutral,s.hz);return s;
}
/* Frame ownership stays with the driver. Copy immediately into bounded RAM;
 * no serial, file operations, allocation or SD clocks are allowed here.
 */
static void retain(const uint8_t *p,size_t len,uint32_t ordinal,void*){
  if(len!=FRAME_BYTES||ordinal>=MAX_FRAMES){overflow=true;return;}
  memcpy(samples[ordinal],p,FRAME_BYTES);stored=ordinal+1;
}
constexpr uint16_t CHECK_REGS[]={0x0E,0x33,0x34,0x61,0x65,0x69,0x62,0x66,0x6A,0x6D};
static bool fingerprint(uint16_t *v){
  for(size_t n=0;n<sizeof CHECK_REGS/sizeof CHECK_REGS[0];++n)
    if(!meter.read(CHECK_REGS[n],v[n]))return false;
  return true;
}
static bool matches(const uint16_t *saved){
  uint16_t v[10];return fingerprint(v)&&memcmp(v,saved,sizeof v)==0&&meter.rwTest();
}

/* Use the FAT drive associated with this exact card, not an assumed drive0.
 * Keep a1 MB reserve plus worst-case files and cluster overhead for a burst.
 */
static bool card_space(sdmmc_card_t *card,uint64_t &total,uint64_t &available,uint64_t &required){
  BYTE drive=ff_diskio_get_pdrv_card(card);if(drive==0xFF||drive>9||card->csd.sector_size!=512)return false;
  char name[]={char('0'+drive),':',0};FATFS *fs=nullptr;DWORD free_clusters=0;
  if(f_getfree(name,&free_clusters,&fs)!=FR_OK||!fs)return false;
  uint64_t cluster=uint64_t(fs->csize)*512;
  total=uint64_t(fs->n_fatent-2)*cluster;available=uint64_t(free_clusters)*cluster;
  required=1024*1024+uint64_t(MAX_FRAMES)*(FRAME_BYTES+100)+8*cluster;
  Serial.printf("SD_SPACE,total_bytes=%llu,free_bytes=%llu,required_bytes=%llu\n",
    (unsigned long long)total,(unsigned long long)available,(unsigned long long)required);
  return available>=required;
}

/* Enter SD SPI mode BEFORE any ATM register communication. A cold card can
 * respond to shared bus activity before it has entered SPI mode even with its
 * CS held high. No file write or formatting happens in this boot check.
 */
static bool initialize_card_first(){
  input(DMA);gpio_set_pull_mode(DMA,GPIO_PULLDOWN_ONLY);
  if(gpio_get_level(DMA)){Serial.println("SD_BOOT,REFUSED: GPIO42 HIGH");return false;}
  out(CS,1);out(SD_CS,1);out(EXT_CS,1);
  spi_bus_config_t bus{};bus.mosi_io_num=SDI;bus.miso_io_num=SDO;bus.sclk_io_num=CLK;
  bus.quadwp_io_num=-1;bus.quadhd_io_num=-1;bus.data4_io_num=-1;bus.data5_io_num=-1;
  bus.data6_io_num=-1;bus.data7_io_num=-1;bus.max_transfer_sz=4096;
  esp_err_t err=spi_bus_initialize(HOST,&bus,SPI_DMA_CH_AUTO);
  if(err!=ESP_OK){Serial.printf("SD_BOOT,bus=%s\n",esp_err_to_name(err));return false;}
  sdmmc_host_t host=SDSPI_HOST_DEFAULT();host.slot=HOST;host.max_freq_khz=SD_CLOCK_KHZ;
  sdspi_device_config_t slot=SDSPI_DEVICE_CONFIG_DEFAULT();slot.host_id=HOST;slot.gpio_cs=SD_CS;
  esp_vfs_fat_sdmmc_mount_config_t cfg{};cfg.format_if_mount_failed=false;cfg.max_files=5;
  sdmmc_card_t *card=nullptr;bool good=false,clean=true;
  err=esp_vfs_fat_sdspi_mount("/sdcard",&host,&slot,&cfg,&card);
  if(err==ESP_OK){
    uint64_t total=0,available=0,required=0;good=card_space(card,total,available,required);
    Serial.printf("SD_CARD,model=%.5s,sectors=%llu,sector_bytes=%lu,clock_kHz=%d\n",card->cid.name,
      (unsigned long long)card->csd.capacity,(unsigned long)card->csd.sector_size,SD_CLOCK_KHZ);
    clean=esp_vfs_fat_sdcard_unmount("/sdcard",card)==ESP_OK;
  }else Serial.printf("SD_BOOT,mount=%s; no format attempted\n",esp_err_to_name(err));
  if(spi_bus_free(HOST)!=ESP_OK)clean=false;
  out(SD_CS,1);out(EXT_CS,1);
  if(!clean){fault=true;Serial.println("FAULT,SD boot teardown failed");}
  Serial.printf("SD_BOOT,%s\n",good&&clean?"PASS":"FAIL");return good&&clean;
}

/* Exclusive filenames prevent overwriting user files. No file removal and no
 * formatting code is provided. Each run gets a new8-character FAT directory.
 */
static FILE *create_file(const char *dir,const char *name){
  char path[128];snprintf(path,sizeof path,"%s/%s",dir,name);
  /* Newlib fdopen queries descriptor flags using fcntl, which this FatFs VFS
   * does not provide. C11 fopen x mode requests exclusive creation directly.
   * The preflight also proves that re-creating CHECK.BIN is rejected.
   */
  FILE *f=fopen(path,"wbx");
  if(!f)Serial.printf("SD_IO_ERROR,stage=create,path=%s,errno=%d,%s\n",path,errno,strerror(errno));
  return f;
}
static bool close_file(FILE *f){
  if(!f)return false;
  bool ok=fflush(f)==0;
  if(!ok)Serial.printf("SD_IO_ERROR,stage=flush,errno=%d,%s\n",errno,strerror(errno));
  if(fsync(fileno(f))!=0){ok=false;Serial.printf("SD_IO_ERROR,stage=sync,errno=%d,%s\n",errno,strerror(errno));}
  if(ferror(f))ok=false;
  if(fclose(f)!=0)ok=false;
  return ok;
}
static bool read_write_probe(const char *dir){
  uint8_t expected[64],readback[64];
  for(size_t n=0;n<sizeof expected;++n)expected[n]=uint8_t(0x55^(n*17));
  FILE *f=create_file(dir,"CHECK.BIN");if(!f)return false;
  bool ok=fwrite(expected,1,sizeof expected,f)==sizeof expected;
  if(!close_file(f)||!ok)return false;
  char path[128];snprintf(path,sizeof path,"%s/CHECK.BIN",dir);f=fopen(path,"rb");if(!f)return false;
  ok=fread(readback,1,sizeof readback,f)==sizeof readback&&memcmp(expected,readback,sizeof expected)==0;
  if(fgetc(f)!=EOF||ferror(f))ok=false;
  if(fclose(f)!=0)ok=false;
  FILE *duplicate=fopen(path,"wbx");
  if(duplicate){fclose(duplicate);ok=false;}
  else if(errno!=EEXIST)ok=false;
  Serial.printf("SD_PREFLIGHT,read_write=%s\n",ok?"PASS":"FAIL");return ok;
}
static bool write_snapshot(const char *dir,const Snapshot &a,const Snapshot &b){
  FILE *f=create_file(dir,"METER.CSV");if(!f)return false;
  bool ok=fprintf(f,"stage,uptime_us,read_ok,V1_V,V2_V,V3_V,I1_A,I2_A,I3_A,I4_A,frequency_Hz\n")>0;
  const Snapshot *list[]={&a,&b};
  for(int n=0;n<2;++n){auto &s=*list[n];
    if(fprintf(f,"%s,%llu,%d,%.4f,%.4f,%.4f,%.6f,%.6f,%.6f,%.6f,%.4f\n",
      n?"after":"before",(unsigned long long)s.us,s.ok,s.v[0],s.v[1],s.v[2],s.i[0],s.i[1],s.i[2],s.neutral,s.hz)<0)ok=false;
  }
  return close_file(f)&&ok;
}
static bool write_raw(const char *dir,bool valid){
  FILE *f=create_file(dir,valid?"RAW.BIN":"REJECT.BIN");if(!f)return false;
  bool ok=fwrite(samples,FRAME_BYTES,stored,f)==stored;return close_file(f)&&ok;
}
static bool verify_raw(const char *dir,bool valid){
  char path[128];snprintf(path,sizeof path,"%s/%s",dir,valid?"RAW.BIN":"REJECT.BIN");
  FILE *f=fopen(path,"rb");if(!f)return false;
  const size_t bytes=stored*FRAME_BYTES;size_t pos=0;uint8_t chunk[512];bool ok=true;
  while(pos<bytes){size_t want=min(sizeof chunk,bytes-pos);
    if(fread(chunk,1,want,f)!=want||memcmp(chunk,reinterpret_cast<const uint8_t*>(samples)+pos,want)){ok=false;break;}
    pos+=want;
  }
  if(ok&&(fgetc(f)!=EOF||ferror(f)))ok=false;
  if(fclose(f)!=0)ok=false;return ok;
}
static bool write_wave_csv(const char *dir){
  FILE *f=create_file(dir,"WAVE.CSV");if(!f)return false;
  bool ok=fprintf(f,"accepted_frame,nominal_offset_us,I1_counts,V1_counts,I2_counts,I3_counts\n")>0;
  for(uint32_t n=0;n<stored;++n){auto p=samples[n];
    if(fprintf(f,"%lu,%lu,%ld,%ld,%ld,%ld\n",(unsigned long)n,(unsigned long)(n*125),
      (long)decode(p),(long)decode(p+4),(long)decode(p+8),(long)decode(p+12))<0){ok=false;break;}
  }
  return close_file(f)&&ok;
}
static bool verify_wave_csv(const char *dir){
  char path[128];snprintf(path,sizeof path,"%s/WAVE.CSV",dir);
  FILE *f=fopen(path,"rb");if(!f)return false;
  char line[192];bool ok=fgets(line,sizeof line,f)!=nullptr;
  for(uint32_t n=0;ok&&n<stored;++n){
    unsigned long index=0,us=0;long a=0,v=0,b=0,c=0;
    if(!fgets(line,sizeof line,f)||sscanf(line,"%lu,%lu,%ld,%ld,%ld,%ld",&index,&us,&a,&v,&b,&c)!=6){ok=false;break;}
    auto p=samples[n];
    ok=index==n&&us==n*125&&a==decode(p)&&v==decode(p+4)&&b==decode(p+8)&&c==decode(p+12);
  }
  if(ok&&(fgets(line,sizeof line,f)!=nullptr||ferror(f)))ok=false;
  if(fclose(f)!=0)ok=false;return ok;
}

/* SD owns SPI3 only within this scope, while GPIO42 is LOW and ATM CS is HIGH.
 * Every exit attempts unmount/free. If teardown fails, block further ownership
 * changes and require a reboot. The card is never auto-formatted.
 */
static bool save_card(bool has_dma,const Stats &stats,bool valid,const Snapshot &a,const Snapshot &b,
                      const uint16_t *saved,uint64_t request_us,uint64_t gap_us){
  if(gpio_get_level(DMA)||!meter.release())return false;
  ready=false;out(CS,1);out(SD_CS,1);out(EXT_CS,1);
  spi_bus_config_t bus{};bus.mosi_io_num=SDI;bus.miso_io_num=SDO;bus.sclk_io_num=CLK;
  bus.quadwp_io_num=-1;bus.quadhd_io_num=-1;bus.data4_io_num=-1;bus.data5_io_num=-1;
  bus.data6_io_num=-1;bus.data7_io_num=-1;bus.max_transfer_sz=4096;
  bool bus_live=spi_bus_initialize(HOST,&bus,SPI_DMA_CH_AUTO)==ESP_OK;
  bool written=false,verified=false,csv_verified=false,clean=true;sdmmc_card_t *card=nullptr;
  char dir[96]{};
  if(bus_live){
    sdmmc_host_t host=SDSPI_HOST_DEFAULT();host.slot=HOST;host.max_freq_khz=SD_CLOCK_KHZ;
    sdspi_device_config_t slot=SDSPI_DEVICE_CONFIG_DEFAULT();slot.host_id=HOST;slot.gpio_cs=SD_CS;
    esp_vfs_fat_sdmmc_mount_config_t cfg{};cfg.format_if_mount_failed=false;cfg.max_files=5;
    esp_err_t err=esp_vfs_fat_sdspi_mount("/sdcard",&host,&slot,&cfg,&card);
    if(err==ESP_OK){
      Serial.printf("SD_CARD,model=%.5s,sectors=%llu,sector_bytes=%lu,clock_kHz=%d\n",card->cid.name,
        (unsigned long long)card->csd.capacity,(unsigned long)card->csd.sector_size,SD_CLOCK_KHZ);
      uint64_t total=0,available=0,required=0;
      bool space_ok=card_space(card,total,available,required);
      bool root_ok=space_ok&&(mkdir("/sdcard/IPEMLOG",0777)==0||errno==EEXIST);
      bool folder=false;
      if(root_ok)for(int attempt=0;attempt<10;++attempt){
        snprintf(dir,sizeof dir,"/sdcard/IPEMLOG/%08lX",(unsigned long)esp_random());
        if(mkdir(dir,0777)==0){folder=true;break;}
        if(errno!=EEXIST)break;
      }
      if(!folder)Serial.printf("SD_ERROR,stage=new_directory,errno=%d,%s\n",errno,strerror(errno));
      else if(!read_write_probe(dir))Serial.printf("SD_ERROR,stage=read_write_probe,errno=%d,%s\n",errno,strerror(errno));
      else{
        bool ok=write_snapshot(dir,a,b);
        if(has_dma){ok=write_raw(dir,valid)&&ok;verified=verify_raw(dir,valid);
          if(valid){ok=write_wave_csv(dir)&&ok;csv_verified=verify_wave_csv(dir);ok=csv_verified&&ok;}}
        FILE *f=create_file(dir,"INFO.TXT");
        if(f){
          int n=fprintf(f,"application=%s\nreceiver_suite=%s\nmode=%s\nnominal_sample_hz=8000\nmask=0x%02X\nslot_bytes=4\ndivider=%d\ncapture_requested_ms=%lu\ncapture_request_uptime_us=%llu\ngap_before_capture_us=%llu\nframes=%lu\nstored_frames=%lu\nlength_mismatches=%lu\npadding_slots=%lu\nformat_ok=%d\ncapture_SPI_restored=%d\nRAM_overflow=%d\nraw_file_byte_exact_readback=%d\nSD_clock_kHz=%d\nunits=raw ADC counts; register units require calibration\ntime_axis=nominal; accepted frame ordinals do not prove ADC continuity\nmode_note=burst capture then SD write; not simultaneous or gap-free\n",
            IPEM_LOGGER_VERSION,IPEM_DMA_VERSION,has_dma?"SPI_DMA_SD":"SPI_SD",MASK,DIVIDER,
            (unsigned long)CAPTURE_MS,(unsigned long long)request_us,(unsigned long long)gap_us,
            (unsigned long)stats.frames,(unsigned long)stored,(unsigned long)stats.shorts,
            (unsigned long)stats.pad_errors,valid,stats.restored,overflow,verified,SD_CLOCK_KHZ);
          if(fprintf(f,"csv_readback_verified=%d\nraw_present=%d\nSD_total_bytes=%llu\nSD_free_before_bytes=%llu\nSD_required_bytes=%llu\nSD_read_write_probe=PASS\n",csv_verified,has_dma,
            (unsigned long long)total,(unsigned long long)available,(unsigned long long)required)<0)n=-1;
          for(size_t j=0;j<10;++j)if(fprintf(f,"register_0x%02X=0x%04X\n",CHECK_REGS[j],saved[j])<0)n=-1;
          ok=close_file(f)&&n>0&&ok;
        }else ok=false;
        written=ok&&(!has_dma||verified);
        Serial.printf("SD_FILES,%s,write_ok=%d,readback=%d,csv_readback=%d,raw_bytes=%lu\n",dir,written,verified,csv_verified,(unsigned long)(stored*FRAME_BYTES));
      }
      clean=esp_vfs_fat_sdcard_unmount("/sdcard",card)==ESP_OK;
    }else Serial.printf("SD_ERROR,mount=%s; no format attempted\n",esp_err_to_name(err));
    if(spi_bus_free(HOST)!=ESP_OK)clean=false;
  }else Serial.println("SD_ERROR,SPI3 initialization failed");
  out(SD_CS,1);out(EXT_CS,1);
  if(!clean){fault=true;Serial.println("FAULT,SD ownership teardown failed; reboot required");return false;}
  ready=meter.begin(2)&&matches(saved);
  if(ready&&armed)ready=meter.armRemoved();
  if(!ready){fault=true;Serial.println("FAULT,register SPI restoration after SD unverified");}
  Serial.printf("POST_SD_SPI,%s\n",ready?"PASS":"FAIL");
  return written&&ready;
}

static void cycle(bool dma){
  if(!sd_boot_checked){Serial.println("REFUSED,SD startup check has not passed; check card/power cycle");return;}
  if(!ready||fault){Serial.println("REFUSED,not ready; reboot/review status");return;}
  if(dma&&!armed){Serial.println("REFUSED,first acknowledge JP9 removal with arm_removed");return;}
  uint16_t saved[10];if(!fingerprint(saved)||!meter.rwTest()){
    ready=false;fault=true;Serial.println("FAULT,initial register fingerprint/readback failed");return;
  }
  Snapshot before=snapshot();Snapshot after=before;Stats stats{};stored=0;overflow=false;
  uint64_t request=esp_timer_get_time(),gap=previous_capture_end?request-previous_capture_end:0;
  bool valid=false;export_ready=false;
  if(dma){
    stats=meter.capture(MASK,4,DIVIDER,CAPTURE_MS,armed,retain,nullptr);
    previous_capture_end=esp_timer_get_time();
    bool restored=stats.restored&&matches(saved);
    valid=stats.ok&&restored&&!overflow&&stored==stats.frames;
    Serial.printf("CAPTURE,frames=%lu,stored=%lu,shorts=%lu,padding=%lu,format_ok=%d,restored=%d,gap_before_us=%llu\n",
      (unsigned long)stats.frames,(unsigned long)stored,(unsigned long)stats.shorts,
      (unsigned long)stats.pad_errors,valid,restored,(unsigned long long)gap);
    if(!restored){fault=true;ready=false;Serial.println("FAULT,DMA restoration failed; SD stage refused");return;}
    after=snapshot();
  }
  uint64_t write_start=esp_timer_get_time();
  bool ok=save_card(dma,stats,valid,before,after,saved,request,gap);
  export_ready=dma&&valid&&ok;
  Serial.printf("LOG_DONE,mode=%s,ok=%d,sd_stage_us=%llu,raw_valid=%d\n",dma?"SPI_DMA_SD":"SPI_SD",ok,
    (unsigned long long)(esp_timer_get_time()-write_start),valid);
}
static void help(){
  Serial.println("version | status | check sd | arm_removed | log spi | log both | export | help");
  Serial.println("SD is never formatted. New IPEMLOG directories only. No automatic logging at boot.");
}
void setup(){
  Serial.begin(115200);delay(700);
  Serial.printf("DitroniX SPI-DMA-microSD v%s; receiver %s\n",IPEM_LOGGER_VERSION,IPEM_DMA_VERSION);
  sd_boot_checked=initialize_card_first();
  ready=sd_boot_checked&&meter.begin(2)&&meter.rwTest()&&meter.setupGains(VOLTAGE_GAIN,CURRENT_GAIN,SIXTY_HZ);help();
  Serial.printf("STATUS,ready=%d,armed=0,GPIO42=%d\n",ready,gpio_get_level(DMA));
}
void loop(){
  if(!Serial.available()){delay(10);return;}
  String cmd=Serial.readStringUntil('\n');cmd.trim();
  if(cmd=="version")Serial.println(IPEM_LOGGER_VERSION);
  else if(cmd=="check sd"){
    if(fault){Serial.println("REFUSED,reboot after ownership fault");return;}
    if(ready&&!meter.release()){fault=true;Serial.println("FAULT,release before SD check failed");return;}
    ready=false;sd_boot_checked=initialize_card_first();
    ready=sd_boot_checked&&meter.begin(2)&&meter.rwTest()&&meter.setupGains(VOLTAGE_GAIN,CURRENT_GAIN,SIXTY_HZ);
    if(ready&&armed)ready=meter.armRemoved();
    Serial.printf("STATUS,ready=%d,armed=%d,fault=%d,GPIO42=%d\n",ready,armed,fault,gpio_get_level(DMA));
  }
  else if(cmd=="status")Serial.printf("STATUS,ready=%d,armed=%d,fault=%d,GPIO42=%d\n",ready,armed,fault,gpio_get_level(DMA));
  else if(cmd=="arm_removed"){
    armed=ready&&!fault&&meter.armRemoved();Serial.println(armed?"ARMED,JP9 physically removed acknowledged":"REFUSED,arming failed");
  }else if(cmd=="log spi")cycle(false);
  else if(cmd=="log both")cycle(true);
  else if(cmd=="export"){
    if(!export_ready){Serial.println("REFUSED,no verified valid saved waveform in RAM");return;}
    Serial.printf("WAVE_BEGIN,%lu,8000,I1,V1,I2,I3\n",(unsigned long)stored);
    Serial.println("accepted_frame,nominal_offset_us,I1_counts,V1_counts,I2_counts,I3_counts");
    for(uint32_t n=0;n<stored;++n){auto p=samples[n];
      Serial.printf("%lu,%lu,%ld,%ld,%ld,%ld\n",(unsigned long)n,(unsigned long)(n*125),
        (long)decode(p),(long)decode(p+4),(long)decode(p+8),(long)decode(p+12));
    }
    Serial.println("WAVE_END");
  }
  else help();
}
