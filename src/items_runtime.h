#include "items.h"
#include "zip.h"
#define MAXDEFS 10000
static ItemDef defs[MAXDEFS];static int defCount,modDefs;
typedef struct {unsigned id;char name[100];} SpellDef;
static SpellDef spellsLocal[6000];static int spellLocalCount;
typedef struct {unsigned id,w,h;} VisualDef;
static VisualDef sizesLocal[20000];static int sizesCount;
typedef struct{char suffix[64];unsigned id;} EnchantDef;
static EnchantDef stdEnchant[512],spEnchant[512];static int stdCount,spCount;

static char lowerChar(char c){return c>='A'&&c<='Z'?c+32:c;}
static int ieq(const char*a,const char*b){while(*a&&lowerChar(*a)==lowerChar(*b)){a++;b++;}return !*a&&!*b;}
static int contains(const char*a,const char*b){if(!*b)return 1;for(;*a;a++){const char*x=a,*y=b;while(*x&&*y&&lowerChar(*x)==lowerChar(*y)){x++;y++;}if(!*y)return 1;}return 0;}
static int ends(const char*a,const char*b){size_t x=sl(a),y=sl(b);return x>=y&&ieq(a+x-y,b);}
static const char*baseName(const char*s){const char*b=s;for(;*s;s++)if(*s=='/'||*s=='\\')b=s+1;return b;}
static ItemDef*findDef(unsigned id){for(int i=0;i<defCount;i++)if(defs[i].id==id)return defs+i;return 0;}
static void addDef(ItemDef*d){if(!d->id||!d->name[0]||!d->icon[0]||!d->type[0]||ieq(d->icon,"null")||ieq(d->name,"0"))return;ItemDef*old=findDef(d->id);if(old)return;if(defCount<MAXDEFS){defs[defCount++]=*d;if(!ieq(d->package,"engine"))modDefs++;}}
static SpellDef*localSpell(unsigned id){for(int i=0;i<spellLocalCount;i++)if(spellsLocal[i].id==id)return spellsLocal+i;return 0;}
static void addSpellDef(unsigned id,const char*name){if(!id)return;SpellDef*old=localSpell(id);if(old){if(!old->name[0]&&name)cp(old->name,name,100);return;}if(spellLocalCount<6000){SpellDef*d=spellsLocal+spellLocalCount++;d->id=id;cp(d->name,name?name:"",100);}}
static void clean(char*s){char*t=s;while(*t==' '||*t=='\t'||*t=='\r')t++;if(t!=s){int i=0;while(t[i]){s[i]=t[i];i++;}s[i]=0;}size_t n=sl(s);while(n&&(s[n-1]==' '||s[n-1]=='\t'||s[n-1]=='\r'||s[n-1]=='}'))s[--n]=0;if(n>=2&&((s[0]=='\''&&s[n-1]=='\'')||(s[0]=='"'&&s[n-1]=='"'))){for(size_t i=1;i<n-1;i++)s[i-1]=s[i];s[n-2]=0;}}
static unsigned asnum(const char*s){U64 x=0;return num(s,&x)&&x<=0xffffffffull?(unsigned)x:0;}
static void lineField(ItemDef*d,const char*key,char*v){clean(v);if(ieq(key,"number"))d->id=asnum(v);else if(ieq(key,"picture"))cp(d->icon,v,sizeof d->icon);else if(ieq(key,"name"))cp(d->name,v,sizeof d->name);else if(ieq(key,"equip_stat"))cp(d->type,v,sizeof d->type);else if(ieq(key,"content_flags"))d->quest=contains(v,"quest");else if(ieq(key,"material"))d->rarity=ieq(v,"artifact")?1:ieq(v,"relic")?2:ieq(v,"special")?3:0;else if(ieq(key,"inventory_width")||ieq(key,"width"))d->w=asnum(v);else if(ieq(key,"inventory_height")||ieq(key,"height"))d->h=asnum(v);else if(ieq(key,"mod2"))d->charges=asnum(v)+1;}
static void yamlFields(ItemDef*d,char*p,int flow){while(*p){while(*p==' '||*p=='\t'||*p==','||*p=='{')p++;char key[100],val[240];int i=0;while(*p&&*p!=':'&&i<99)key[i++]=*p++;key[i]=0;if(*p!=':')break;p++;i=0;char quote=0;while(*p&&i<239){if(!quote&&(*p=='\''||*p=='"'))quote=*p;else if(quote&&*p==quote)quote=0;else if(!quote&&flow&&(*p==','||*p=='}'))break;else if(!quote&&*p=='#'&&i&&val[i-1]==' ')break;val[i++]=*p++;}val[i]=0;clean(key);lineField(d,key,val);if(!flow||!*p||*p=='}')break;p++;}}
static void finishYaml(ItemDef*d,const char*package){if(d->w<1||d->w>14||d->h<1||d->h>9)d->w=d->h=0;if(!ieq(d->type,"WeaponW"))d->charges=0;cp(d->package,package,sizeof d->package);addDef(d);}
static void parseYaml(const B*b,size_t n,const char*package){ItemDef d={0};size_t p=0;int indent=-1;while(p<n){char line[1024];size_t q=0;while(p<n&&b[p]!='\n'){if(q+1<sizeof line)line[q++]=(char)b[p];p++;}if(p<n)p++;line[q]=0;int i=0;while(line[i]==' '||line[i]=='\t')i++;if(line[i]=='#'||!line[i])continue;
 if(line[i]=='-'&&(line[i+1]==' '||line[i+1]=='{')){if(indent<0)indent=i;if(i==indent){finishYaml(&d,package);memset(&d,0,sizeof d);yamlFields(&d,line+i+1,contains(line+i,"{"));}}else if(indent>=0&&i>indent&&i<=indent+4)yamlFields(&d,line+i,0);}
 finishYaml(&d,package);}
static void parseTsv(const B*b,size_t n,const char*package){size_t p=0;while(p<n){char line[4096];size_t q=0;while(p<n&&b[p]!='\n'){if(q+1<sizeof line)line[q++]=(char)b[p];p++;}if(p<n)p++;line[q]=0;char*col[45]={0};unsigned c=0;col[c++]=line;for(size_t j=0;j<q&&c<45;j++)if(line[j]=='\t'){line[j]=0;col[c++]=line+j+1;}if(c<17)continue;ItemDef d={0};d.id=asnum(col[0]);if(!d.id||findDef(d.id))continue;cp(d.icon,col[1],80);cp(d.name,col[2],100);cp(d.type,col[4],24);cp(d.package,c>17&&col[17][0]?col[17]:package,40);cp(d.varName,col[12],64);d.varPower=asnum(col[13]);d.rarity=ieq(col[8],"Artifact")?1:ieq(col[8],"Relic")?2:ieq(col[8],"Special")?3:0;d.quest=(c>20&&contains(col[20],"quest"))||contains(col[16],"quest item");if(c>30){d.w=asnum(col[29]);d.h=asnum(col[30]);if(d.w>14||d.h>9||!d.w||!d.h)d.w=d.h=0;}if(ieq(d.type,"WeaponW"))d.charges=asnum(col[7])+1;addDef(&d);}}
static int tsvLine(const B*b,size_t n,size_t*p,char*line,size_t cap,char**col,int max){
 if(*p>=n)return 0;size_t q=0;while(*p<n&&b[*p]!='\n'){if(q+1<cap)line[q++]=(char)b[*p];(*p)++;}if(*p<n)(*p)++;line[q]=0;int c=0;col[c++]=line;for(size_t j=0;j<q&&c<max;j++)if(line[j]=='\t'){line[j]=0;col[c++]=line+j+1;}for(int j=0;j<c;j++)clean(col[j]);return c;
}
static void parseSpells(const B*b,size_t n){size_t p=0;char line[4096],*col[45];int c;while((c=tsvLine(b,n,&p,line,sizeof line,col,45))){if(c<3)continue;unsigned id=asnum(col[0]);if(id&&col[2][0]&&!contains(col[2],"unused"))addSpellDef(id,col[2]);}}
static void parseVisuals(const B*b,size_t n){size_t p=0;char line[4096],*col[32];int c;while((c=tsvLine(b,n,&p,line,sizeof line,col,32))){if(c<8||!ieq(col[0],"inventory"))continue;unsigned id=asnum(col[1]),w=asnum(col[6]),h=asnum(col[7]);if(id&&w>=1&&w<=14&&h>=1&&h<=9&&sizesCount<20000)sizesLocal[sizesCount++]=(VisualDef){id,w,h};}}
static void parseEnchants(const B*b,size_t n,int special){size_t p=0;char line[4096],*col[32];int c,ix=0;EnchantDef*arr=special?spEnchant:stdEnchant;int *count=special?&spCount:&stdCount;if(*count)return;while((c=tsvLine(b,n,&p,line,sizeof line,col,32))){if(c<2||!col[0][0]||!col[1][0]){if(special&&ix)break;continue;}if(ieq(col[0],"Bonus Stat"))continue;if(ix>=512)break;arr[ix].id=ix+1;cp(arr[ix].suffix,col[1],64);ix++;}*count=ix;}
static void finalCatalog(void){
 for(int i=0;i<sizesCount;i++){ItemDef*d=findDef(sizesLocal[i].id);if(d){d->w=sizesLocal[i].w;d->h=sizesLocal[i].h;}}
 for(int i=0;i<defCount;i++){ItemDef*d=defs+i;if(d->rarity!=3||!d->varName[0])continue;for(int j=0;j<stdCount;j++)if(ieq(d->varName,stdEnchant[j].suffix)){d->ench=stdEnchant[j].id;d->power=d->varPower?d->varPower:1;break;}if(!d->ench)for(int j=0;j<spCount;j++)if(ieq(d->varName,spEnchant[j].suffix)){d->special=spEnchant[j].id;break;}}
 /* Verified numeric spell identifiers; names only from installed tables. */
 for(unsigned id=1;id<=214;id++)if(id!=168&&!((id>=104&&id<=110)||(id>=115&&id<=121)||(id>=126&&id<=132)))addSpellDef(id,0);
 for(int i=1;i<spellLocalCount;i++){SpellDef v=spellsLocal[i];int j=i;while(j&&spellsLocal[j-1].id>v.id){spellsLocal[j]=spellsLocal[j-1];j--;}spellsLocal[j]=v;}
}
static int tableKind(const char*n){const char*b=baseName(n);if(ieq(b,"items.txt")||ieq(b,"items_blasters.append.txt")||ieq(b,"items_gems.append.txt"))return 1;if(ieq(b,"spells.txt")||contains(b,"spells.append.txt"))return 2;if(ieq(b,"item_visuals.txt"))return 3;if(ieq(b,"standard_item_enchants.txt"))return 4;if(ieq(b,"special_item_enchants.txt"))return 5;return 0;}
static void readTable(int kind,const B*b,size_t n,const char*path,const char*package){char pack[40];cp(pack,package,40);if(contains(path,"worlds/mm9")||contains(path,"worlds\\mm9"))cp(pack,"mm9",40);else if(contains(path,"worlds/hesper")||contains(path,"worlds\\hesper"))cp(pack,"hesper",40);else if(contains(path,"worlds/xeen")||contains(path,"worlds\\xeen"))cp(pack,"xeen",40);else if(contains(path,"maw")&&contains(path,"append.txt"))cp(pack,"MAW",40);else if(ieq(package,"installed"))cp(pack,"engine",40);
 if(kind==1)parseTsv(b,n,pack);else if(kind==2)parseSpells(b,n);else if(kind==3)parseVisuals(b,n);else if(kind==4)parseEnchants(b,n,0);else if(kind==5)parseEnchants(b,n,1);}
static int imageHeader(const B*b,size_t n,int scale,unsigned*w,unsigned*h){U64 x=0,y=0;if(n>=24&&rd(b,8)==0x0a1a0a0d474e5089ull){for(int i=16;i<20;i++)x=x*256+b[i];for(int i=20;i<24;i++)y=y*256+b[i];}else if(n>=26&&rd(b,2)==0x4d42){x=rd(b+18,4);int32_t v=(int32_t)rd(b+22,4);y=v<0?-(int64_t)v:v;}else if(n>=20&&rd(b,4)==0x20534444){y=rd(b+12,4);x=rd(b+16,4);}else return 0;if(!x||!y||x>16384||y>16384||scale<1)return 0;x=(x+scale/2)/scale;y=(y+scale/2)/scale;*w=1+(x>14?(x-14)/32:0);*h=1+(y>14?(y-14)/32:0);if(*w>14)*w=14;if(*h>9)*h=9;return 1;}
#ifndef YAMCHE_DATA_ONLY
typedef struct{char name[100];W path[600];int scale;} LooseIcon;
static LooseIcon icons[22000];static int iconCount;
static int iconScale(const char*n){if(contains(n,"icons_x4"))return 4;if(contains(n,"icons_x3"))return 3;if(contains(n,"icons_x2"))return 2;if(contains(n,"icons/")||contains(n,"icons\\"))return 1;return 0;}
static int iconStem(const char*name,char*out){const char*p=baseName(name);size_t n=sl(p);if(n>=100||!(ends(p,".png")||ends(p,".bmp")||ends(p,".dds")))return 0;cp(out,p,100);out[n-4]=0;return 1;}
static void inspectZip(const W*path,const char*package,int mod){ZipFile*z=indexZip(path);if(!z)return;size_t p=0;ZipEntry e;while(zipNext(z,&p,&e)){if(!e.name[0])continue;if(mod&&contains(e.name,"tables/")&&!contains(e.name,"world_items")&&(ends(e.name,".yml")||ends(e.name,".yaml"))&&e.uncompressed<=2000000){size_t n;B*b=zipRead(z,&e,(size_t)e.uncompressed,&n);if(b){parseYaml(b,n,package);release(b);}}
 else{int k=tableKind(e.name);if(k&&e.uncompressed<=4000000){size_t n;B*b=zipRead(z,&e,(size_t)e.uncompressed,&n);if(b){readTable(k,b,n,e.name,package);release(b);}}}}}
static unsigned walked;
static void walkCatalog(const W*folder,int depth,const char*package,int isMod){if(depth>9||walked>150000)return;FIND f;W glob[600],full[600];pathJoin(glob,folder,L"*");H h=__imp_FindFirstFileW(glob,&f);if(h==INVALID)return;do{if(++walked>150000)break;char file[280];narrow(f.name,file,sizeof file);if(ieq(file,".")||ieq(file,"..")||ieq(file,"saves")||ieq(file,"YAMMEditor")||ieq(file,"Backups")||ieq(file,"app")||f.attrs&0x400)continue;pathJoin(full,folder,f.name);if(f.attrs&16){int m=isMod||ieq(file,"mods");const char*pk=package;if(isMod==1)pk=file;walkCatalog(full,depth+1,pk,m?(isMod==0?1:2):0);}else{char path[1400];narrow(full,path,sizeof path);if(ends(file,".zip")||(ends(file,".oypak"))){inspectZip(full,package,isMod>0);}else if(isMod>0&&contains(path,"\\tables\\")&&f.sizehi==0&&f.sizelo<=2000000&&(ends(file,".yml")||ends(file,".yaml"))){size_t n;B*b=loadFile(full,&n);if(b){if(n<=2000000)parseYaml(b,n,package);release(b);}}else if(tableKind(file)&&!f.sizehi&&f.sizelo<=4000000){size_t n;B*b=loadFile(full,&n);if(b){readTable(tableKind(file),b,n,path,package);release(b);}}else if(iconCount<22000&&iconScale(path)){char stem[100];if(iconStem(file,stem)){LooseIcon*i=icons+iconCount++;cp(i->name,stem,100);wcopy(i->path,full,600);i->scale=iconScale(path);}}}}while(__imp_FindNextFileW(h,&f));__imp_FindClose(h);}
static void resetCatalog(void){for(unsigned i=0;i<zipCount;i++)release(zipFiles[i].central);zipCount=0;zipIndexBytes=0;defCount=modDefs=spellLocalCount=sizesCount=stdCount=spCount=0;iconCount=0;walked=0;memset(defs,0,sizeof defs);memset(spellsLocal,0,sizeof spellsLocal);}
static void loadCatalog(void){resetCatalog();W ver[600];pathJoin(ver,GAME,L"app\\3.30");walkCatalog(ver,0,"installed",0);walkCatalog(GAME,0,"installed",0);finalCatalog();}
static int resolveDims(ItemDef*d){if(d->w&&d->h)return 1;
 /* Existing saved footprints are authoritative for an identical item. */
 for(size_t j=0;ready&&j<doc.nc;j++)for(size_t i=0;i<doc.chars[j].ni;i++){Item*t=doc.chars[j].items+i;if(t->f[IID].value==d->id&&t->f[IW].value&&t->f[IW].value<=14&&t->f[IH].value&&t->f[IH].value<=9){d->w=t->f[IW].value;d->h=t->f[IH].value;return 1;}}
 for(int scale=1;scale<=4;scale++)for(int i=0;i<iconCount;i++)if(icons[i].scale==scale&&ieq(icons[i].name,d->icon)){H f=__imp_CreateFileW(icons[i].path,0x80000000u,1|2,0,3,0x80,0);if(f!=INVALID){B header[32];int ok=readAt(f,0,header,32);__imp_CloseHandle(f);if(ok&&imageHeader(header,32,scale,&d->w,&d->h))return 1;}}
 for(int scale=1;scale<=4;scale++)for(unsigned i=0;i<zipCount;i++){ZipFile*z=&zipFiles[i];size_t pos=0;ZipEntry e;while(zipNext(z,&pos,&e)){if(iconScale(e.name)!=scale)continue;char stem[100];if(!iconStem(e.name,stem)||!ieq(stem,d->icon))continue;size_t n;B*b=zipRead(z,&e,32,&n);if(b){int ok=imageHeader(b,n,scale,&d->w,&d->h);release(b);if(ok)return 1;}}}return 0;}

#endif /* YAMCHE_DATA_ONLY */
