# Dave Williams, DitroniX | TinyML Getting Started 0.1.4 | https://ditronix.net
"""Verify the unchanged sketch with real TFLM; optionally save host examples.

This test runs a local executable only. It never opens a COM port or a board.
Timing belongs to the host computer, not the ESP32-S3.
"""
import argparse
import csv
import io
import json
from pathlib import Path
import re
import subprocess


def run(executable,commands):
    result=subprocess.run([str(executable)],input=commands,capture_output=True,text=True,encoding='utf-8',timeout=30,check=True)
    return result.stdout


def results(text):
    return [dict(re.findall(r'(\w+)=([^\s]+)',line)) for line in text.splitlines() if line.startswith('RESULT ')]


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('executable',type=Path)
    parser.add_argument('--save-examples',type=Path)
    args=parser.parse_args()
    exe=args.executable.resolve()
    text=run(exe,'predict 1.57\npredict 4.71\ninfo\nversion\nhelp\n')
    rows=results(text)
    assert len(rows)==19 and '0.1.4' in text and 'ERROR:' not in text
    used=re.search(r'arena_reserved=(\d+) arena_used=(\d+)',text)
    assert used and 0<int(used[2])<=int(used[1])
    assert all(-128<=int(r['q'])<=127 for r in rows)
    assert max(float(r['abs_error']) for r in rows)<0.2  # Educational model, not precision maths.
    assert rows[16]['clipped']=='yes'
    assert float(rows[-2]['predicted'])>0.8 and float(rows[-1]['predicted'])<-.8
    invalid=run(exe,'predict nan\npredict inf\npredict -1\npredict 7\npredict text\npredict 1junk\nunknown\n')
    assert invalid.count('ERROR:')==7 and len(results(invalid))==17
    recovery=run(exe,'x'*100+'\r\npredict 1.57\r\n')
    assert recovery.count('ERROR: command too long')==1 and len(results(recovery))==18
    led=subprocess.run([str(exe),'--led-check'],capture_output=True,text=True,encoding='utf-8',timeout=30,check=True)
    assert 'LED_LOGIC_CHECK,PASS' in led.stdout
    record={'version':'0.1.4','mode':'host verification; not a physical IPEM capture','checks':{
        'startup_and_commands':'PASS','arena_bounds':'PASS','int8_input_bounds':'PASS',
        '17_point_sweep_and_endpoint_saturation':'PASS','model_predictions':'PASS',
        'invalid_text_nonfinite_and_range_rejection':'PASS','CRLF_and_overlong_line_recovery':'PASS','heartbeat_RGB_timing_and_dim_levels':'PASS'},
        'sweep_max_absolute_error':max(float(r['abs_error']) for r in rows[:17]),
        'sweep_mean_absolute_error':sum(float(r['abs_error']) for r in rows[:17])/17}
    if args.save_examples:
        folder=args.save_examples;folder.mkdir(parents=True,exist_ok=True)
        preface='HOST VERIFICATION - actual TFLM interpreter on a computer, not an IPEM serial capture.\nThe firmware banner names the intended board. All invoke_us and arena_used values below are host-run values.\n\n'
        (folder/'host-output.txt').write_text(preface+text,encoding='utf-8')
        with (folder/'host-sweep.csv').open('w',encoding='utf-8',newline='') as stream:
            writer=csv.DictWriter(stream,fieldnames=list(rows[0]));writer.writeheader();writer.writerows(rows[:17])
        (folder/'HOST_VALIDATION.json').write_text(json.dumps(record,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(record,indent=2))


if __name__=='__main__':main()
