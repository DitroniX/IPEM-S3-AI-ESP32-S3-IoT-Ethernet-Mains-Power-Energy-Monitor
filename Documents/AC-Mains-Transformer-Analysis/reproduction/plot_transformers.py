# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# IPEM S3-AI Transformer Analysis utility | package 0.1.5
# Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
# Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
# Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
# Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
"""Compare saved transformer runs without confusing voltage scale with shape."""
import argparse
import csv
import json
from pathlib import Path
import numpy as np
from analyze_waveform import analyze

def load_manifest(folder):
    """Read normal/diagnostic run status and apply display-only identity annotations."""
    if (folder/'run.json').exists():
        run=json.loads((folder/'run.json').read_text(encoding='utf-8'))
    else:
        diagnostic=json.loads((folder/'diagnostic.json').read_text(encoding='utf-8'))
        if diagnostic.get('diagnostic_kind') not in ('extended-range','out-of-range'):
            raise ValueError('Use the residual plotter for noise-floor records')
        run={'name':diagnostic['name'],'success':diagnostic['waveform_exported'] and diagnostic['restoration_acknowledged'] and not diagnostic.get('error'),
             'arguments':{'voltage_pga':diagnostic['voltage_PGA']},'diagnostic_only':True,
             'hardware_test_status':'Out-of-range testing; no automatic calibration'}
    # Later user corrections are annotations, never edits to captured evidence.
    annotation=folder/'transformer_annotation.json'
    if annotation.exists():
        note=json.loads(annotation.read_text(encoding='utf-8'))
        run['name']=note.get('display_name',run['name'])
    # Display-only photographed identities; original capture records stay intact.
    labels=Path(__file__).with_name('plot_labels.json')
    if labels.exists():
        display=json.loads(labels.read_text(encoding='utf-8')).get(folder.name)
        if display:run['name']=display
    return run

def load_run(folder,channel="V1"):
    """Require ordered complete samples before calculating comparison curves."""
    run=load_manifest(folder)
    if not run.get("success"):
        raise ValueError(f"Run did not complete successfully: {folder}")
    metadata=json.loads((folder/"waveform_metadata.json").read_text(encoding="utf-8"))
    if channel not in metadata['channels']:
        raise ValueError(f"{channel} was not captured in {folder}")
    with (folder/"waveforms.csv").open(newline="",encoding="utf-8") as handle:
        rows=list(csv.DictReader(handle))
    if len(rows)!=metadata["frames"] or len(rows)<128:
        raise ValueError("Incomplete waveform CSV")
    for index,row in enumerate(rows):
        if int(row["sample"])!=index or abs(float(row["nominal_seconds"])-index/8000)>1e-9:
            raise ValueError("Waveform contains missing/reordered frames or unexpected time axis")
    v=np.array([float(row[channel]) for row in rows])
    # This dedicated run samples voltage only. Zero is a placeholder for the
    # existing voltage-analysis API; no current/power results are presented.
    i=np.zeros(len(v))
    result=analyze(v,i,8000)
    result.pop("current_ac_rms_counts",None)
    result.pop("calibrated_power_estimates",None)
    result["current_not_sampled"]=True
    return run,v,result

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runs",nargs="+",type=Path)
    parser.add_argument("--out",type=Path,required=True)
    parser.add_argument("--channel",choices=["V1","V2","V3"],default="V1")
    args=parser.parse_args()
    args.out.mkdir(parents=True,exist_ok=False)
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    fig,axes=plt.subplots(2,1,figsize=(11,8))
    summaries=[]
    for folder in args.runs:
        run,v,result=load_run(folder,args.channel)
        options=run.get('arguments',{})
        name=f"{run['name']} | {args.channel} | {options.get('voltage_pga','?')}x"
        if 'restored' in folder.name:name+=' | links refitted'
        v=v-v.mean()
        rms=result["voltage_ac_rms_counts"]
        frequency=result["voltage_frequency_estimate_hz"]
        crossing=np.flatnonzero((v[:-1]<=0)&(v[1:]>0))
        if not len(crossing):raise ValueError("No waveform crossing")
        start=crossing[0]-v[crossing[0]]/(v[crossing[0]+1]-v[crossing[0]])
        cycles=(np.arange(len(v))-start)*frequency/8000
        selected=(cycles>=0)&(cycles<=2)
        axes[0].plot(cycles[selected],v[selected]/rms,label=name)
        harmonics=result["voltage_harmonics"][1:]
        axes[1].plot([r["order"] for r in harmonics],
                     [r["percent_of_fundamental"] for r in harmonics],"o-",label=name)
        result["name"]=name
        result["hardware_test_status"]=run.get("hardware_test_status","not recorded")
        summaries.append(result)
    axes[0].set(xlabel="Aligned cycles (separate captures; not a phase comparison)",
                ylabel="Voltage / raw AC RMS",title="Waveform shape at each transformer's recorded voltage")
    axes[1].set(xlabel="Harmonic order",ylabel="Amplitude (% of fundamental)",
                title="Illustrative voltage harmonics, orders 2-15")
    for axis in axes:
        axis.grid(alpha=.25)
        axis.legend()
    fig.suptitle("IPEM S3-AI transformer comparison")
    fig.text(.02,.014,'DitroniX.net',fontsize=18,fontweight='bold')
    fig.text(.24,.016,'Development estimates; nominal 8 kHz; not a calibrated THD measurement.',fontsize=8)
    fig.tight_layout(rect=(0,.04,1,.96))
    fig.savefig(args.out/"transformer_comparison.png",dpi=160)
    plt.close(fig)
    (args.out/"comparison.json").write_text(json.dumps(summaries,indent=2),encoding="utf-8")
    with (args.out/"comparison.csv").open("w",newline="",encoding="utf-8") as handle:
        fields=["name","hardware_test_status","frames","voltage_ac_rms_counts","voltage_frequency_estimate_hz","voltage_thd_estimate_percent"]
        writer=csv.DictWriter(handle,fieldnames=fields,extrasaction="ignore")
        writer.writeheader();writer.writerows(summaries)
    print(args.out/"transformer_comparison.png")

if __name__=="__main__":
    main()
