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

"""Graph theoretical limits, serial measurements and Ethernet payload throughput."""
import argparse,csv,pathlib
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
def theory(out):
    names=['Pair 2×32','Single 5×32','Split 4×32','Three 6×32','Default 6×24','All 7×24']
    rates=np.array([2*4,5*4,4*4,6*4,6*3,7*3])*8000*8/1000
    fig,ax=plt.subplots(figsize=(9,4.8));bars=ax.bar(names,rates,color='#137a87')
    ax.axhline(1638.4,color='#bf7226',ls='--',label='Divider 4 SCLK (not payload)')
    ax.bar_label(bars,fmt='%.0f');ax.set(ylabel='kbit/s',title='ATM90E36A theoretical payload • 8,000 frames/s')
    ax.legend();ax.tick_params(axis='x',rotation=18);fig.tight_layout();fig.savefig(out/'theoretical_speed.png',dpi=160);plt.close(fig)
def serial(path,out):
    groups={};spi=[]
    for line in path.read_text(errors='replace').splitlines():
        r=line.strip().split(',')
        try:
            if r[0]=='DMA' and len(r)==18:groups.setdefault(r[1],[]).append((int(r[3])/1000,float(r[11]),float(r[10]),int(r[6]),int(r[7])))
            if r[0]=='SPI' and len(r)==7:spi.append((int(r[1])/1000,float(r[4]),int(r[3])))
        except ValueError:pass
    if groups:
        fig,ax=plt.subplots(2,1,figsize=(9,7),sharex=True)
        for name,rows in groups.items():
            r=np.array(sorted(rows));ax[0].plot(r[:,0],r[:,1],'o-',label=name);ax[1].plot(r[:,0],r[:,2],'o-',label=name)
        ax[0].set_ylabel('Payload kbit/s');ax[1].set_ylabel('Received frames/s');ax[1].axhline(8000,ls='--',color='gray');ax[1].set_xlabel('Requested DMA SCLK kHz');ax[0].legend();fig.suptitle('Device DMA measurements (not theoretical)');fig.tight_layout();fig.savefig(out/'measured_dma.png',dpi=160);plt.close(fig)
    if spi:
        r=np.array(sorted(spi));fig,ax=plt.subplots(figsize=(8,4));ax.plot(r[:,0],r[:,1],'o-');ax.scatter(r[r[:,2]>0,0],r[r[:,2]>0,1],c='red',marker='x',label='failed pair(s)')
        ax.set(xlabel='Requested SPI clock kHz',ylabel='Transactions/s',title='Register SPI speed');fig.tight_layout();fig.savefig(out/'measured_spi.png',dpi=160);plt.close(fig)
def ethernet(path,out):
    rows=list(csv.DictReader(path.open()))
    if not rows:return
    fig,ax=plt.subplots(figsize=(9,4))
    for session in sorted(set(r['session'] for r in rows)):
        r=[x for x in rows if x['session']==session];t=np.array([float(x['arrival_s']) for x in r]);b=np.array([int(x['bytes']) for x in r])
        ts=np.floor(t-t.min()).astype(int);rates=np.bincount(ts,weights=b)*8/1000;ax.plot(np.arange(len(rates)),rates,'o-',label=f"{session} ({'synthetic' if r[0]['kind']=='1' else 'ATM'})")
        seq={int(x['seq']) for x in r};print(session,'observed sequence gaps:',max(seq)-min(seq)+1-len(seq),'(unobserved leading/trailing loss not counted)')
    ax.set(xlabel='Elapsed seconds (each bin 1 s)',ylabel='Received payload kbit/s',title='UDP throughput at PC • final partial bin may be low');ax.legend();fig.tight_layout();fig.savefig(out/'measured_ethernet.png',dpi=160);plt.close(fig)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--serial',type=pathlib.Path);p.add_argument('--packets',type=pathlib.Path);p.add_argument('--out',type=pathlib.Path,default=pathlib.Path('graphs'));a=p.parse_args();a.out.mkdir(exist_ok=True,parents=True)
    theory(a.out)
    if a.serial:serial(a.serial,a.out)
    if a.packets:ethernet(a.packets,a.out)
