# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# IPEM S3-AI Transformer Analysis utility | package 0.1.7-dev.1
# Purpose: transformer comparison/calibration; SPI readings + DMA waveforms.
# Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
# Guide: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-Transformer-Comparison
# Repository LICENSE applies; supplied AS IS. Keep board input limits and reference units explicit.
"""Extract an auditable settings record from actual firmware readbacks/logs."""
import csv
import hashlib
import json
from pathlib import Path

def fields(parts):
    result={}
    for text in parts:
        if '=' in text:
            key,value=text.split('=',1)
            try:value=float(value) if any(c in value.lower() for c in ('.','e')) else int(value)
            except ValueError:pass
            result[key]=value
    return result

def record_settings(folder):
    """Extract settings, reference mode and outcomes from preserved logs and actual readbacks."""
    folder=Path(folder)
    run=json.loads((folder/'run.json').read_text(encoding='utf-8'))
    snapshots=json.loads((folder/'registers.json').read_text(encoding='utf-8'))
    final=snapshots[-1]
    mode=int(final['MMode1']['value'],16)
    pgacodes={0:1,1:2,2:4}
    phases={}
    active_channels=json.loads((folder/'waveform_metadata.json').read_text(encoding='utf-8'))['channels'] if (folder/'waveform_metadata.json').exists() else (['V1'] if run['arguments'].get('channels')=='V1' else ['V1','V2','V3'])
    for index,name in enumerate(['V1','V2','V3']):
        gainname=['UgainA','UgainB','UgainC'][index]
        gain=int(final[gainname]['value'],16)
        reset=int(final[gainname]['power_on_default'],16)
        phases[name]={'selected_for_this_run':name in active_channels,'pga_multiplier':pgacodes.get((mode>>(8+2*index))&3,'reserved'),
                      'ugain_register':gainname,'ugain_code_hex':final[gainname]['value'],
                      'ugain_code_dec':gain,'ugain_relative_to_datasheet_default':gain/reset}
    waves=[];margins=[];windows=[];captures=[];scales=[];stability=[];stabilization=[];limits=[]
    for line in (folder/'serial.log').read_text(encoding='utf-8').splitlines():
        p=line.split(',')
        if p[0]=='TC_LIMITS':limits.append(fields(p[1:]))
        if p[0] in ('TC_WAVE','TC_MARGIN','TC_CAL_WINDOW','TC_RAW_SCALE','TC_CAL_STABILITY','TC_STABILIZATION'):
            item={'channel':p[1],**fields(p[2:])}
            {'TC_WAVE':waves,'TC_MARGIN':margins,'TC_CAL_WINDOW':windows,'TC_RAW_SCALE':scales,'TC_CAL_STABILITY':stability,'TC_STABILIZATION':stabilization}[p[0]].append(item)
        if p[0]=='DMA' and len(p)==18:
            captures.append(dict(zip(['profile','divider','requested_sclk_Hz','slot_bits','channel_mask',
              'frames','expected','short_frames','padding_errors','frames_per_s','payload_kbit_s','payload_bytes',
              'udp_sent','queue_drops','send_errors','format_ok','spi_restored'],p[1:])))
    # A setup rejection can happen before the reference feed starts. Preserve
    # the original failure and register evidence without inventing readings.
    reference_path=folder/'reference.json'
    reference=json.loads(reference_path.read_text(encoding='utf-8')) if reference_path.exists() else []
    values=[r['voltage_V'] for r in reference] if isinstance(reference,list) else [reference['voltage_V']]
    reference_mean=sum(values)/len(values) if values else None
    hashes={}
    for filename in ['transformer_compare.py','transformer_reference.py','transformer_record.py','plot_transformers.py']:
        path=Path(__file__).with_name(filename)
        if path.exists():hashes[filename]=hashlib.sha256(path.read_bytes()).hexdigest()
    result={'name':run['name'],'tool_version':run['tool_version'],'requested_options':run['arguments'],
      'observed_firmware_versions':[line.split(',',1)[1] for line in (folder/'serial.log').read_text(encoding='utf-8').splitlines() if line.startswith('TC_VERSION,')],
      'voltage_channels':phases,'MMode1_readback_hex':final['MMode1']['value'],
      'reference_statistics_V':{'minimum':min(values) if values else None,'mean':reference_mean,'maximum':max(values) if values else None,'readings':len(values)},
      'register_snapshots':snapshots,'calibration_windows':windows,'stability_windows':stability,'waveform_checks':waves,
      'run_success':run['success'],'calibration_requested':run['calibration_requested'],'stabilization_windows':stabilization,'firmware_limits':limits,
      'prepared_MMode1_hex':snapshots[1]['MMode1']['value'] if len(snapshots)>1 else None,
      'last_register_snapshot_is_not_necessarily_final_calibration':not run['success'],
      'margin_diagnostics':margins,'capture_statistics':captures,'raw_reference_scales':scales,
      'capture_pc_source_sha256':run.get('capture_pc_source_sha256','not recorded by this capture version'),
      'record_generation_pc_source_sha256':hashes,
      'interpretation':['PGA multiplier is decoded from actual MMode1 readback.',
        'Ugain relative-to-default is a register-code ratio, not an assumed analogue multiplier.',
        'DMA code margin is affected by gain settings; it does not prove analogue headroom.',
        'Physical ADC declaration, divider tolerance, peaks and pin limits require separate verification.',
        'Reference statistics include the whole run; calibration windows retain their own means.',
        'Captures are sequential and nominally timed; no simultaneous reference waveform was acquired.']}
    (folder/'settings.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    with (folder/'settings.csv').open('w',newline='',encoding='utf-8') as handle:
        writer=csv.writer(handle)
        writer.writerow(['name','channel','selected_for_run','PGA_multiplier','Ugain_hex','Ugain_decimal','Ugain_vs_default_ratio','MMode1_hex','reference_mean_V','secondary_reported_V','proposed_secondary_ceiling_V'])
        for channel,p in phases.items():
            writer.writerow([run['name'],channel,p['selected_for_this_run'],p['pga_multiplier'],p['ugain_code_hex'],p['ugain_code_dec'],
                p['ugain_relative_to_datasheet_default'],result['MMode1_readback_hex'],reference_mean,
                run['arguments'].get('secondary_v'),run['arguments'].get('secondary_test_ceiling_v')])
    return result

if __name__=='__main__':
    import argparse
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('run',type=Path)
    args=parser.parse_args();record_settings(args.run)
