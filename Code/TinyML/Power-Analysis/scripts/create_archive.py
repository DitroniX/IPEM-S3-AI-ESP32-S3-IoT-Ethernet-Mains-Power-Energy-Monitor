# Dave Williams, DitroniX | https://ditronix.net | TinyML Power Analysis
"""Create a source/model/document ZIP; exclude builds and private recordings."""
from pathlib import Path
import hashlib,json,zipfile,re
project=Path(__file__).resolve().parents[1]
excluded={'.pio','.host-build','.venv','__pycache__','.git','captures'}
files=sorted(p for p in project.rglob('*') if p.is_file() and not excluded.intersection(p.relative_to(project).parts)
             and p.suffix.lower() not in {'.pyc','.exe','.o','.bin','.elf','.zip'} and p.name!='PACKAGE_MANIFEST.json')
version=re.search(r'VERSION\[\]="([^"]+)"',(project/'include/board_config.h').read_text(encoding='utf-8')).group(1)
manifest={'version':version,'contents':'Commented source, untrained template, separate documented bench model, tools and guides; no executable build',
          'files':[{'path':p.relative_to(project).as_posix(),'bytes':p.stat().st_size,'sha256':hashlib.sha256(p.read_bytes()).hexdigest()} for p in files]}
target=project/'PACKAGE_MANIFEST.json';target.write_text(json.dumps(manifest,indent=2)+'\n',encoding='utf-8')
archive=project.parent/'IPEM-S3AI-TinyML-Power-Analysis.zip'
with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as z:
    for file in files+[target]:z.write(file,'Power-Analysis/'+file.relative_to(project).as_posix())
with zipfile.ZipFile(archive) as z:assert z.testzip() is None
print(f'{archive.name}: {len(files)+1} files, {archive.stat().st_size} bytes; CRC PASS')
