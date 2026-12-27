#!/usr/bin/env python3
"""Run reproducible synthetic save and local package parser tests on Linux."""
from pathlib import Path
import os, subprocess, tempfile, zlib, random
root=Path(__file__).resolve().parent.parent
os.chdir(root)
subprocess.run(["python3","tests/fixture.py"],check=True)
if os.environ.get("YAMCHE_TEST_EXE"):
    subprocess.run(["python3","tests/test_icon_resource.py"],check=True)
else:
    print("SKIP: PE resource verification (set YAMCHE_TEST_EXE to a review build); running source tests")
with tempfile.TemporaryDirectory() as dest:
    d=Path(dest)
    for name in ("test","test_catalog","test_zip","test_images","test_bulk","test_overwrite"):
        subprocess.run(["gcc","-O2",f"tests/{name}.c","-o",str(d/name)],check=True)
    subprocess.run([str(d/"test")],check=True)
    subprocess.run([str(d/"test_catalog")],check=True)
    subprocess.run([str(d/"test_bulk")],check=True)
    subprocess.run([str(d/"test_overwrite")],check=True)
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
    # No imported game artwork: generate color patterns and compressed blocks.
    import struct as s, binascii
    def chunk(tag, data):
        return s.pack(">I",len(data))+tag+data+s.pack(">I",binascii.crc32(tag+data)&0xffffffff)
    def png(w,h,depth,kind,rows,extra=b""):
        data=zlib.compress(rows)
        return b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",s.pack(">IIBBBBB",w,h,depth,kind,0,0,0))+extra+chunk(b"IDAT",data[:5])+chunk(b"IDAT",data[5:])+chunk(b"IEND",b"")
    def check(data,w,h,pixels):
        (d/"image").write_bytes(data)
        subprocess.run([str(d/"test_images"),str(d/"image"),str(d/"pixels")],check=True)
        assert (d/"pixels").read_bytes()==s.pack("<"+"I"*(len(pixels)+2),w,h,*pixels)
    # All PNG row filters, exact unpremultiplied alpha.
    rows=[bytes([255,0,0,255, 0,255,0,128]),bytes([0,0,255,255, 255,255,0,0]),bytes([20,30,40,50,60,70,80,90]),bytes([1,2,3,4,5,6,7,8]),bytes([100,120,140,160,180,200,220,240])]
    def pa(a,b,c):
        p=a+b-c;return min((a,b,c),key=lambda x:abs(p-x))
    encoded=b""
    for y,row in enumerate(rows):
        encoded+=bytes([y])
        for x,v in enumerate(row):
            a=row[x-4] if x>=4 else 0;u=rows[y-1][x] if y else 0;c=rows[y-1][x-4] if x>=4 and y else 0
            encoded+=bytes([(v-[0,a,u,(a+u)//2,pa(a,u,c)][y])&255])
    pixels=[(row[x+3]<<24)|(row[x]<<16)|(row[x+1]<<8)|row[x+2] for row in rows for x in (0,4)]
    check(png(2,5,8,6,encoded),2,5,pixels)
    check(png(4,1,2,3,b"\0\x1b",chunk(b"PLTE",b"\xff\0\0\0\xff\0\0\0\xff\xff\xff\xff")+chunk(b"tRNS",b"\xff\x80\x00")),4,1,[0xffff0000,0x8000ff00,0x000000ff,0xffffffff])
    # Bottom-up 24-bit BMP with transparent legacy color key.
    bmpdata=b"\xff\x00\xff\x00\x00\xff\0\0"
    bmp=b"BM"+s.pack("<IHHI",54+len(bmpdata),0,0,54)+s.pack("<IiiHHIIiiII",40,2,1,1,24,0,len(bmpdata),0,0,0,0)+bmpdata
    check(bmp,2,1,[0x00ff00ff,0xffff0000])
    # DDS BC1 and BC3: solid red; BC3 alpha endpoints.
    def dds(four,payload):
        hdr=bytearray(128);hdr[:4]=b"DDS ";s.pack_into("<I",hdr,4,124);s.pack_into("<II",hdr,12,4,4);s.pack_into("<II",hdr,76,32,4);hdr[84:88]=four
        return bytes(hdr)+payload
    c=s.pack("<HHI",0xf800,0x07e0,0)
    check(dds(b"DXT1",c),4,4,[0xffff0000]*16)
    check(dds(b"DXT5",b"\x80\xff"+b"\0"*6+c),4,4,[0x80ff0000]*16)
    for invalid in [b"not an image",bmp[:-1],dds(b"DXT1",c[:-1]),png(5000,1,8,6,b"\0"),png(1,1,8,6,b"\x09\0\0\0\0")]:
        (d/"image").write_bytes(invalid)
        subprocess.run([str(d/"test_images"),str(d/"image"),"bad"],check=True)
    print("PASS: synthetic PNG (all filters, indexed transparency), BMP, DDS BC1/BC3, alpha compositing, malformed-image rejection")
