#include "../src/core.c"
#include "../src/zip.h"
int main(int argc,char**argv){if(argc!=4)return 1;FILE*f=fopen(argv[1],"rb");fseek(f,0,2);long n=ftell(f);rewind(f);B*b=alloc(n);fread(b,1,n,f);fclose(f);size_t z=atoi(argv[3]);B*out=alloc(z);size_t k=inflatePrefix(b,n,out,z);if(k!=z)return 2;f=fopen(argv[2],"wb");fwrite(out,1,k,f);fclose(f);return 0;}
