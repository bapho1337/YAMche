#include "../src/core.c"
#include "../src/zip.h"
#include "../src/image_decode.h"
#include <assert.h>
int main(int argc,char**argv){
 assert(argc==3);FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);B*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);
 IconImage i={0};int ok=decodeIcon(b,n,&i);if(!strcmp(argv[2],"bad")){assert(!ok&&!i.p);free(b);return 0;}assert(ok);f=fopen(argv[2],"wb");assert(f);fwrite(&i.w,4,1,f);fwrite(&i.h,4,1,f);fwrite(i.p,4,i.w*i.h,f);fclose(f);freeImage(&i);free(b);
 assert(blendPixel(0x123456,0x00ffffff)==0x123456);assert(blendPixel(0x000000,0x80ff8000)==0x00804000);assert(blendPixel(0x000000,0xff123456)==0x123456);return 0;
}
