#!/usr/bin/env python3
"""Convert the original transparent crest PNG to a multi-resolution Windows ICO.
Optional regeneration requires Pillow. Building the EXE uses the committed ICO."""
from pathlib import Path
from PIL import Image
from io import BytesIO
import struct as s
root=Path(__file__).resolve().parent.parent
source=Image.open(root/'assets/YAMche-icon.png').convert('RGBA')
sizes=(16,24,32,48,64,128,256)
images=[]
for size in sizes:
    im=source.resize((size,size),Image.Resampling.LANCZOS)
    if size>=128:
        f=BytesIO();im.save(f,format='PNG',optimize=True);payload=f.getvalue()
    else:
        # Legacy 32-bit BGRA DIB and AND mask; rows are bottom-up.
        color=im.transpose(Image.Transpose.FLIP_TOP_BOTTOM).tobytes('raw','BGRA')
        stride=((size+31)//32)*4
        mask=bytearray(stride*size)
        alpha=im.getchannel('A')
        for y in range(size):
            for x in range(size):
                if alpha.getpixel((x,size-1-y))==0:
                    mask[y*stride+x//8]|=128>>(x%8)
        payload=s.pack('<IiiHHIIiiII',40,size,size*2,1,32,0,len(color),0,0,0,0)+color+mask
    images.append(payload)
head=s.pack('<HHH',0,1,len(sizes));offset=6+16*len(sizes)
for size,payload in zip(sizes,images):
    head+=s.pack('<BBBBHHII',size%256,size%256,0,0,1,32,len(payload),offset)
    offset+=len(payload)
(root/'assets/YAMche.ico').write_bytes(head+b''.join(images))
print('Created',root/'assets/YAMche.ico',len(head)+sum(map(len,images)),'bytes')
