# Dave Williams, DitroniX | TinyML Getting Started 0.1.4 | https://ditronix.net
"""Create a source-only ZIP and checksum manifest; never include build folders."""
import hashlib
import json
from pathlib import Path
import zipfile

project=Path(__file__).resolve().parents[1]
excluded={'.pio','.host-build','.venv','__pycache__','.git'}
files=sorted(p for p in project.rglob('*') if p.is_file() and not excluded.intersection(p.relative_to(project).parts) and p.suffix not in {'.pyc','.exe','.o','.bin','.elf','.zip'} and p.name!='PACKAGE_MANIFEST.json')
manifest={'version':'0.1.4','archive_kind':'source, documentation and labelled board/host outputs; no board binary','files':[{'path':p.relative_to(project).as_posix(),'sha256':hashlib.sha256(p.read_bytes()).hexdigest(),'bytes':p.stat().st_size} for p in files]}
target=project/'PACKAGE_MANIFEST.json';target.write_text(json.dumps(manifest,indent=2)+'\n',encoding='utf-8')
archive=project.parent/'IPEM-S3AI-TinyML-Getting-Started.zip'
with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as bundle:
    for file in files+[target]:bundle.write(file,'Getting-Started/'+file.relative_to(project).as_posix())
with zipfile.ZipFile(archive) as bundle:assert bundle.testzip() is None
print(f'Created {archive.name}: {len(files)+1} source/document/output files; {archive.stat().st_size} bytes.')
