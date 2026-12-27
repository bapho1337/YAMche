#!/usr/bin/env python3
"""Check the exact ICO images and resource directory embedded in the Windows executable."""
from pathlib import Path
import struct as s
import os
root=Path(__file__).resolve().parent.parent
ico=(root/'assets/YAMche.ico').read_bytes()
res,typ,count=s.unpack_from('<HHH',ico)
assert (res,typ,count)==(0,1,7)
expected={}
for i,size in enumerate([16,24,32,48,64,128,256]):
    w,h,colors,z,planes,bits,n,pos=s.unpack_from('<BBBBHHII',ico,6+16*i)
    assert (w or 256)==(h or 256)==size and (planes,bits)==(1,32)
    payload=ico[pos:pos+n];assert len(payload)==n
    if size>=128:
        assert payload[:8]==b'\x89PNG\r\n\x1a\n'
        assert s.unpack_from('>II',payload,16)==(size,size)
    else:
        assert s.unpack_from('<IiiHH',payload)==(40,size,size*2,1,32)
        assert len(payload)==40+size*size*4+((size+31)//32)*4*size
        alphas=payload[43:40+size*size*4:4];assert any(a==0 for a in alphas) and any(a==255 for a in alphas)
    expected[i+1]=(w,h,colors,z,planes,bits,n,payload)
exe=Path(os.environ.get('YAMCHE_TEST_EXE',str(root/'build'/'YAMche-review.exe'))).read_bytes()
pe=s.unpack_from('<I',exe,60)[0]
assert exe[pe:pe+4]==b'PE\0\0'
num=s.unpack_from('<H',exe,pe+6)[0];opt=pe+24
assert s.unpack_from('<H',exe,opt)[0]==0x20b
resource_rva,resource_size=s.unpack_from('<II',exe,opt+128)
section_start=opt+s.unpack_from('<H',exe,pe+20)[0]
sections={}
for i in range(num):
    name,virtual_size,rva,raw_size,raw_off,*_=s.unpack_from('<8sIIIIIIHHI',exe,section_start+40*i)
    sections[name.rstrip(b'\0')]=(virtual_size,rva,raw_size,raw_off)
size,rva,rawsize,off=sections[b'.rsrc']
assert rva<=resource_rva and resource_rva-rva+resource_size<=min(size,rawsize)
start=off+resource_rva-rva
data=exe[start:start+resource_size];assert len(data)==resource_size
def entries(o):
    named,ids=s.unpack_from('<HH',data,o+12)
    assert named==0
    return dict(s.unpack_from('<II',data,o+16+8*i) for i in range(ids))
def child(o):
    assert o&0x80000000
    return o&0x7fffffff
def leaf(o):
    assert not o&0x80000000
    p,n,cp,z=s.unpack_from('<IIII',data,o)
    assert resource_rva<=p and p-resource_rva+n<=len(data)
    return data[p-resource_rva:p-resource_rva+n]
types=entries(0);assert {3,14}.issubset(types)
icons=entries(child(types[3]));assert set(icons)==set(expected)
for k,node in icons.items():
    lang=entries(child(node));assert set(lang)=={1033}
    assert leaf(lang[1033])==expected[k][-1]
group_type=entries(child(types[14]));assert set(group_type)=={101}
group=leaf(entries(child(group_type[101]))[1033])
assert s.unpack_from('<HHH',group)==(0,1,7)
for i in range(7):
    w,h,colors,z,planes,bits,n,k=s.unpack_from('<BBBBHHIH',group,6+i*14)
    assert k==i+1 and (w,h,colors,z,planes,bits,n)==expected[k][:-1]
print("PASS: seven valid icon sizes and exact RT_ICON / RT_GROUP_ICON resources embedded in Win64 PE")
