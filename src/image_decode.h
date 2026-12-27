/* Local-only icon decoder: bounded PNG, BMP and DDS. Pixels are straight ARGB. */
typedef struct{unsigned w,h;U32*p;} IconImage;
static void freeImage(IconImage*i){release(i->p);memset(i,0,sizeof *i);}
static int newImage(IconImage*i,unsigned w,unsigned h){if(!w||!h||w>2048||h>2048||w*(U64)h>4194304)return 0;i->p=alloc((size_t)w*h*4);if(!i->p)return 0;i->w=w;i->h=h;return 1;}
static U32 argb(unsigned r,unsigned g,unsigned b,unsigned a){return (U32)a<<24|r<<16|g<<8|b;}
static unsigned be32(const B*b){return (unsigned)b[0]<<24|(unsigned)b[1]<<16|(unsigned)b[2]<<8|b[3];}
static int absi(int n){return n<0?-n:n;}
static int paeth(int a,int b,int c){int p=a+b-c,pa=absi(p-a),pb=absi(p-b),pc=absi(p-c);return pa<=pb&&pa<=pc?a:pb<=pc?b:c;}
static int decodePNG(const B*b,size_t n,IconImage*i){
 if(n<33||rd(b,8)!=0x0a1a0a0d474e5089ull||be32(b+8)!=13||rd(b+12,4)!=0x52444849)return 0;
 unsigned w=be32(b+16),h=be32(b+20),depth=b[24],type=b[25],channels=type==0||type==3?1:type==2?3:type==4?2:type==6?4:0;
 if(!channels||b[26]||b[27]||b[28]||!w||!h||w>2048||h>2048||!(depth==8||((type==0||type==3)&&(depth==1||depth==2||depth==4))))return 0;
 size_t stride=((size_t)w*channels*depth+7)/8,rawSize=(stride+1)*h;unsigned step=(channels*depth+7)/8;
 const B*pal=0,*tr=0;size_t np=0,nt=0,ns=0;B*compressed=alloc(n),*raw=0;if(!compressed)return 0;
 for(size_t pos=8;pos+12<=n;){unsigned len=be32(b+pos),tag=rd(b+pos+4,4);if(len>n-pos-12)goto fail;const B*d=b+pos+8;
 if(tag==0x54414449){memcpy(compressed+ns,d,len);ns+=len;}else if(tag==0x45544c50){pal=d;np=len/3;}else if(tag==0x534e5274){tr=d;nt=len;}else if(tag==0x444e4549)break;pos+=len+12;}
 if(ns<6||(compressed[0]&15)!=8||(compressed[1]&32)||(((unsigned)compressed[0]*256+compressed[1])%31))goto fail;
 if(type==3&&(!pal||!np||np>256))goto fail;raw=alloc(rawSize);if(!raw||inflatePrefix(compressed+2,ns-6,raw,rawSize)!=rawSize||!newImage(i,w,h))goto fail;
 unsigned a1=1,a2=0;for(size_t k=0;k<rawSize;k++){a1=(a1+raw[k])%65521;a2=(a2+a1)%65521;}if((a2<<16|a1)!=be32(compressed+ns-4))goto fail;
 for(unsigned y=0;y<h;y++){B*line=raw+(stride+1)*y+1;B*prev=y?line-stride-1:0;unsigned f=line[-1];if(f>4)goto fail;
 for(size_t x=0;x<stride;x++){int a=x>=step?line[x-step]:0,c=prev&&x>=step?prev[x-step]:0,u=prev?prev[x]:0;line[x]+=(B)(f==1?a:f==2?u:f==3?(a+u)/2:f==4?paeth(a,u,c):0);}
 for(unsigned x=0;x<w;x++){unsigned r=0,g=0,v=0,a=255;
 if(type==3||type==0){unsigned val=depth==8?line[x]:(line[x*depth/8]>>(8-depth-(x*depth%8)))&((1<<depth)-1);
 if(type==3){if(val>=np)goto fail;r=pal[val*3];g=pal[val*3+1];v=pal[val*3+2];if(val<nt)a=tr[val];}
 else{r=g=v=val*255/((1<<depth)-1);if(nt>=2&&val==((unsigned)tr[0]*256+tr[1]))a=0;}}
 else{const B*p=line+x*channels;if(type==4){r=g=v=p[0];a=p[1];}else{r=p[0];g=p[1];v=p[2];if(type==6)a=p[3];else if(nt>=6&&r==((unsigned)tr[0]*256+tr[1])&&g==((unsigned)tr[2]*256+tr[3])&&v==((unsigned)tr[4]*256+tr[5]))a=0;}}
 i->p[(size_t)y*w+x]=argb(r,g,v,a);}
 }
 release(compressed);release(raw);return 1;
 fail:release(compressed);release(raw);freeImage(i);return 0;
}
static int decodeBMP(const B*b,size_t n,IconImage*i){
 if(n<54||rd(b,2)!=0x4d42||rd(b+14,4)<40||rd(b+14,4)>n-14||rd(b+26,2)!=1||rd(b+30,4)!=0)return 0;
 unsigned off=rd(b+10,4),w=rd(b+18,4),bits=rd(b+28,2);int sh=(int32_t)rd(b+22,4);unsigned h=sh<0?(unsigned)-(int64_t)sh:(unsigned)sh;
 if(!w||!h||w>2048||h>2048||!(bits==4||bits==8||bits==24||bits==32)||off>n)return 0;
 size_t stride=((size_t)w*bits+31)/32*4,paloff=14+(size_t)rd(b+14,4);unsigned colors=rd(b+46,4);if(off<paloff)return 0;
 if(bits<=8){if(!colors)colors=1<<bits;if(colors>(1u<<bits)||paloff>off||colors>(off-paloff)/4)return 0;}
 if(stride*h>n-off||!newImage(i,w,h))return 0;
 int hasAlpha=0;if(bits==32)for(unsigned y=0;y<h&&!hasAlpha;y++)for(unsigned x=0;x<w;x++)if(b[off+y*stride+x*4+3]){hasAlpha=1;break;}
 for(unsigned y=0;y<h;y++){const B*p=b+off+(size_t)(sh<0?y:h-1-y)*stride;for(unsigned x=0;x<w;x++){const B*q;unsigned a=255;if(bits<=8){unsigned ix=bits==8?p[x]:(p[x/2]>>(x%2?0:4))&15;if(ix>=colors){freeImage(i);return 0;}q=b+paloff+ix*4;}else q=p+x*(bits/8);
 if(bits==32&&hasAlpha)a=q[3];else if(q[2]==255&&q[1]==0&&q[0]==255)a=0;
 i->p[(size_t)y*w+x]=argb(q[2],q[1],q[0],a);}}return 1;
}
static U32 rgb565(unsigned c){return argb(((c>>11)&31)*255/31,((c>>5)&63)*255/63,(c&31)*255/31,255);}
static U32 mixRGB(U32 a,U32 b,unsigned x,unsigned y){return argb((((a>>16)&255)*x+((b>>16)&255)*y)/(x+y),(((a>>8)&255)*x+((b>>8)&255)*y)/(x+y),((a&255)*x+(b&255)*y)/(x+y),255);}
static unsigned maskVal(U32 v,U32 mask,unsigned fallback){if(!mask)return fallback;while(!(mask&1)){mask>>=1;v>>=1;}return (unsigned)((U64)(v&mask)*255/mask);}
static int decodeDDS(const B*b,size_t n,IconImage*i){
 if(n<128||rd(b,4)!=0x20534444||rd(b+4,4)!=124||rd(b+76,4)!=32)return 0;
 unsigned w=rd(b+16,4),h=rd(b+12,4),four=rd(b+84,4),flags=rd(b+80,4),bits=rd(b+88,4),mode=0,off=128;
 U32 rm=rd(b+92,4),gm=rd(b+96,4),bm=rd(b+100,4),am=rd(b+104,4);
 if(!w||!h||w>2048||h>2048)return 0;
 if(four==0x31545844)mode=1;else if(four==0x33545844)mode=3;else if(four==0x35545844)mode=5;else if(four==0x30315844){if(n<148)return 0;unsigned f=rd(b+128,4);off=148;if(f==71||f==72)mode=1;else if(f==74||f==75)mode=3;else if(f==77||f==78)mode=5;else if(f==28||f==29||f==87||f==91){bits=32;flags=0x40;rm=f==28||f==29?255:0xff0000;bm=rm==255?0xff0000:255;gm=0xff00;am=0xff000000;}else return 0;}
 if(!mode){if(!(flags&0x40)||!(bits==24||bits==32)||!rm||!gm||!bm)return 0;size_t stride=(size_t)w*(bits/8),pitch=rd(b+20,4);if((rd(b+8,4)&8)&&pitch>=stride&&pitch<=n-off)stride=pitch;if(stride*h>n-off||!newImage(i,w,h))return 0;for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){U32 v=rd(b+off+y*stride+x*(bits/8),bits/8);i->p[(size_t)y*w+x]=argb(maskVal(v,rm,0),maskVal(v,gm,0),maskVal(v,bm,0),maskVal(v,am,255));}return 1;}
 unsigned bw=(w+3)/4,bh=(h+3)/4,bs=mode==1?8:16;if((size_t)bw*bh*bs>n-off||!newImage(i,w,h))return 0;
 for(unsigned by=0;by<bh;by++)for(unsigned bx=0;bx<bw;bx++){const B*p=b+off+((size_t)by*bw+bx)*bs,*c=p+(mode==1?0:8);unsigned c0=rd(c,2),c1=rd(c+2,2);U32 cols[4]={rgb565(c0),rgb565(c1),0,0};cols[2]=mixRGB(cols[0],cols[1],mode==1&&c0<=c1?1:2,1);cols[3]=mode==1&&c0<=c1?0:mixRGB(cols[0],cols[1],1,2);
 unsigned alpha[8];U64 ac=0;if(mode==5){alpha[0]=p[0];alpha[1]=p[1];unsigned lim=alpha[0]>alpha[1]?7:5;for(unsigned k=1;k<lim;k++)alpha[k+1]=((lim-k)*alpha[0]+k*alpha[1])/lim;if(lim==5){alpha[6]=0;alpha[7]=255;}ac=rd(p+2,6);}else if(mode==3)ac=rd(p,8);
 U32 idx=rd(c+4,4);for(unsigned j=0;j<16;j++){unsigned x=bx*4+j%4,y=by*4+j/4;if(x>=w||y>=h)continue;U32 v=cols[(idx>>(j*2))&3];if(mode!=1){unsigned a=mode==3?((ac>>(j*4))&15)*17:alpha[(ac>>(j*3))&7];v=(v&0xffffff)|(U32)a<<24;}i->p[(size_t)y*w+x]=v;}}
 return 1;
}
static int decodeIcon(const B*b,size_t n,IconImage*i){memset(i,0,sizeof *i);if(!b||n<8||n>16*1024*1024)return 0;if(rd(b,8)==0x0a1a0a0d474e5089ull)return decodePNG(b,n,i);if(rd(b,2)==0x4d42)return decodeBMP(b,n,i);if(rd(b,4)==0x20534444)return decodeDDS(b,n,i);return 0;}
static U32 blendPixel(U32 dst,U32 src){unsigned a=src>>24;if(!a)return dst;if(a==255)return src&0xffffff;return argb((((src>>16)&255)*a+((dst>>16)&255)*(255-a)+127)/255,(((src>>8)&255)*a+((dst>>8)&255)*(255-a)+127)/255,((src&255)*a+(dst&255)*(255-a)+127)/255,0);}
