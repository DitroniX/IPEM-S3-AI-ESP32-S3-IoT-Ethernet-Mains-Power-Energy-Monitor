"""DitroniX.net | Replay saved voltage captures offline; never opens a COM port."""
import argparse
import json
from pathlib import Path
import subprocess
import sys

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', type=Path, required=True, help='New output directory')
    parser.add_argument('--run', help='One capture folder name; omit to replay all captures')
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    folders = sorted((root / 'captures').iterdir())
    if args.run:
        folders = [folder for folder in folders if folder.name == args.run]
        if not folders:
            parser.error('Unknown capture name')
    args.out.mkdir(parents=True, exist_ok=False)
    for folder in folders:
        diagnostic = folder / 'diagnostic.json'
        residual = diagnostic.exists() and json.loads(diagnostic.read_text(encoding='utf-8')).get('diagnostic_kind') not in ('extended-range', 'out-of-range')
        script = 'plot_residual.py' if residual else 'plot_transformers.py'
        command = [sys.executable, str(Path(__file__).with_name(script)), str(folder), '--out', str(args.out / folder.name / 'waveform')]
        subprocess.run(command, check=True)
        if not residual:
            subprocess.run([sys.executable, str(Path(__file__).with_name('plot_voltage_channels.py')), str(folder), '--out', str(args.out / folder.name / 'channels')], check=True)
    print(f'Replayed {len(folders)} captures without hardware access.')

if __name__ == '__main__':
    main()
