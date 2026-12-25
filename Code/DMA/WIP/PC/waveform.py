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

"""Plot a selected run's first contiguous packet-decoded samples, raw ADC counts."""
import argparse,csv,pathlib
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
# USER OPTIONS: select a UDP waveforms.csv session, preview length and PNG path.
# --samples is a frame count; default 1600 is nominally 0.2 seconds at 8 kHz.
p=argparse.ArgumentParser();p.add_argument('file',type=pathlib.Path);p.add_argument('--session');p.add_argument('--samples',type=int,default=1600);p.add_argument('--out',type=pathlib.Path,default=pathlib.Path('waveforms.png'));a=p.parse_args()
with a.file.open(encoding='utf-8',newline='') as f:rows=list(csv.DictReader(f))
if not rows:raise SystemExit('No waveform rows.')
# Never join different capture sessions into one apparent continuous waveform.
session=a.session or rows[0]['session'];r=[x for x in rows if x['session']==session]
if not r:raise SystemExit('No rows for selected session.')
# Stop at the first ordinal gap rather than drawing a line across missing data.
# Contiguous received ordinals still do not independently prove ADC continuity.
segment=[r[0]]
for x in r[1:]:
    if len(segment)>=a.samples or int(x['frame'])!=int(segment[-1]['frame'])+1:break
    segment.append(x)
# CSV columns for disabled inputs are empty. Plot only enabled inputs and
# keep their vertical scales separate; all values remain raw ADC counts.
names=[c for c in ('V1','V2','V3','I1','I2','I3','I4') if segment[0][c]!='']
fig,axes=plt.subplots(len(names),1,figsize=(10,1.7*len(names)+1),sharex=True,squeeze=False)
# At 8000 samples/s, one millisecond contains 8 samples. This axis assumes
# nominal sample timing; it is not derived from PC packet arrival timestamps.
t=np.arange(len(segment))/8
for ax,c in zip(axes[:,0],names):ax.plot(t,[float(x[c]) for x in segment]);ax.set_ylabel(c+' counts')
axes[-1,0].set_xlabel('Nominal elapsed ms (8 kHz)');fig.suptitle('Raw ATM ADC • received frames; check firmware loss first');fig.tight_layout();fig.savefig(a.out,dpi=150)
