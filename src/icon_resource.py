"""Produce a Win32 PE resource section with RT_ICON and RT_GROUP_ICON entries."""
import struct as s

def make_resource(ico:bytes,rva:int,group_id:int=101,lang:int=1033)->bytearray:
    reserved,kind,count=s.unpack_from('<HHH',ico,0)
    if reserved or kind!=1 or not 1<=count<=32 or len(ico)<6+16*count:
        raise ValueError('invalid ICO directory')
    icons=[]
    group=bytearray(s.pack('<HHH',0,1,count))
    for i in range(count):
        w,h,colors,zero,planes,bits,size,offset=s.unpack_from('<BBBBHHII',ico,6+16*i)
        if zero or not size or offset<6+16*count or offset+size>len(ico):
            raise ValueError('invalid ICO image range')
        icons.append(ico[offset:offset+size])
        group+=s.pack('<BBBBHHIH',w,h,colors,zero,planes,bits,size,i+1)
    data=bytearray()
    def allocate(n:int)->int:
        data.extend(b'\0'*((-len(data))%4))
        start=len(data);data.extend(b'\0'*n);return start
    def directory(ids):
        off=allocate(16+8*len(ids))
        s.pack_into('<IIHHHH',data,off,0,0,0,0,0,len(ids))
        for j,key in enumerate(ids):
            s.pack_into('<I',data,off+16+8*j,key)
        return off
    def target(directory_offset,index,offset,child=False):
        s.pack_into('<I',data,directory_offset+20+8*index,offset|(0x80000000 if child else 0))
    root=directory([3,14])
    icon_type=directory(list(range(1,count+1)))
    group_type=directory([group_id])
    target(root,0,icon_type,True);target(root,1,group_type,True)
    leaves=[]
    for i,payload in enumerate(icons):
        node=directory([lang]);target(icon_type,i,node,True);leaves.append((node,payload))
    node=directory([lang]);target(group_type,0,node,True);leaves.append((node,group))
    entries=[]
    for node,payload in leaves:
        e=allocate(16);target(node,0,e);entries.append((e,payload))
    for e,payload in entries:
        offset=allocate(len(payload));data[offset:offset+len(payload)]=payload
        s.pack_into('<IIII',data,e,rva+offset,len(payload),0,0)
    return data
