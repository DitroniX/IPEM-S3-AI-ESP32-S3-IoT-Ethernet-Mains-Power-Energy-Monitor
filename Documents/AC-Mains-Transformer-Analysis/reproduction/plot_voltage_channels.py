# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# IPEM S3-AI Transformer Analysis utility | package 0.1.5
# Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
# Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
# Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
# Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
"""Overlay voltage channels from one capture, preserving amplitude differences."""
import argparse
import csv
import json
from pathlib import Path
import numpy as np
from analyze_waveform import analyze
from plot_transformers import load_manifest

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('run',type=Path)
    parser.add_argument('--out',type=Path,required=True)
    args=parser.parse_args()
    args.out.mkdir(parents=True,exist_ok=False)
    run=load_manifest(args.run)
    if not run.get('success'):raise ValueError('Run did not complete successfully')
    meta=json.loads((args.run/'waveform_metadata.json').read_text(encoding='utf-8'))
    with (args.run/'waveforms.csv').open(newline='',encoding='utf-8') as handle:rows=list(csv.DictReader(handle))
    if len(rows)!=meta['frames']:raise ValueError('Incomplete capture')
    for n,row in enumerate(rows):
        if int(row['sample'])!=n:raise ValueError('Missing or reordered samples')
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    fig,axes=plt.subplots(2,1,figsize=(11,8))
    times=np.arange(len(rows))*1000/8000
    for channel in meta['channels']:
        if channel not in ('V1','V2','V3'):raise ValueError('Expected voltage-only capture')
        values=np.array([float(row[channel]) for row in rows])
        result=analyze(values,np.zeros(len(values)),8000)
        axes[0].plot(times,values,label=f"{channel}: RMS {result['voltage_ac_rms_counts']:.0f} counts")
        h=result['voltage_harmonics'][1:]
        axes[1].plot([r['order'] for r in h],[r['percent_of_fundamental'] for r in h],'o-',label=channel)
    axes[0].set(xlabel='Nominal time (ms at 8 kHz)',ylabel='DMA sample counts at recorded gains',xlim=(0,40),title='Common time axis; channel amplitudes are not individually normalised')
    axes[1].set(xlabel='Harmonic order',ylabel='Amplitude (% of fundamental)',title='Illustrative voltage harmonics, orders 2-15')
    for axis in axes:axis.grid(alpha=.25);axis.legend()
    fig.suptitle(run['name']+' — voltage channels')
    fig.text(.02,.014,'DitroniX.net',fontsize=18,fontweight='bold')
    fig.text(.24,.016,'Voltage only; nominal timing; not a calibrated THD or phase measurement.',fontsize=8)
    fig.tight_layout(rect=(0,.04,1,.96))
    fig.savefig(args.out/'voltage_channels.png',dpi=160)
    plt.close(fig)
    print(args.out/'voltage_channels.png')

if __name__=='__main__':main()
