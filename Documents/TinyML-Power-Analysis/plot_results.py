# Dave Williams, DitroniX | https://ditronix.net
"""Reproduce the recorded feature-window comparison. Run from this data folder."""
from pathlib import Path
import csv,json
import matplotlib.pyplot as plt
root=Path(__file__).resolve().parent
names=['train-idle-02','train-running-01','eval-idle-01','eval-running-01']
labels=['Training: idle','Training: running','Evaluation: idle','Evaluation: running']
fig,axes=plt.subplots(3,1,figsize=(12,8),sharex=True,layout='constrained')
fig.get_layout_engine().set(rect=(0,.055,1,.945))
keys=['mean_voltage','mean_current','current_cv'];units=['Mean voltage (V RMS)','Mean current (A RMS)','Current variation (CV)']
offset=0;ticks=[]
for index,name in enumerate(names):
    with (root/'records'/name/'features.csv').open(encoding='utf-8',newline='') as stream:rows=list(csv.DictReader(stream))
    x=list(range(offset+1,offset+1+len(rows)));ticks.append(sum(x)/len(x))
    for axis,key,unit in zip(axes,keys,units):
        axis.plot(x,[float(r[key]) for r in rows],marker='o' if index<2 else '^',color='#165a9b' if index<2 else '#a44c00',linewidth=1.5,label='Training' if index==0 else 'Held-out evaluation' if index==2 else None)
        axis.set_ylabel(unit);axis.grid(alpha=.25)
    offset+=len(rows)+2
threshold=json.loads((root/'model_report.json').read_text(encoding='utf-8'))['current_threshold_baseline_A']
axes[1].axhline(threshold,color='#555555',ls='--',lw=1,label='Current-threshold baseline')
axes[0].legend(loc='best');axes[1].legend(loc='best')
axes[-1].set_xticks(ticks,labels);axes[-1].set_xlabel('Separate recordings; each marker is one non-overlapping eight-poll RMS window')
fig.suptitle('IPEM S3-AI: one known resistive load — recorded model features')
fig.text(.01,.008,'DitroniX.net | Real register measurements with documented scaling; not raw ADC waveforms or independent calibration.',fontsize=8)
(root/'plots').mkdir(exist_ok=True);fig.savefig(root/'plots/window-features.png',dpi=180,bbox_inches='tight');plt.close(fig)
