#!/usr/bin/env python3
"""Build for security review with the conventional MinGW-w64 toolchain.
No download, execution, packing, signing or publication is performed."""
from pathlib import Path
import argparse, shutil, subprocess, tempfile, hashlib

root=Path(__file__).resolve().parent.parent
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--output',type=Path,default=root/'build'/'YAMche-review.exe')
args=p.parse_args()
target=args.output.resolve()
gcc=shutil.which('x86_64-w64-mingw32-gcc')
windres=shutil.which('x86_64-w64-mingw32-windres')
if not gcc or not windres:
    p.error('MinGW-w64 GCC and windres are required; no binary was built.')
target.parent.mkdir(parents=True,exist_ok=True)
with tempfile.TemporaryDirectory() as tmp:
    tmp=Path(tmp)
    rc=tmp/'icon.rc'
    rc.write_text('LANGUAGE 9, 1\n101 ICON "'+(root/'assets'/'YAMche.ico').as_posix()+'"\n',encoding='utf-8')
    res=tmp/'icon.o'
    subprocess.run([windres,'--input-format=rc','--output-format=coff',str(rc),str(res)],check=True,cwd=root)
    subprocess.run([gcc,'-std=c11','-O2','-fshort-wchar',
        '-DYAMCHE_STANDARD_TOOLCHAIN=1','-fstack-protector-strong',
        '-mwindows','-static','-static-libgcc','-Wl,--dynamicbase,--nxcompat,--high-entropy-va,--no-insert-timestamp',
        str(root/'src'/'gui.c'),str(res),'-o',str(target),
        '-lkernel32','-luser32','-lgdi32','-lshell32','-lole32'],check=True,cwd=root)
print('UNRELEASED SECURITY REVIEW BUILD — do not distribute or execute on a personal computer.')
print(target)
print('SHA-256',hashlib.sha256(target.read_bytes()).hexdigest())
