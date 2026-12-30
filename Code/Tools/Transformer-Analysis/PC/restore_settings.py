# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# Transformer Analysis utility 0.1.7-dev.1 | GPL: see ../LICENSE.
# Restore the prepared board snapshot and verify it against the saved run.
# Analysis: https://docs.ditronix.net/projects/ipem-s3-ai/AC-Mains-Transformer-Analysis
"""Explicit restoration after a successful capture; no capture or calibration.

Use the same board without resetting it between capture and restoration.
The firmware owns the original full-block snapshot. This tool requests restore;
it never guesses defaults or blindly writes gain words from an unrelated file.
"""
import argparse
import json
from pathlib import Path

from _version import VERSION
from transformer_compare import BoardSession, save_registers


def main(argv=None):
    """Validate the original evidence before opening the port, then verify restore."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--version',action='version',version=VERSION)
    parser.add_argument('--port',required=True,help='Same board port used for the saved run')
    parser.add_argument('--run',type=Path,required=True,help='Completed capture folder with registers.json')
    parser.add_argument('--out',type=Path,required=True,help='New restoration evidence folder')
    args=parser.parse_args(argv)
    # Refuse incomplete/missing evidence before touching any device.
    original=json.loads((args.run/'registers.json').read_text(encoding='utf-8'))[0]
    if not all(name in original for name in ['MMode1','UgainA','UgainB','UgainC','CS3']):
        raise ValueError('The run does not contain the required original register snapshot')
    args.out.mkdir(parents=True,exist_ok=False)
    board=None
    record={'tool_version':VERSION,'source_run':str(args.run),'restored_and_verified':False}
    try:
        board=BoardSession(args.port,args.out)
        for command in ['version','restore','registers','rw']:
            board.command(command,timeout=8)
        save_registers(args.out)
        actual=json.loads((args.out/'registers.json').read_text(encoding='utf-8'))[-1]
        if actual!=original:
            raise RuntimeError('Restored readback differs from the saved original snapshot; retain evidence')
        record['restored_and_verified']=True
        print('Original snapshot verified; final SPI read/write passed. Port will close.')
    except BaseException as exc:
        record['error']=f'{type(exc).__name__}: {exc}'
        raise
    finally:
        if board:
            board.close()
        (args.out/'restoration.json').write_text(json.dumps(record,indent=2)+'\n',encoding='utf-8')


if __name__=='__main__':
    main()
