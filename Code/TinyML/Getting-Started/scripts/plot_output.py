# Dave Williams, DitroniX | TinyML Getting Started 0.1.4 | https://ditronix.net
"""Plot a labelled host or board inference sweep, not an ADC capture."""
import argparse
import csv
from pathlib import Path
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('csv_file',type=Path)
parser.add_argument('png_file',type=Path)
parser.add_argument('--mode',choices=['host','board'],default='host')
args=parser.parse_args()
with args.csv_file.open(encoding='utf-8',newline='') as stream:rows=list(csv.DictReader(stream))
x=[float(r['used']) for r in rows]
fig,axes=plt.subplots(2,1,figsize=(10,7),sharex=True,gridspec_kw={'height_ratios':[3,1]},layout='constrained')
axes[0].plot(x,[float(r['sin_used']) for r in rows],'-o',label='Maths reference: sin(used)',color='#075b9d',markersize=4)
axes[0].plot(x,[float(r['predicted']) for r in rows],'-s',label='TFLM int8 model prediction',color='#b04416',markersize=4)
label='physical USB-only board test' if args.mode=='board' else 'host verification'
axes[0].set(ylabel='Sine value',title='IPEM S3-AI TinyML beginner example - '+label)
axes[0].legend(loc='upper right')
axes[1].bar(x,[float(r['abs_error']) for r in rows],width=.16,color='#b04416')
axes[1].set(xlabel='Encoded input converted back to radians (used)',ylabel='Absolute error')
for ax in axes:ax.grid(alpha=.25)
note='ESP32-S3 inference; no sensors sampled.' if args.mode=='board' else 'real TFLM host run; not ESP32-S3 timing.'
fig.supxlabel('DitroniX.net | Synthetic inputs; '+note+' Not a measured AC waveform.',fontsize=9)
fig.savefig(args.png_file,dpi=170,facecolor='white')
plt.close(fig)
