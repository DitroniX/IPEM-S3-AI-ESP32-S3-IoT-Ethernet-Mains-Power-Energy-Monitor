# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# IPEM S3-AI Transformer Analysis utility | package 0.1.7-dev.1
# Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
# Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
# Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
# Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
"""Local switch-off/no-input diagnostic; never sends calibration or reference commands."""
import argparse
import hashlib
import json
import math
from pathlib import Path
from transformer_compare import BoardSession,save_registers,save_waveform

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port',required=True,help='Board serial port, for example COM11 or /dev/cu.usbserial-...')
    parser.add_argument('--pga',type=int,choices=[1,4],required=True)
    parser.add_argument('--name',required=True)
    parser.add_argument('--condition',required=True)
    parser.add_argument('--kind',choices=['residual','extended-range','out-of-range'],default='residual')
    parser.add_argument('--adc-max-mv',type=float,default=70,help='Declared differential ADC RMS envelope; not physical pin protection')
    parser.add_argument('--out',type=Path,required=True)
    args=parser.parse_args()
    if not math.isfinite(args.adc_max_mv) or not 0<args.adc_max_mv<=576/args.pga:
        parser.error('ADC declaration must retain the configured RMS reserve')
    if args.kind!='residual' and args.pga!=1:
        parser.error('Out-of-range bench diagnostic is restricted to 1x PGA')
    args.out.mkdir(parents=True,exist_ok=False)
    record={'publication':'local draft only','condition':args.condition,'name':args.name,
        'voltage_PGA':args.pga,'diagnostic_kind':args.kind,'declared_ADC_max_mVrms':args.adc_max_mv,'calibration_requested':False,'reference_scaling_used':False,
        'units':'raw DMA sample counts at recorded gain settings',
        'source_sha256':hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
        'note':'No claimed voltage/power calibration or leakage current measurement. Frequency/THD output is not interpreted for a noise-floor test.',
        'periodic_qualification_required':False,'waveform_exported':False,'restoration_acknowledged':False}
    if args.kind!='residual':
        record['classification']='Out-of-range testing'
        record['note']='Out-of-range diagnostic, not a calibrated or validated operating point. Periodic waveform estimates describe the recorded path only; physical input/pin limits are separate from transport and digital-code checks.'
    board=None
    try:
        board=BoardSession(args.port,args.out)
        for command in ['version','rw','registers',f'profile {args.name}',
            'channels shared3',f'pga {args.pga}',f'input_checked {args.adc_max_mv:.9g}','maxline 245','prepare 50','registers','arm_removed']:
            board.command(command)
        # Firmware >=0.1.7-dev.1 keeps transport integrity checks while allowing noise
        # export. This command explicitly leaves calibration eligibility false.
        board.command('raw_wave')
        save_waveform(args.out)
        record['waveform_exported']=True
        try:
            board.command('report')
        except RuntimeError as exc:
            record['report_error']=str(exc)
        board.command('registers')
    except BaseException as exc:
        record['error']=f'{type(exc).__name__}: {exc}'
        raise
    finally:
        if board:
            try:
                board.command('restore')
                board.command('registers')
                board.command('rw')
                record['restoration_acknowledged']=True
            except BaseException as exc:
                record['restoration_error']=str(exc)
            board.close()
            save_registers(args.out)
        (args.out/'diagnostic.json').write_text(json.dumps(record,indent=2),encoding='utf-8')
    print(json.dumps(record,indent=2))

if __name__=='__main__':main()
