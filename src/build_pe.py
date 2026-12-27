"""Build a dependency-free Windows x64 desktop executable from the freestanding C source."""
import struct as s, subprocess as sp, pathlib as p
from icon_resource import make_resource
base = p.Path(__file__).resolve().parent
def run(*a): return sp.check_output(a, cwd=base, text=True)
run('gcc','-c','gui.c','-o','gui.o','-std=c11','-Os','-fshort-wchar','-ffreestanding','-fno-stack-protector','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-fpie','-mno-red-zone','-fstack-clash-protection')
dlls = {
 'KERNEL32': 'CloseHandle CreateDirectoryW CreateFileW DeleteFileW ExitProcess FindClose FindFirstFileW FindNextFileW FlushFileBuffers GetCurrentDirectoryW GetEnvironmentVariableW GetFileAttributesW GetFileSizeEx GetModuleFileNameW GetModuleHandleW GetProcessHeap HeapAlloc HeapFree MultiByteToWideChar MoveFileExW ReadFile SetFilePointerEx WideCharToMultiByte WriteFile',
 'USER32': 'BeginPaint EndPaint GetClientRect InvalidateRect DrawTextW CreateWindowExW DefWindowProcW DispatchMessageW EnableWindow GetMessageW GetWindowTextW LoadCursorW LoadIconW LoadImageW MessageBoxW PostQuitMessage RegisterClassExW SendMessageW SetProcessDPIAware SetWindowTextW ShowWindow TranslateMessage UpdateWindow',
 'GDI32': 'GetStockObject StretchDIBits SetBkMode SetTextColor SelectObject',
 'SHELL32': 'ShellExecuteW SHBrowseForFolderW SHGetPathFromIDListW',
 'OLE32': 'CoTaskMemFree',
}
dlls={d:v.split() for d,v in dlls.items()}
expected={f'__imp_{f}' for v in dlls.values() for f in v}
actual={v.split()[-1] for v in run('nm','-u','gui.o').splitlines()}
assert actual==expected,(actual-expected,expected-actual)
a=['.section .idata,"aw"','.balign 8','.globl imp_start','imp_start:','.zero '+str(20*(len(dlls)+1)),'.balign 8']
for d,v in dlls.items():
 a += [f'.globl ilt_{d}',f'ilt_{d}:',f'.zero {8*(len(v)+1)}']
a+=['.globl iat_start','iat_start:']
for d,v in dlls.items():
 a += [f'.globl iat_{d}',f'iat_{d}:']
 for f in v:a += [f'.globl __imp_{f}',f'__imp_{f}: .quad 0']
 a+=['.quad 0']
a+=['.globl iat_end','iat_end:','.globl names_start','names_start:','.zero 4096','.section .note.GNU-stack,"",@progbits']
(base/'imports.s').write_text('\n'.join(a)+'\n')
run('as','--64','-o','imports.o','imports.s')
run('ld','-T','link.ld','-o','gui.elf','gui.o','imports.o')
sym={}
for ln in run('nm','-n','gui.elf').splitlines():
 t=ln.split()
 if len(t)==3:sym[t[2]]=int(t[0],16)
elf=(base/'gui.elf').read_bytes()
shoff,=s.unpack_from('<Q',elf,40)
shentsize,shnum,shstrndx=s.unpack_from('<HHH',elf,58)
sh=[s.unpack_from('<IIQQQQIIQQ',elf,shoff+i*shentsize) for i in range(shnum)]
st=sh[shstrndx]; names=elf[st[4]:st[4]+st[5]]
sections=[]
image=0x400000
flags={'.text':0x60000020,'.rdata':0x40000040,'.data':0xc0000040,'.bss':0xc0000080,'.idata':0xc0000040}
for hdr in sh:
 no,ty,fl,addr,off,size,*_=hdr
 name=names[no:].split(b'\0',1)[0].decode()
 if not(fl&2) or not size:continue
 assert name in flags,name
 sections.append([name,addr-image,size,bytearray(elf[off:off+size]) if ty!=8 else bytearray(),flags[name]])
idata=next(x for x in sections if x[0]=='.idata')
dat=idata[3]; va=idata[1]+image
def off(n):return sym[n]-va
def rva(n):return sym[n]-image
pos=off('names_start')
def write_name(name, hint=False):
 global pos
 if pos&1:pos+=1
 start=pos
 b=(b'\x00\x00' if hint else b'')+name.encode('ascii')+b'\x00'
 dat[pos:pos+len(b)]=b;pos+=len(b)
 return idata[1]+start
for i,(d,fs) in enumerate(dlls.items()):
 dll=write_name(d+'.dll')
 s.pack_into('<IIIII',dat,off('imp_start')+20*i,rva('ilt_'+d),0,0,dll,rva('iat_'+d))
 for j,f in enumerate(fs):
  v=write_name(f,True)
  s.pack_into('<Q',dat,off('ilt_'+d)+8*j,v)
  s.pack_into('<Q',dat,off('iat_'+d)+8*j,v)
assert pos<=len(dat)
def align(x,n):return (x+n-1)&~(n-1)
fa=512;sa=4096
res_rva=align(max(r+z for _,r,z,_,_ in sections),sa)
resources=make_resource((base.parent/'assets'/'YAMche.ico').read_bytes(),res_rva)
sections.append(['.rsrc',res_rva,len(resources),resources,0x40000040])
headers=align(128+4+20+240+40*len(sections),fa)
dos=bytearray(128);dos[:2]=b'MZ';s.pack_into('<I',dos,60,128)
coff=s.pack('<HHIIIHH',0x8664,len(sections),0,0,0,240,0x23)
opt=bytearray(240)
def put(fmt,off,*args):s.pack_into('<'+fmt,opt,off,*args)
put('H',0,0x20b);opt[2]=14
put('III',4,sum(align(len(d),fa) for n,r,z,d,f in sections if n=='.text'),sum(align(len(d),fa) for n,r,z,d,f in sections if n not in ('.text','.bss')),sum(align(z,sa) for n,r,z,d,f in sections if n=='.bss'))
put('IIQII',16,rva('entry'),sections[0][1],image,sa,fa)
put('HHHHHH',40,6,0,1,0,6,0)
put('III',56,align(max(r+z for n,r,z,d,f in sections),sa),headers,0)
put('HH',68,2,0x100)
put('QQQQII',72,8*1024*1024,64*1024,1024*1024,4096,0,16)
put('II',120,rva('imp_start'),20*(len(dlls)+1))
put('II',128,res_rva,len(resources))
put('II',208,rva('iat_start'),sym['iat_end']-sym['iat_start'])
raw=bytearray();tab=bytearray();start=headers
for name,rva_,sz,dat_,flags_ in sections:
 amount=align(len(dat_),fa)
 tab+=s.pack('<8sIIIIIIHHI',name.encode(),sz,rva_,amount,start if amount else 0,0,0,0,0,flags_)
 if amount:
  raw+=dat_+bytes(amount-len(dat_));start+=amount
h=dos+b'PE\0\0'+coff+opt+tab
result=h+bytes(headers-len(h))+raw
output=base.parent/'downloads'/'YAMche.exe'
output.parent.mkdir(exist_ok=True)
output.write_bytes(result)
print(output, len(result),'bytes; entry',hex(sym['entry']))
for name,rva_,size,raw_,flags_ in sections:print(name,hex(rva_),size,len(raw_))
