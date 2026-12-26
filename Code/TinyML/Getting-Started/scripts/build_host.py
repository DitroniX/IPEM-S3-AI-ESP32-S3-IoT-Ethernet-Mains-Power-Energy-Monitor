# Dave Williams, DitroniX | TinyML Getting Started 0.1.4 | https://ditronix.net
"""Optional maintainer build of the real TFLM interpreter on a computer.

Run pio run first to obtain the pinned library. This requires C/C++ compilers,
not TensorFlow's Python package. It never connects to or flashes a board.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import os
from pathlib import Path
import shutil
import subprocess


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--cxx',default=shutil.which('g++'))
    parser.add_argument('--cc',default=shutil.which('gcc'))
    parser.add_argument('--jobs',type=int,default=4)
    args=parser.parse_args()
    if not args.cxx or not args.cc:parser.error('Set --cxx and --cc to the installed C++ and C compiler paths.')
    project=Path(__file__).resolve().parents[1]
    library=project/'.pio/libdeps/tinyml_sine/Chirale_TensorFLowLite/src'
    if not library.is_dir():parser.error('Pinned library not found; run pio run in the project first.')
    build=project/'.host-build';build.mkdir(exist_ok=True)
    os.environ['PATH']=str(Path(args.cxx).resolve().parent)+os.pathsep+os.environ['PATH']
    excluded={'system_setup.cpp','all_ops_resolver.cpp','fake_micro_context.cpp','mock_micro_graph.cpp','test_helper_custom_ops.cpp','test_helpers.cpp','kernel_runner.cpp'}
    sources=[p for p in library.rglob('*') if p.suffix in {'.cpp','.c'} and p.name not in excluded and 'peripherals' not in p.relative_to(library).parts]
    sources.append(project/'tests/host/main.cpp')
    flags=['-O2','-ffunction-sections','-fdata-sections','-DARDUINO','-DIPEM_TINYML_HOST','-DTF_LITE_USE_CTIME','-I'+str(project/'tests/host'),'-I'+str(library),'-I'+str(library/'third_party/cmsis_nn/Include')]
    # Include application/header content in the cache key, not only .cpp mtime.
    application=b''.join(p.read_bytes() for folder in ['TinyML_Sine','tests/host'] for p in sorted((project/folder).glob('*')) if p.is_file())
    salt=hashlib.sha256(application+str(flags).encode()).hexdigest()

    def compile_one(source):
        key=hashlib.sha256((str(source)+salt).encode()+source.read_bytes()).hexdigest()[:24]
        target=build/(key+'.o')
        if target.exists():return target
        compiler=args.cc if source.suffix=='.c' else args.cxx
        standard='-std=c99' if source.suffix=='.c' else '-std=c++17'
        result=subprocess.run([compiler,standard,*flags,'-c',str(source),'-o',str(target)],capture_output=True,text=True,encoding='utf-8',errors='replace')
        if result.returncode:raise RuntimeError(str(source)+'\n'+result.stderr)
        return target

    print(f'Building {len(sources)} sources; this may take several minutes.',flush=True)
    with ThreadPoolExecutor(max_workers=max(1,args.jobs)) as pool:objects=list(pool.map(compile_one,sources))
    response=build/'objects.rsp'
    response.write_text('\n'.join('"'+str(p).replace('\\','/')+'"' for p in objects),encoding='utf-8')
    exe=build/('tinyml-host.exe' if os.name=='nt' else 'tinyml-host')
    subprocess.run([args.cxx,'-Wl,--gc-sections','@'+str(response),'-o',str(exe)],check=True)
    print('Host executable:',exe)
    print('If required, keep the compiler runtime/DLL directory on PATH when running it.')


if __name__=='__main__':main()
