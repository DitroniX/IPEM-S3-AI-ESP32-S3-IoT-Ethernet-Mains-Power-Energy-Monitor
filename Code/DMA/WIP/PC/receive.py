# Dave Williams, DitroniX 2019-2026 (ditronix.net)
# IPEM S3-AI | ESP32-S3 | ATM90E36A | SPI / DMA waveform examples
# Example suite version: 0.1.0-wip.1
# Development example: verify hardware, timing and calibration before use.
# Website: https://ditronix.net
# Project: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor
# DMA source: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Code/DMA
# DMA basics: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode
# Examples: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples
# Home Assistant / ESPHome: https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI
# Repository licence and notices apply; supplied AS IS.

"""UDP listener. Saves exact datagrams plus packet metadata and decoded raw CSV."""
from __future__ import annotations
import argparse, csv, socket, struct, time, pathlib, json
# IPD1 header must match PlatformIO/src/main.cpp exactly: little-endian fields,
# 32 bytes total. ADC sample bytes inside the payload are big-endian signed 24-bit.
# These two byte orders serve different purposes; do not swap the whole packet.
HEADER=struct.Struct('<4sBBBBHHIIIQ')
# Mask bits run from bit 6 (I4) to bit 0 (V3), in ATM transmission order.
CHANNELS=('I4','I1','V1','I2','V2','I3','V3')
# Return only enabled channel names while preserving their on-wire order.
def channels(mask):return [c for i,c in enumerate(CHANNELS) if mask & (1<<(6-i))]
# Validate a datagram before decoding. Return metadata followed by raw payload.
# kind 0 is ATM samples; kind 1 is synthetic Ethernet-test data. A valid header
# is not proof of physical sample continuity; inspect sequence and firmware stats.
def packet(data):
    if len(data)<HEADER.size:raise ValueError('short header')
    magic,ver,kind,mask,width,frames,n,run,seq,first,us=HEADER.unpack_from(data)
    raw=data[HEADER.size:]
    if magic!=b'IPD1' or ver!=1 or n!=len(raw) or n>1200:raise ValueError('invalid header')
    if kind==0 and (width not in (3,4) or not mask or mask>127 or frames*len(channels(mask))*width!=n):raise ValueError('invalid waveform format')
    if kind not in (0,1):raise ValueError('invalid packet kind')
    return kind,mask,width,frames,run,seq,first,us,raw
# Yield one dictionary per ADC group. width is 3 or 4 BYTES/input; fourth bytes
# must be zero padding. Values remain raw signed ADC counts, not volts or amps.
def decode(raw,mask,width):
    ch=channels(mask);stride=len(ch)*width
    for off in range(0,len(raw),stride):
        row={}
        for j,c in enumerate(ch):
            x=raw[off+j*width:off+(j+1)*width]
            if width==4 and x[3]!=0:raise ValueError('invalid zero pad')
            row[c]=int.from_bytes(x[:3],'big',signed=True)
        yield row
# Receive until seconds expires, or Ctrl-C when seconds=0. Use a NEW output
# folder so earlier evidence is never overwritten. The receive buffer reduces
# scheduling loss but cannot guarantee that the network delivers every datagram.
def listen(folder,port,seconds,bind='0.0.0.0'):
    folder.mkdir(parents=True,exist_ok=False)
    sock=socket.socket(socket.AF_INET,socket.SOCK_DGRAM)
    sock.setsockopt(socket.SOL_SOCKET,socket.SO_RCVBUF,4*1024*1024);sock.bind((bind,port));sock.settimeout(.25)
    start=time.monotonic();latest={};total=0;errors=0
    # Evidence files: packets.bin stores a 4-byte length then each exact datagram;
    # packets.csv records arrival/sequence metadata; waveforms.csv holds decoded
    # counts; firmware_stats.txt stores the device summary sent after capture.
    with (folder/'packets.bin').open('wb') as binary,(folder/'packets.csv').open('w',newline='',encoding='utf-8') as f,(folder/'waveforms.csv').open('w',newline='',encoding='utf-8') as w,(folder/'firmware_stats.txt').open('w',encoding='utf-8') as stat:
        p=csv.writer(f);p.writerow(['arrival_s','source','session','kind','seq','first_frame','frames','bytes','device_us','mask','width','seq_delta'])
        out=csv.DictWriter(w,fieldnames=['session','frame','nominal_s',*CHANNELS]);out.writeheader()
        try:
            while not seconds or time.monotonic()-start<seconds:
                try:data,addr=sock.recvfrom(2048)
                except socket.timeout:continue
                arrival=time.monotonic()-start
                binary.write(struct.pack('<I',len(data))+data)
                # STAT is a separate ASCII summary, not an IPD1 sample packet.
                if data.startswith(b'STAT,'):
                    message=data.decode('ascii','replace');stat.write(message+'\n');print(message,flush=True);continue
                try:
                    kind,mask,width,frames,run,seq,first,us,raw=packet(data)
                    # Track sequence per sender/session. delta=1 is consecutive; a larger delta
                    # shows a gap, while nonpositive values can indicate duplicates/reordering.
                    # Leading/trailing loss and sequence wrap need separate treatment.
                    key=(addr[0],run);prev=latest.get(key)
                    delta=0 if prev is None else seq-prev
                    if prev is None or seq>prev:latest[key]=seq
                    p.writerow([arrival,addr[0],run,kind,seq,first,frames,len(raw),us,mask,width,delta])
                    # Only real waveform packets become sample rows. nominal_s assumes 8 kHz;
                    # first+j counts accepted firmware frames, not independently observed ADC groups.
                    if kind==0:
                        for j,row in enumerate(decode(raw,mask,width)):
                            out.writerow(dict(session=run,frame=first+j,nominal_s=(first+j)/8000,**row))
                    total+=len(raw)
                except ValueError as e:errors+=1;print('Bad packet:',e)
        except KeyboardInterrupt:pass
    sock.close();print(f'{total:,} payload bytes; {errors} invalid packets; saved {folder}')
# USER OPTIONS: --bind selects the PC interface, --port must match the board,
# --seconds 0 runs until Ctrl-C, --out selects a new evidence directory.
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--port',type=int,default=5000);p.add_argument('--seconds',type=float,default=0);p.add_argument('--out',type=pathlib.Path,default=pathlib.Path('capture_'+time.strftime('%Y%m%d_%H%M%S')));p.add_argument('--bind',default='0.0.0.0');a=p.parse_args();listen(a.out,a.port,a.seconds,a.bind)
