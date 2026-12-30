# Dave Williams, DitroniX 2019-2026 | https://ditronix.net
# Transformer Analysis utility 0.1.7-dev.1 | repository LICENSE applies.
"""Refresh README trees from tracked inventory plus prepared Tools files.

No Git writes, staging or publishing. Supports sparse checkouts through read-only
git ls-files. A standalone download updates only its own README by default.
"""
import argparse
from pathlib import Path
import re
import subprocess

IGNORED={'.git','.pio','.venv','__pycache__','captures','plots','validation'}


def usable(relative):
    """Exclude generated/private outputs, not ordinary source and documentation."""
    return not any(p in IGNORED for p in relative.parts) and relative.suffix not in {'.pyc','.exe'} and relative.name!='native-protocol.log'


def inventory(root, repository=None):
    """Merge cached Git paths with local sources; includes untracked new tools."""
    files={p.relative_to(root) for p in root.rglob('*') if p.is_file() and usable(p.relative_to(root))}
    if repository:
        result=subprocess.run(['git','-C',str(repository),'ls-files','-z','--','Code'],capture_output=True,check=True)
        for name in result.stdout.decode('utf-8').split('\0'):
            if name.startswith('Code/'):
                relative=Path(name[5:])
                if usable(relative):files.add(relative)
    return files


def tree(root_name,files):
    """Emit deterministic, directories-first Unicode tree lines from file paths."""
    nodes={}
    for file in files:
        branch=nodes
        for part in file.parts:branch=branch.setdefault(part,{})
    lines=[root_name+'/']
    def walk(branch,prefix=''):
        entries=sorted(branch,key=lambda n:(not bool(branch[n]),n.casefold()))
        for i,name in enumerate(entries):
            last=i==len(entries)-1;child=branch[name]
            lines.append(prefix+('└── ' if last else '├── ')+name+('/' if child else ''))
            if child:walk(child,prefix+('    ' if last else '│   '))
    walk(nodes)
    return '\n'.join(lines)


def update(readme, content):
    """Replace the designated tree, preserving all surrounding reader guidance."""
    if not readme.exists():return
    text=readme.read_text(encoding='utf-8')
    marked='<!-- ditronix-project-tree -->\n```text\n'+content+'\n```\n<!-- /ditronix-project-tree -->'
    pattern=r'<!-- ditronix-project-tree -->.*?<!-- /ditronix-project-tree -->'
    if re.search(pattern,text,re.S):text=re.sub(pattern,lambda _:marked,text,flags=re.S)
    elif re.search(r'## Firmware tree\s*```text.*?```',text,re.S):
        text=re.sub(r'## Firmware tree\s*```text.*?```',lambda _:'## Complete firmware tree\n\n'+marked,text,count=1,flags=re.S)
    else:text+='\n\n## Complete firmware tree\n\n'+marked+'\n'
    # An old second miniature tree is superseded by the complete inventory.
    text=re.sub(r'\n<!-- codex-code-tree -->.*?<!-- /codex-code-tree -->\s*','\n',text,flags=re.S)
    if not text.rstrip().endswith('DitroniX.net'):text=text.rstrip()+'\n\nDitroniX.net\n'
    readme.write_text(text,encoding='utf-8')


def main():
    """Always update this package; update ancestor indexes only when appropriate."""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--code-root',type=Path)
    parser.add_argument('--inventory-repo',type=Path)
    args=parser.parse_args()
    package=Path(__file__).resolve().parents[1]
    update(package/'README.md',tree(package.name,inventory(package)))
    if package.parent.name=='Tools':update(package.parent/'README.md',tree('Tools',inventory(package.parent)))
    root=args.code_root
    if root is None and package.parent.name=='Tools' and package.parent.parent.name=='Code':root=package.parent.parent
    if root:
        root=root.resolve()
        repository=args.inventory_repo
        if repository is None and (root.parent/'.git').exists():repository=root.parent
        update(root/'README.md',tree('Code',inventory(root,repository)))
    print('Complete firmware trees refreshed from the source inventory; no Git changes submitted.')


if __name__=='__main__':main()
