# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# IPEM S3-AI Transformer Analysis utility | package 0.1.5
# Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
# Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
# Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
# Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
"""Plot diagnostic raw-count traces and spectra without mains-voltage rescaling."""
import argparse
import csv
import json
from pathlib import Path
import numpy as np

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('runs',nargs='+',type=Path)
    parser.add_argument('--out',type=Path,required=True)
    args=parser.parse_args()
    args.out.mkdir(parents=True,exist_ok=False)
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    fig,axes=plt.subplots(2,1,figsize=(11,8))
    results=[]
    for folder in args.runs:
        diagnostic=json.loads((folder/'diagnostic.json').read_text(encoding='utf-8'))
        assert diagnostic['waveform_exported'] and diagnostic['restoration_acknowledged']
        meta=json.loads((folder/'waveform_metadata.json').read_text(encoding='utf-8'))
        with (folder/'waveforms.csv').open(newline='',encoding='utf-8') as handle:
            rows=list(csv.DictReader(handle))
        assert len(rows)==meta['frames']
        assert all(int(r['sample'])==n for n,r in enumerate(rows))
        rate=meta['nominal_sample_rate_hz']
        matrix=np.array([[float(r[c]) for c in meta['channels']] for r in rows])
        centered=matrix-matrix.mean(axis=0)
        record={'run':folder.name,'condition':diagnostic['condition'],'voltage_PGA':diagnostic['voltage_PGA'],
            'units':'raw DMA sample counts at unchanged recorded Ugain settings',
            'timing':'nominal sample rate; no independent continuity verification',
            'channels':{},'interchannel_correlation':np.corrcoef(centered,rowvar=False).tolist()}
        for n,c in enumerate(meta['channels']):
            values=matrix[:,n]
            record['channels'][c]={'mean_counts':float(values.mean()),'AC_RMS_counts':float(np.sqrt(np.mean(centered[:,n]**2))),
                'minimum_counts':int(values.min()),'maximum_counts':int(values.max()),'peak_to_peak_counts':int(np.ptp(values))}
        v=centered[:,meta['channels'].index('V1')]
        times=np.arange(len(v))/rate
        label=f"{diagnostic['name']} | {diagnostic['voltage_PGA']}x"
        axes[0].plot(times*1000,v,lw=.8,label=label)
        window=np.hanning(len(v))
        # Hann coherent-gain correction gives a peak-amplitude spectrum in raw
        # counts. It is not calibrated volts, power spectral density or THD.
        spectrum=2*np.abs(np.fft.rfft(v*window))/window.sum()
        freq=np.fft.rfftfreq(len(v),1/rate)
        axes[1].plot(freq,spectrum,lw=1,label=label)
        record['V1_spectrum_peak_1_to_1000_Hz']=float(freq[np.flatnonzero((freq>0)&(freq<=1000))[np.argmax(spectrum[(freq>0)&(freq<=1000)])]])
        results.append(record)
    axes[0].set(xlabel='Nominal time (ms at 8 kHz)',ylabel='V1 AC sample counts (mean removed)',xlim=(0,100),title='Common count scale; separate captures; PGA shown in legend')
    axes[1].set(xlabel='Nominal frequency (Hz)',ylabel='V1 Hann spectrum (peak counts)',xlim=(0,1000),title='Short-record spectrum; no calibrated voltage or THD claim')
    for axis in axes:axis.grid(alpha=.25);axis.legend(fontsize=9)
    fig.suptitle('IPEM S3-AI: residual-signal diagnostics')
    fig.text(.02,.014,'DitroniX.net',fontsize=18,fontweight='bold')
    fig.text(.24,.016,'Raw counts; no automatic calibration; source of residual signal not isolated.',fontsize=8)
    fig.tight_layout(rect=(0,.04,1,.96))
    fig.savefig(args.out/'residual_comparison.png',dpi=160)
    plt.close(fig)
    (args.out/'residual_summary.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
    print(json.dumps(results,indent=2))

if __name__=='__main__':main()
