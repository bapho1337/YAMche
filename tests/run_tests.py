#!/usr/bin/env python3
"""Run reproducible synthetic save and local package parser tests on Linux."""
from pathlib import Path
import os, subprocess, tempfile, zlib, random
root=Path(__file__).resolve().parent.parent
os.chdir(root)
subprocess.run(["python3","tests/fixture.py"],check=True)
with tempfile.TemporaryDirectory() as dest:
    d=Path(dest)
    for name in ("test","test_catalog","test_zip"):
        subprocess.run(["gcc","-O2",f"tests/{name}.c","-o",str(d/name)],check=True)
    subprocess.run([str(d/"test")],check=True)
    subprocess.run([str(d/"test_catalog")],check=True)
    rng=random.Random(42)
    for level in [0,1,6,9]:
        for strategy in [zlib.Z_FIXED,zlib.Z_DEFAULT_STRATEGY,zlib.Z_HUFFMAN_ONLY]:
            for raw in [b"ABCD"*20000,bytes(rng.randrange(256) for _ in range(10000)),b"Hello"]:
                c=zlib.compressobj(level,zlib.DEFLATED,-15,8,strategy)
                (d/"compressed").write_bytes(c.compress(raw)+c.flush())
                for n in [len(raw),min(32,len(raw))]:
                    subprocess.run([str(d/"test_zip"),str(d/"compressed"),str(d/"out"),str(n)],check=True)
                    assert (d/"out").read_bytes()==raw[:n]
    print("PASS: raw DEFLATE full and prefix tests")
