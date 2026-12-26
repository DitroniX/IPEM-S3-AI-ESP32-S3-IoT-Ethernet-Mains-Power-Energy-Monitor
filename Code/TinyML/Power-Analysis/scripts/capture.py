# Dave Williams, DitroniX | https://ditronix.net | TinyML Power Analysis
"""Record one labelled bench session without changing E36 gains or GPIO roles.

Close other serial monitors first. Keep wiring fixed. Change load state only
between recordings. Outputs include raw serial, JSON settings and feature CSV.
The initial settling interval is excluded from training windows.
"""
import argparse
import csv
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import time
import uuid


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--port',required=True)
    p.add_argument('--label',choices=['idle','running'],required=True)
    p.add_argument('--seconds',type=float,default=45)
    p.add_argument('--settle',type=float,default=10)
    p.add_argument('--notes',default='')
    p.add_argument('--output',type=Path,required=True)
    a=p.parse_args()
    if a.seconds<30 or a.settle<8:p.error('Use at least 30 seconds total and 8 seconds settling')
    import serial
    a.output.mkdir(parents=True,exist_ok=False)
    recording_id=str(uuid.uuid4());started=datetime.now(timezone.utc).isoformat()
    rows=[];settings=None;settings_id=None;seen=set();raw=bytearray();pending=bytearray()
    failure=None;last_data=time.monotonic();begin=time.monotonic()
    port=serial.Serial(port=None,baudrate=115200,timeout=.1,write_timeout=1)
    port.port=a.port;port.dtr=port.rts=False
    try:
        port.open();port.write(b'stream on\nregs\nstatus\n');port.flush()
        while time.monotonic()-begin<a.seconds:
            chunk=port.read(8192);raw.extend(chunk);pending.extend(chunk)
            if len(pending)>65536:raise RuntimeError('No complete serial line within buffer bound')
            while b'\n' in pending:
                line,_,pending=pending.partition(b'\n')
                text=line.decode('utf-8',errors='replace').strip()
                if text.startswith('TP_SETTINGS '):settings=json.loads(text[len('TP_SETTINGS '):])
                if not text.startswith('TP_DATA '):continue
                d=json.loads(text[len('TP_DATA '):]);last_data=time.monotonic()
                if d.get('schema')!=1:raise RuntimeError('Unsupported data schema')
                if settings_id is None:settings_id=d['settings_id']
                if d['settings_id']!=settings_id:raise RuntimeError('Settings changed during recording')
                if time.monotonic()-begin<a.settle:continue
                if not d['valid'] or not d['voltage_present'] or d['age_ms']>1500:
                    raise RuntimeError('Missing/stale sensing data; recording rejected')
                if not d['feature_ready'] or d['feature_age_ms']>1500 or d['feature_id'] in seen:continue
                seen.add(d['feature_id'])
                row={key:d[key] for key in ['settings_id','feature_id','mean_voltage','mean_current','current_cv']}
                row.update(label=a.label,recording_id=recording_id,host_utc=datetime.now(timezone.utc).isoformat())
                rows.append(row)
                print(f"window={d['feature_id']} V={d['mean_voltage']:.2f} I={d['mean_current']:.5f} CV={d['current_cv']:.5f}",flush=True)
            if time.monotonic()-last_data>3:raise RuntimeError('No TP_DATA response for three seconds')
        if len(rows)<5:raise RuntimeError('Fewer than five clean non-overlapping feature windows')
        if not settings or settings['settings_id']!=settings_id:raise RuntimeError('Matching register settings not received')
    except BaseException as e:
        failure=f'{type(e).__name__}: {e}'
    finally:
        if port.is_open:port.close()
    fields=['label','recording_id','host_utc','settings_id','feature_id','mean_voltage','mean_current','current_cv']
    with (a.output/'features.csv').open('w',encoding='utf-8',newline='') as stream:
        writer=csv.DictWriter(stream,fieldnames=fields);writer.writeheader();writer.writerows(rows)
    (a.output/'serial.log').write_bytes(raw)
    (a.output/'settings.json').write_text(json.dumps(settings,indent=2)+'\n',encoding='utf-8')
    report={'schema':1,'recording_id':recording_id,'label':a.label,'started_utc':started,'notes':a.notes,
            'duration_seconds':a.seconds,'settle_seconds':a.settle,'clean_windows':len(rows),
            'settings_id':settings_id,'quality_ok':failure is None,'failure':failure,
            'serial_sha256':hashlib.sha256(raw).hexdigest(),
            'time_basis':'Host reception time; not independently timed ADC samples',
            'calibration':'Existing E36 gain registers plus recorded S3 multipliers; independent calibration is a separate check'}
    (a.output/'capture.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    if failure:raise SystemExit(f'Recording rejected: {failure}; diagnostic files preserved')
    print(f'Capture complete: {len(rows)} windows. Port closed. DitroniX.net')


if __name__=='__main__':main()
