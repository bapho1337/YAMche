/* Bounded raw-DEFLATE decoder and ZIP reader (including ZIP64 central offsets). */
typedef struct{const B*p;size_t n,pos;unsigned bits,nb;int bad;} Bits;
static unsigned bitread(Bits*b,unsigned n){while(b->nb<n){if(b->pos>=b->n){b->bad=1;return 0;}b->bits|=(unsigned)b->p[b->pos++]<<b->nb;b->nb+=8;}unsigned v=b->bits&((1u<<n)-1);b->bits>>=n;b->nb-=n;return v;}
typedef struct{unsigned count[16],symbol[320];} Huff;
static int hbuild(Huff*h,const B*l,unsigned n){unsigned off[16]={0};memset(h,0,sizeof *h);for(unsigned i=0;i<n;i++){if(l[i]>15)return 0;h->count[l[i]]++;}int left=1;for(int i=1;i<=15;i++){left=(left<<1)-(int)h->count[i];if(left<0)return 0;}for(int i=1;i<15;i++)off[i+1]=off[i]+h->count[i];for(unsigned i=0;i<n;i++)if(l[i])h->symbol[off[l[i]]++]=i;return 1;}
static int hdecode(Bits*b,Huff*h){unsigned code=0,first=0,idx=0;for(unsigned l=1;l<=15;l++){code|=bitread(b,1);unsigned cnt=h->count[l];if(b->bad)return -1;if(code>=first&&code-first<cnt)return h->symbol[idx+code-first];idx+=cnt;first=(first+cnt)<<1;code<<=1;}return -1;}
static size_t inflatePrefix(const B*src,size_t ns,B*out,size_t goal){
 Bits b={src,ns,0,0,0,0};size_t p=0;int final=0;
 static const unsigned lb[]={3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258};
 static const B le[]={0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0};
 static const unsigned db[]={1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577};
 while(!final&&p<goal&&!b.bad){final=bitread(&b,1);unsigned type=bitread(&b,2);if(type==0){bitread(&b,b.nb&7);unsigned n=bitread(&b,16),check=bitread(&b,16);if((n^check)!=65535)return 0;while(n--&&p<goal&&!b.bad)out[p++]=(B)bitread(&b,8);continue;}
  Huff lit,dist;B lengths[320]={0};if(type==1){for(int i=0;i<288;i++)lengths[i]=i<144?8:i<256?9:i<280?7:8;for(int i=288;i<320;i++)lengths[i]=5;if(!hbuild(&lit,lengths,288)||!hbuild(&dist,lengths+288,32))return 0;}
  else if(type==2){unsigned nl=bitread(&b,5)+257,nd=bitread(&b,5)+1,nc=bitread(&b,4)+4;if(nl>286||nd>32)return 0;static const B order[]={16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15};B cl[19]={0};for(unsigned i=0;i<nc;i++)cl[order[i]]=bitread(&b,3);Huff ch;if(!hbuild(&ch,cl,19))return 0;unsigned q=0;while(q<nl+nd&&!b.bad){int v=hdecode(&b,&ch);if(v<0)return 0;if(v<16)lengths[q++]=v;else{unsigned n;B prev=0;if(v==16){if(!q)return 0;prev=lengths[q-1];n=bitread(&b,2)+3;}else if(v==17)n=bitread(&b,3)+3;else if(v==18)n=bitread(&b,7)+11;else return 0;if(n>nl+nd-q)return 0;while(n--)lengths[q++]=prev;}}if(!hbuild(&lit,lengths,nl)||!hbuild(&dist,lengths+nl,nd))return 0;}else return 0;
  while(p<goal&&!b.bad){int v=hdecode(&b,&lit);if(v<0)return 0;if(v<256){out[p++]=(B)v;continue;}if(v==256)break;if(v>285)return 0;unsigned len=lb[v-257]+bitread(&b,le[v-257]);int d=hdecode(&b,&dist);if(d<0||d>=30)return 0;unsigned back=db[d]+bitread(&b,d<4?0:(unsigned)(d/2-1));if(!back||back>p||b.bad)return 0;while(len--&&p<goal){out[p]=out[p-back];p++;}}
 }
 return b.bad?0:p;
}
#ifdef _WIN32
extern int (API *__imp_SetFilePointerEx)(H,long long,long long*,unsigned);
typedef struct{W path[600];B*central;size_t n;} ZipFile;
static ZipFile zipFiles[160];static unsigned zipCount;static U64 zipIndexBytes;
static int readAt(H f,U64 off,B*b,size_t n){if(off>0x7fffffffffffffffull||!__imp_SetFilePointerEx(f,(long long)off,0,0))return 0;while(n){unsigned ask=n>1048576?1048576:(unsigned)n,done=0;if(!__imp_ReadFile(f,b,ask,&done,0)||done!=ask)return 0;b+=done;n-=done;}return 1;}
static ZipFile*indexZip(const W*path){if(zipCount>=160)return 0;H f=__imp_CreateFileW(path,0x80000000u,1|2,0,3,0x80,0);if(f==INVALID)return 0;long long zz;ZipFile*z=0;B*tail=0;if(!__imp_GetFileSizeEx(f,&zz)||zz<22)goto done;size_t n=zz>65557?65557:(size_t)zz;tail=alloc(n);if(!tail||!readAt(f,(U64)zz-n,tail,n))goto done;long long i=(long long)n-22;while(i>=0&&(rd(tail+i,4)!=0x06054b50||i+22+rd(tail+i+20,2)!=n))i--;if(i<0)goto done;U64 size=rd(tail+i+12,4),off=rd(tail+i+16,4);if(size==0xffffffffu||off==0xffffffffu){B loc[20],record[56];U64 e=(U64)zz-n+i;if(e<20||!readAt(f,e-20,loc,20)||rd(loc,4)!=0x07064b50||!readAt(f,rd(loc+8,8),record,56)||rd(record,4)!=0x06064b50)goto done;size=rd(record+40,8);off=rd(record+48,8);}
 if(size<46||size>64*1024*1024||size+zipIndexBytes>256ull*1024*1024||off>(U64)zz||size>(U64)zz-off)goto done;B*c=alloc((size_t)size);if(!c||!readAt(f,off,c,(size_t)size)){release(c);goto done;}z=&zipFiles[zipCount++];wcopy(z->path,path,600);z->central=c;z->n=(size_t)size;zipIndexBytes+=size;
 done:release(tail);__imp_CloseHandle(f);return z;
}
typedef struct{U64 off,compressed,uncompressed;unsigned method;char name[512];} ZipEntry;
static int zipNext(ZipFile*z,size_t*p,ZipEntry*e){if(*p>z->n||z->n-*p<46)return 0;B*b=z->central+*p;if(rd(b,4)!=0x02014b50)return 0;unsigned nn=rd(b+28,2),en=rd(b+30,2),cn=rd(b+32,2);size_t len=46+nn+en+cn;if(len>z->n-*p)return 0;*p+=len;memset(e,0,sizeof *e);if(nn>=sizeof e->name)return 1;memcpy(e->name,b+46,nn);e->name[nn]=0;e->method=rd(b+10,2);e->compressed=rd(b+20,4);e->uncompressed=rd(b+24,4);e->off=rd(b+42,4);
 if(e->off==0xffffffffu||e->compressed==0xffffffffu||e->uncompressed==0xffffffffu){const B*a=b+46+nn;size_t k=0;while(k+4<=en){unsigned t=rd(a+k,2),n=rd(a+k+2,2);k+=4;if(k+n>en)break;if(t==1){size_t j=k;if(e->uncompressed==0xffffffffu&&j+8<=k+n){e->uncompressed=rd(a+j,8);j+=8;}if(e->compressed==0xffffffffu&&j+8<=k+n){e->compressed=rd(a+j,8);j+=8;}if(e->off==0xffffffffu&&j+8<=k+n)e->off=rd(a+j,8);break;}k+=n;}}
 return 1;}
static B*zipRead(ZipFile*z,ZipEntry*e,size_t wanted,size_t*out){*out=0;if(!e->name[0]||!e->uncompressed||e->uncompressed>1024ull*1024*1024||e->compressed>512ull*1024*1024||(e->method!=0&&e->method!=8))return 0;if(wanted>e->uncompressed)wanted=(size_t)e->uncompressed;if(!wanted)return 0;H f=__imp_CreateFileW(z->path,0x80000000u,1|2,0,3,0x80,0);if(f==INVALID)return 0;B head[30];B*res=0,*src=0;if(!readAt(f,e->off,head,30)||rd(head,4)!=0x04034b50||(rd(head+6,2)&1))goto end;U64 off=e->off+30+rd(head+26,2)+rd(head+28,2);res=alloc(wanted+1);if(!res)goto end;if(e->method==0){if(!readAt(f,off,res,wanted))goto bad;*out=wanted;goto end;}
 size_t ns=(size_t)e->compressed;if(wanted<256&&ns>65536)ns=65536;if(ns>32*1024*1024)goto bad;src=alloc(ns);if(!src||!readAt(f,off,src,ns)||inflatePrefix(src,ns,res,wanted)!=wanted)goto bad;*out=wanted;goto end;
 bad:release(res);res=0;
 end:release(src);__imp_CloseHandle(f);return res;
}
#endif
