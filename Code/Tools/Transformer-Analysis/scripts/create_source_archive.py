# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# Transformer Analysis utility 0.1.7-dev.1 | repository LICENSE applies.
"""Create the standalone source download; excludes builds and measurements."""
import hashlib
import json
from pathlib import Path
import zipfile


def main():
    """Package reviewed source types, not arbitrary files from a user's machine."""
    root=Path(__file__).resolve().parents[1]
    destination=root.parent/'IPEM-S3AI-Transformer-Analysis.zip'
    ignored={'.git','.pio','.venv','__pycache__','captures','plots','validation'}
    types={'.md','.py','.cpp','.h','.ini','.txt','.json','.properties'}
    files=[]
    for file in root.rglob('*'):
        relative=file.relative_to(root)
        if not file.is_file() or any(p in ignored for p in relative.parts):continue
        if any(p.startswith('.') for p in relative.parts) and relative.name!='.gitignore':continue
        if relative.name=='native-protocol.log' and relative.parts[:2]!=('tests','fixtures'):continue
        if file.suffix not in types and relative.name not in {'.gitignore','LICENSE','native-protocol.log'}:continue
        if relative.name=='PACKAGE_MANIFEST.json':continue
        files.append(file)
    files.sort(key=lambda p:p.relative_to(root).as_posix())
    manifest={'package_version':'0.1.7-dev.1','status':'DEVELOPMENT SOURCE; RECORDED PMA BENCH CHECKS',
              'files':{f.relative_to(root).as_posix():hashlib.sha256(f.read_bytes()).hexdigest() for f in files}}
    manifest_path=root/'PACKAGE_MANIFEST.json'
    manifest_path.write_text(json.dumps(manifest,indent=2)+'\n',encoding='utf-8')
    files.append(manifest_path)
    with zipfile.ZipFile(destination,'w',compression=zipfile.ZIP_DEFLATED) as archive:
        for file in files:archive.write(file,(Path(root.name)/file.relative_to(root)).as_posix())
    with zipfile.ZipFile(destination) as archive:
        assert archive.testzip() is None
        for name,digest in manifest['files'].items():
            assert hashlib.sha256(archive.read(root.name+'/'+name)).hexdigest()==digest
    print(f'Prepared {destination.name}: {len(files)} source files; archive hashes verified. Nothing published.')


if __name__=='__main__':main()
