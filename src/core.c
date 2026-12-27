/* OpenYAMM version 243 format, independent save editor. */
#include <stdint.h>
#include <stddef.h>
#ifdef _WIN32
#define API __attribute__((ms_abi))
typedef unsigned short W;
typedef void* H;
extern H (API *__imp_GetProcessHeap)(void);
extern H (API *__imp_HeapAlloc)(H,unsigned long long,unsigned long long);
extern int (API *__imp_HeapFree)(H,unsigned long long,H);
static void *alloc(size_t n){return __imp_HeapAlloc(__imp_GetProcessHeap(),8,n?n:1);}
static void release(void*p){if(p)__imp_HeapFree(__imp_GetProcessHeap(),0,p);}
#ifdef YAMCHE_STANDARD_TOOLCHAIN
#include <string.h>
#else
void *memcpy(void*d,const void*s,size_t n){unsigned char*a=d;const unsigned char*b=s;while(n--)*a++=*b++;return d;}
void *memset(void*d,int c,size_t n){unsigned char*a=d;while(n--)*a++=(unsigned char)c;return d;}
#endif
#else
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static void *alloc(size_t n){return calloc(1,n?n:1);}
static void release(void*p){free(p);}
#endif
typedef unsigned char B;
typedef uint32_t U32; typedef uint64_t U64;
static size_t sl(const char*s){size_t i=0;while(s[i])i++;return i;}
static int eq(const char*a,const char*b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static void cp(char*d,const char*s,size_t cap){size_t i=0;if(!cap)return;while(i+1<cap&&s[i]){d[i]=s[i];i++;}d[i]=0;}
static void app(char*d,const char*s,size_t cap){size_t n=sl(d);if(n<cap)cp(d+n,s,cap-n);}
static void ustr(U64 n,char*s){char a[32];int k=0,i=0;do{a[k++]=(char)('0'+n%10);n/=10;}while(n);while(k)s[i++]=a[--k];s[i]=0;}
static void istr(int64_t n,char*s){if(n<0){*s++='-';ustr((U64)(-(n+1))+1,s);}else ustr((U64)n,s);}
static int num(const char*s,U64*o){U64 n=0; if(!*s)return 0;while(*s){if(*s<'0'||*s>'9')return 0;unsigned d=(unsigned)(*s++-'0');if(n>(UINT64_MAX-d)/10)return 0;n=n*10+d;}*o=n;return 1;}
static U64 rd(const B*p,int n){U64 x=0;for(int i=0;i<n;i++)x|=(U64)p[i]<<(8*i);return x;}
static void wr(B*p,int n,U64 x){for(int i=0;i<n;i++)p[i]=(B)(x>>(8*i));}
typedef struct{size_t p,n;int kind,local;U64 value;char text[256];} Field; /* kind 0 unsigned,1 signed,2 string */
typedef struct{const B*b;size_t n,p;char error[300];char stage[100];} Reader;
static void fail(Reader*r,const char*m){if(r->error[0])return;cp(r->error,r->stage,sizeof r->error);app(r->error,": ",sizeof r->error);app(r->error,m,sizeof r->error);app(r->error," at byte ",sizeof r->error);char v[32];ustr(r->p,v);app(r->error,v,sizeof r->error);}
static void stage(Reader*r,const char*s){cp(r->stage,s,sizeof r->stage);}
static int need(Reader*r,size_t n){if(r->error[0])return 0;if(r->p>r->n||n>r->n-r->p){fail(r,"truncated data");return 0;}return 1;}
static void skip(Reader*r,size_t n){if(need(r,n))r->p+=n;}
static U64 readn(Reader*r,int n){if(!need(r,n))return 0;U64 x=rd(r->b+r->p,n);r->p+=n;return x;}
static Field ff(Reader*r,int n,int signedv){Field f={0};f.p=r->p;f.n=n;f.kind=signedv;f.value=readn(r,n);return f;}
static int boolean(Reader*r){U64 n=readn(r,1);if(n>1)fail(r,"invalid boolean");return (int)n;}
static size_t count(Reader*r,size_t limit,int sz){U64 n=readn(r,sz);if(n>limit||n>r->n-r->p){fail(r,"invalid container count");return 0;}return (size_t)n;}
static Field stringf(Reader*r,size_t max){Field f={0};f.p=r->p;f.kind=2;size_t n=count(r,max,8);if(!need(r,n))return f;size_t len=n<255?n:255;for(size_t i=0;i<len;i++)f.text[i]=(char)r->b[r->p+i];f.text[len]=0;skip(r,n);f.n=r->p-f.p;return f;}
static void strskip(Reader*r,size_t max){size_t n=count(r,max,8);skip(r,n);}
static Field bitset(Reader*r){Field f=stringf(r,18);if(sl(f.text)!=18){fail(r,"invalid condition bitset");return f;}for(int i=0;i<18;i++)if(f.text[i]!='0'&&f.text[i]!='1')fail(r,"invalid condition bitset");return f;}
static void vfixed(Reader*r,int n,size_t lim){size_t z=count(r,lim,8);skip(r,n*z);}
static void smap(Reader*r,int n){size_t z=count(r,10000,8);while(z--&&!r->error[0]){strskip(r,512);skip(r,n);}}
static void opt(Reader*r,int n){if(boolean(r))skip(r,n);}
static const char*statNames[]={"Might","Intellect","Personality","Endurance","Speed","Accuracy","Luck"};
static const char*resNames[]={"Fire resistance","Air resistance","Water resistance","Earth resistance","Mind resistance","Body resistance","Spirit resistance"};
static const char*condNames[]={"Cursed","Weak","Asleep","Fear","Drunk","Insane","Poison weak","Disease weak","Poison medium","Disease medium","Poison severe","Disease severe","Paralyzed","Unconscious","Dead","Petrified","Eradicated","Zombie"};
static const char*eqNames[]={"Off hand","Main hand","Bow","Armour","Helm","Belt","Cloak","Gauntlets","Boots","Amulet","Ring 1","Ring 2","Ring 3","Ring 4","Ring 5","Ring 6"};
static const char*itemNames[]={"Item ID","Quantity","Width","Height","Grid X","Grid Y","Identified","Broken","Stolen","Standard enchant","Enchant power","Special enchant","Artifact ID","Rarity","Charges","Maximum charges","Hardened"};
enum{IID,QTY,IW,IH,IX,IY,IDENT,BROKEN,STOLEN,ENCH,POWER,SPECIAL,ARTIFACT,RARITY,CHARGES,MAXCHARGES,HARDENED};
typedef struct{Field f[17];size_t rawStart,rawSize;int fresh;B raw[80];} Item;
#define MAX_EDIT_SKILL 64u
#define MAX_SAVE_SKILLS 1000u
#define MAX_SAVE_SPELLS 5000u
typedef struct{char key[256],name[256];U32 level,mastery;} Skill;
typedef struct{Field f[40];const char*labels[40];int nf;Field conditions;size_t condStart,condExpire,skillStart,skillEnd,spellStart,spellEnd;Skill*skills;size_t ns,skillCap;U32*spells;size_t nsp,spellCap;Item*items;size_t ni,icap,invStart,invEnd;Item equip[16];int skillEdited,spellEdited,invEdited,hasRuleset; } Character;
typedef struct{B*b;size_t n;char map[256];Character*chars;size_t nc,active;Field party[4];int version;char error[300];} Doc;
static void item(Reader*r,Item*out,int equip){
 Item temp={0};Item*z=out?out:&temp;z->rawStart=r->p;
 if(!equip){z->f[IID]=ff(r,4,0);z->f[QTY]=ff(r,4,0);for(int i=IW;i<=IY;i++)z->f[i]=ff(r,1,0);}
 for(int i=IDENT;i<=STOLEN;i++){z->f[i]=ff(r,1,0);if(z->f[i].value>1)fail(r,"invalid item flag");}
 for(int i=ENCH;i<=ARTIFACT;i++)z->f[i]=ff(r,2,0);
 z->f[RARITY]=ff(r,1,0);if(z->f[RARITY].value>3)fail(r,"invalid rarity");
 z->f[CHARGES]=ff(r,2,0);z->f[MAXCHARGES]=ff(r,2,0);skip(r,4);z->f[HARDENED]=ff(r,1,0);if(z->f[HARDENED].value>1)fail(r,"invalid item flag");
 if(boolean(r))skip(r,33);skip(r,2);if(!equip){skip(r,4);for(int i=0;i<17;i++)z->f[i].local=1;}z->rawSize=r->p-z->rawStart;
}
static void ruleset(Reader*r,Character*c){c->hasRuleset=boolean(r);if(!c->hasRuleset)return;smap(r,4);boolean(r);boolean(r);vfixed(r,4,1000);skip(r,32);skip(r,count(r,10000,4)*13);vfixed(r,8,10000);boolean(r);skip(r,12+1);size_t bags=count(r,100,4);for(size_t i=0;i<bags&&!r->error[0];i++){skip(r,1);size_t n=count(r,20000,8);for(size_t j=0;j<n&&!r->error[0];j++)item(r,0,0);}smap(r,4);smap(r,4);skip(r,4);boolean(r);boolean(r);}
static void battle(Reader*r){skip(r,1);strskip(r,512);boolean(r);opt(r,4);opt(r,1);opt(r,1);skip(r,1);opt(r,2);boolean(r);strskip(r,512);skip(r,6);opt(r,2);skip(r,1);}
static void addf(Character*c,const char*name,Field f){c->labels[c->nf]=name;c->f[c->nf++]=f;}
static void character(Reader*r,Character*c){
 stage(r,"Character identity");addf(c,"Name",stringf(r,512));addf(c,"Role",stringf(r,512));addf(c,"Class",stringf(r,512));strskip(r,512);skip(r,4+2+12+2+12);addf(c,"Birth year",ff(r,4,0));addf(c,"Sex ID",ff(r,4,0));addf(c,"Race ID",ff(r,4,0));
 stage(r,"Character attributes");addf(c,"Experience",ff(r,8,0));addf(c,"Level",ff(r,4,0));addf(c,"Skill points",ff(r,4,0));if(c->f[7].value==0||c->f[7].value>100000)fail(r,"invalid level");for(int i=0;i<7;i++)addf(c,statNames[i],ff(r,4,0));addf(c,"Base max HP",ff(r,4,1));addf(c,"Current HP",ff(r,4,1));addf(c,"Base max SP",ff(r,4,1));addf(c,"Current SP",ff(r,4,1));strskip(r,512);
 stage(r,"Spells");c->spellStart=r->p;c->nsp=count(r,MAX_SAVE_SPELLS,8);c->spellCap=c->nsp+256;if(c->spellCap>MAX_SAVE_SPELLS)c->spellCap=MAX_SAVE_SPELLS;c->spells=alloc(c->spellCap*sizeof(U32));if(!c->spells){fail(r,"allocation failed");return;}for(size_t i=0;i<c->nsp;i++)c->spells[i]=(U32)readn(r,4);c->spellEnd=r->p;
 for(int i=0;i<7;i++)addf(c,resNames[i],ff(r,4,1));skip(r,3*21*4);for(int i=0;i<14;i++)boolean(r);bitset(r);bitset(r);
 stage(r,"Equipment");Field ids[16];for(int i=0;i<16;i++)ids[i]=ff(r,4,0);for(int i=0;i<16;i++){item(r,&c->equip[i],1);c->equip[i].f[IID]=ids[i];}
 stage(r,"Conditions");c->conditions=bitset(r);c->condStart=r->p;skip(r,18*4);
 stage(r,"Skills");c->skillStart=r->p;c->ns=count(r,MAX_SAVE_SKILLS,8);c->skillCap=c->ns+128;if(c->skillCap>MAX_SAVE_SKILLS)c->skillCap=MAX_SAVE_SKILLS;c->skills=alloc(c->skillCap*sizeof(Skill));if(!c->skills){fail(r,"allocation failed");return;}for(size_t i=0;i<c->ns;i++){Field key=stringf(r,256),name=stringf(r,256);cp(c->skills[i].key,key.text,256);cp(c->skills[i].name,name.text,256);c->skills[i].level=(U32)readn(r,4);c->skills[i].mastery=(U32)readn(r,4);if(c->skills[i].mastery>4||c->skills[i].level>100000)fail(r,"invalid skill");}c->skillEnd=r->p;
 vfixed(r,4,100000);vfixed(r,6,100000);skip(r,4);addf(c,"Armour modifier",ff(r,4,1));addf(c,"Level modifier",ff(r,4,1));addf(c,"Age modifier",ff(r,4,1));vfixed(r,4,100000);skip(r,4+8);
 /* Five fixed optional Lloyd's Beacons, not a counted vector. */
 stage(r,"Lloyd's Beacon slots");for(int i=0;i<5;i++){if(boolean(r)){strskip(r,512);strskip(r,512);skip(r,28);vfixed(r,1,32*1024*1024);}}
 stage(r,"Inventory");c->invStart=r->p;c->ni=count(r,20000,8);c->icap=c->ni;c->items=alloc(c->ni*sizeof(Item));if(!c->items){fail(r,"allocation failed");return;}for(size_t i=0;i<c->ni&&!r->error[0];i++)item(r,&c->items[i],0);c->invEnd=r->p;skip(r,48);addf(c,"Tech points",ff(r,4,0));
 stage(r,"Ruleset");ruleset(r,c);for(int i=0;i<4;i++)strskip(r,512);skip(r,6*5+20*10+4);stage(r,"Implants");for(int i=0;i<6;i++)item(r,0,0);
 c->condExpire=r->p;skip(r,18*4+8);stage(r,"Battle orders");size_t n=count(r,1000,8);while(n--&&!r->error[0])battle(r);skip(r,1);n=count(r,1000,8);while(n--&&!r->error[0])battle(r);
 smap(r,2);smap(r,4);skip(r,4);boolean(r);skip(r,8*4);boolean(r);boolean(r);skip(r,6);vfixed(r,8,10000);skip(r,9);boolean(r);skip(r,4);skip(r,1+5*4+1+3*4);
}
/* Bulk changes reserve capacity before modifying saved collections. */
static int skillIndex(Character*c,const char*k){for(size_t i=0;i<c->ns;i++)if(eq(c->skills[i].key,k))return (int)i;return -1;}
static int hasSpell(Character*c,unsigned id){for(size_t i=0;i<c->nsp;i++)if(c->spells[i]==id)return (int)i;return -1;}
static int reserveSkills(Character*c,size_t need){if(need>MAX_SAVE_SKILLS)return 0;if(need<=c->skillCap)return 1;size_t cap=c->skillCap?c->skillCap*2:64;if(cap<need)cap=need;if(cap>MAX_SAVE_SKILLS)cap=MAX_SAVE_SKILLS;Skill*p=alloc(cap*sizeof *p);if(!p)return 0;if(c->ns)memcpy(p,c->skills,c->ns*sizeof *p);release(c->skills);c->skills=p;c->skillCap=cap;return 1;}
static int reserveSpells(Character*c,size_t need){if(need>MAX_SAVE_SPELLS)return 0;if(need<=c->spellCap)return 1;size_t cap=c->spellCap?c->spellCap*2:256;if(cap<need)cap=need;if(cap>MAX_SAVE_SPELLS)cap=MAX_SAVE_SPELLS;U32*p=alloc(cap*sizeof *p);if(!p)return 0;if(c->nsp)memcpy(p,c->spells,c->nsp*sizeof *p);release(c->spells);c->spells=p;c->spellCap=cap;return 1;}
static int setSkillValue(Character*c,const char*key,unsigned level,unsigned mastery){if(!key||!key[0]||sl(key)>=256||level>MAX_EDIT_SKILL||mastery>4||(level==0)!=(mastery==0))return 0;int ix=skillIndex(c,key);if(!level){if(ix<0)return 1;for(size_t j=ix+1;j<c->ns;j++)c->skills[j-1]=c->skills[j];c->ns--;}else{if(ix<0){if(!reserveSkills(c,c->ns+1))return 0;ix=(int)c->ns++;memset(c->skills+ix,0,sizeof(Skill));cp(c->skills[ix].key,key,256);cp(c->skills[ix].name,key,256);}c->skills[ix].level=level;c->skills[ix].mastery=mastery;}c->skillEdited=1;return 1;}
static int maxAllSkills(Character*c,const char*const*keys,size_t n){size_t missing=0;for(size_t i=0;i<n;i++){if(!keys[i]||!keys[i][0]||sl(keys[i])>=256)return 0;if(skillIndex(c,keys[i])>=0)continue;size_t j=0;for(;j<i;j++)if(eq(keys[j],keys[i]))break;if(j==i)missing++;}if(!reserveSkills(c,c->ns+missing))return 0;for(size_t i=0;i<n;i++)if(skillIndex(c,keys[i])<0&&!setSkillValue(c,keys[i],MAX_EDIT_SKILL,4))return 0;for(size_t i=0;i<c->ns;i++){c->skills[i].level=MAX_EDIT_SKILL;c->skills[i].mastery=4;}c->skillEdited=1;return 1;}
/* Prior editor builds allowed game-breaking values. Load them, but do not write
 * any save containing an over-limit skill until the user explicitly repairs it. */
static size_t docSkillOverLimit(const Doc*d){size_t count=0;for(size_t j=0;j<d->nc;j++)for(size_t i=0;i<d->chars[j].ns;i++)if(d->chars[j].skills[i].level>MAX_EDIT_SKILL)count++;return count;}
static size_t clampAllOverLimit(Doc*d){size_t count=0;for(size_t j=0;j<d->nc;j++){Character*c=d->chars+j;for(size_t i=0;i<c->ns;i++)if(c->skills[i].level>MAX_EDIT_SKILL){c->skills[i].level=MAX_EDIT_SKILL;c->skillEdited=1;count++;}}return count;}
static int setSpell(Character*c,unsigned id,int on){if(!id)return 0;int i=hasSpell(c,id);if(on&&i<0){if(!reserveSpells(c,c->nsp+1))return 0;c->spells[c->nsp++]=id;}else if(!on&&i>=0){for(size_t j=i+1;j<c->nsp;j++)c->spells[j-1]=c->spells[j];c->nsp--;}else return 1;c->spellEdited=1;return 1;}
static int learnAllSpells(Character*c,const unsigned*ids,size_t n){size_t missing=0;for(size_t i=0;i<n;i++){if(!ids[i]||hasSpell(c,ids[i])>=0)continue;size_t j=0;for(;j<i;j++)if(ids[j]==ids[i])break;if(j==i)missing++;}if(!reserveSpells(c,c->nsp+missing))return 0;for(size_t i=0;i<n;i++)if(ids[i]&&hasSpell(c,ids[i])<0)c->spells[c->nsp++]=ids[i];if(missing)c->spellEdited=1;return 1;}
static void freeDoc(Doc*d){if(d->chars){for(size_t i=0;i<d->nc;i++){release(d->chars[i].skills);release(d->chars[i].spells);release(d->chars[i].items);}release(d->chars);}memset(d,0,sizeof *d);}
static int parse(Doc*d,B*b,size_t n){
 memset(d,0,sizeof *d);d->b=b;d->n=n;Reader r={0};r.b=b;r.n=n;stage(&r,"Header");if(n<100||n>512ull*1024*1024||readn(&r,8)!=0x003145564153594full){fail(&r,"not an OpenYAMM save");goto bad;}d->version=(int)readn(&r,4);if(d->version!=243){fail(&r,"save format is not version 243");goto bad;}size_t summary=(size_t)readn(&r,4),end=r.p+summary;if(summary<16||end>n){fail(&r,"invalid summary");goto bad;}Field map=stringf(&r,1024);cp(d->map,map.text,sizeof d->map);if(r.p>end||r.error[0])goto bad;r.p=end;U64 scene=readn(&r,4);if(scene>1){fail(&r,"invalid scene");goto bad;}
 stage(&r,"Party");d->active=count(&r,6,8);if(!d->active){fail(&r,"no active party");goto bad;}d->chars=alloc(506*sizeof(Character));if(!d->chars){fail(&r,"allocation failed");goto bad;}d->nc=d->active;for(size_t i=0;i<d->active&&!r.error[0];i++)character(&r,&d->chars[i]);if(r.error[0])goto bad;
 stage(&r,"Adventurers' Inn");size_t inn=count(&r,500,8);d->nc+=inn;for(size_t i=d->active;i<d->nc&&!r.error[0];i++){character(&r,&d->chars[i]);skip(&r,4);}if(r.error[0])goto bad;stage(&r,"Buffs and resources");U64 active=readn(&r,8);if(active>=d->active){fail(&r,"active member index invalid");goto bad;}
 for(int i=0;i<25+6*28;i++){skip(&r,i>=25?8:4);skip(&r,8);if(readn(&r,4)>4){fail(&r,"invalid buff mastery");goto bad;}skip(&r,12);}
 for(int i=0;i<4;i++)d->party[i]=ff(&r,4,1);if(r.error[0]||r.n-r.p<100){fail(&r,"missing campaign data");goto bad;}return 1;
 bad:cp(d->error,r.error[0]?r.error:"Invalid save structure",sizeof d->error);return 0;
}
/* All edits are ranges over original bytes; changes never rewrite unparsed map/mod records. */
typedef struct{size_t p,n,size;B*data;} Patch;
static Patch patches[16384];static size_t np=0;
static void clearPatches(void){for(size_t i=0;i<np;i++)release(patches[i].data);np=0;}
static int putPatch(size_t p,size_t n,const B*b,size_t z){for(size_t i=0;i<np;i++)if(patches[i].p==p){if(patches[i].n!=n)return 0;release(patches[i].data);patches[i].data=alloc(z);if(!patches[i].data)return 0;memcpy(patches[i].data,b,z);patches[i].size=z;return 1;}if(np>=16384)return 0;B*x=alloc(z);if(!x)return 0;memcpy(x,b,z);patches[np++]=(Patch){p,n,z,x};return 1;}
static int changeField(Field*f,const char*s){if(!f->n)return 0;if(f->kind==2){size_t len=sl(s);if(!len||len>254)return 0;B a[263];wr(a,8,len);memcpy(a+8,s,len);if(!putPatch(f->p,f->n,a,8+len))return 0;cp(f->text,s,256);return 1;}U64 v=0;int neg=*s=='-';if(neg)s++;if(!num(s,&v))return 0;if(f->kind==1){if((neg&&v>2147483648ull)||(!neg&&v>2147483647ull))return 0;if(neg)v=(U32)(0-v);}else if(neg||(f->n<8&&v>((1ull<<(8*f->n))-1)))return 0;B a[8];wr(a,(int)f->n,v);if(!f->local&&!putPatch(f->p,f->n,a,f->n))return 0;f->value=v;return 1;}
static void valueText(Field*f,char*s){if(f->kind==2)cp(s,f->text,256);else if(f->kind==1)istr((int32_t)f->value,s);else ustr(f->value,s);}
static int setNum(Field*f,U64 v){char s[32];ustr(v,s);return changeField(f,s);}
static int cure(Character*c,int idx){char s[19];cp(s,c->conditions.text,19);if(idx<0){for(int i=0;i<18;i++)s[i]='0';}else s[17-idx]='0';for(int i=0;i<18;i++)if(s[17-i]=='0'&&c->conditions.text[17-i]=='1'){B z[4]={0};if(!putPatch(c->condStart+4*i,4,z,4)||!putPatch(c->condExpire+4*i,4,z,4))return 0;}return changeField(&c->conditions,s);}
/* Item records contain a variable optional MAW section; preserve every original byte outside editable fields. */
typedef struct{U32 id,quantity;unsigned w,h,rarity,charges,ench,power,special,tier,affix,itemPower,dropLevel;} ItemSpec;
static int gridFits(Character*c,int except,int x,int y,int w,int h){
 if(x<0||y<0||w<1||h<1||w>14||h>9||x+w>14||y+h>9)return 0;
 for(size_t i=0;i<c->ni;i++)if((int)i!=except){Item*z=c->items+i;if(!z->f[IID].value)continue;int a=z->f[IX].value,b=z->f[IY].value,ww=z->f[IW].value,hh=z->f[IH].value;
 if(ww<1||hh<1||a+ww>14||b+hh>9)return 0;
 if(x<a+ww&&x+w>a&&y<b+hh&&y+h>b)return 0;}
 return 1;
}
static int firstFit(Character*c,int w,int h,int*x,int*y){for(int j=0;j<9;j++)for(int i=0;i<14;i++)if(gridFits(c,-1,i,j,w,h)){*x=i;*y=j;return 1;}return 0;}
static int inventoryMove(Character*c,int i,int x,int y){if(i<0||(size_t)i>=c->ni)return 0;Item*z=c->items+i;if(!gridFits(c,i,x,y,z->f[IW].value,z->f[IH].value))return 0;z->f[IX].value=x;z->f[IY].value=y;c->invEdited=1;return 1;}
static int inventoryDelete(Character*c,int i){if(i<0||(size_t)i>=c->ni)return 0;for(size_t j=i+1;j<c->ni;j++)c->items[j-1]=c->items[j];c->ni--;c->invEdited=1;return 1;}
static int inventoryAdd(Character*c,const ItemSpec*s,int x,int y){
 if(!s->id||!s->quantity||s->rarity>3||s->tier>8||s->affix>36||s->charges>65535||s->ench>65535||s->special>65535||s->power>65535||s->itemPower>65535||s->dropLevel>65535||(s->tier>=7&&(s->affix<11||s->affix>36))||!gridFits(c,-1,x,y,s->w,s->h))return 0;
 if(c->ni>=126)return 0;if(c->ni==c->icap){size_t cap=c->icap+8;Item*z=alloc(cap*sizeof(Item));if(!z)return 0;if(c->ni)memcpy(z,c->items,c->ni*sizeof(Item));release(c->items);c->items=z;c->icap=cap;}
 B b[80]={0};wr(b,4,s->id);wr(b+4,4,s->quantity);b[8]=s->w;b[9]=s->h;b[10]=(B)x;b[11]=(B)y;b[12]=1;
 wr(b+15,2,s->ench);wr(b+17,2,s->power);wr(b+19,2,s->special);if(s->rarity)wr(b+21,2,s->id>65535?65535:s->id);b[23]=s->rarity;wr(b+24,2,s->charges);wr(b+26,2,s->charges);
 size_t n=40;if(s->tier){b[33]=1;/* 33-byte ItemRulesetFields payload */b[38]=s->tier;wr(b+39,2,s->affix);wr(b+41,2,s->itemPower);wr(b+43,2,s->dropLevel);b[45]=100;wr(b+46,4,(U32)(s->id*2654435761u+x+14*y));b[63]=(s->tier==5)?1:(s->tier>=6?2:0);n=73;}
 Reader r={0};r.b=b;r.n=n;Item*z=c->items+c->ni;memset(z,0,sizeof *z);item(&r,z,0);if(r.error[0]||r.p!=n)return 0;z->fresh=1;memcpy(z->raw,b,n);c->ni++;c->invEdited=1;return 1;
}
static int writeInventory(Doc*d,Character*c){
 size_t z=8;for(size_t i=0;i<c->ni;i++)z+=c->items[i].rawSize;B*b=alloc(z);if(!b)return 0;wr(b,8,c->ni);size_t p=8;
 for(size_t i=0;i<c->ni;i++){Item*t=c->items+i;const B*src=t->fresh?t->raw:d->b+t->rawStart;memcpy(b+p,src,t->rawSize);
 for(int j=0;j<17;j++){Field*f=t->f+j;size_t off=f->p-t->rawStart;if(off+f->n>t->rawSize){release(b);return 0;}wr(b+p+off,(int)f->n,f->value);}p+=t->rawSize;}
 int ok=putPatch(c->invStart,c->invEnd-c->invStart,b,z);release(b);return ok;
}
static int serializeCollections(Doc*d){for(size_t j=0;j<d->nc;j++){Character*c=d->chars+j;if(c->invEdited&&!writeInventory(d,c))return 0;if(c->skillEdited){size_t z=8;for(size_t i=0;i<c->ns;i++)z+=24+sl(c->skills[i].key)+sl(c->skills[i].name);B*b=alloc(z);if(!b)return 0;wr(b,8,c->ns);size_t p=8;for(size_t i=0;i<c->ns;i++){Skill*s=&c->skills[i];size_t l=sl(s->key);wr(b+p,8,l);p+=8;memcpy(b+p,s->key,l);p+=l;l=sl(s->name);wr(b+p,8,l);p+=8;memcpy(b+p,s->name,l);p+=l;wr(b+p,4,s->level);p+=4;wr(b+p,4,s->mastery);p+=4;}int ok=putPatch(c->skillStart,c->skillEnd-c->skillStart,b,z);release(b);if(!ok)return 0;}if(c->spellEdited){size_t z=8+4*c->nsp;B*b=alloc(z);if(!b)return 0;wr(b,8,c->nsp);for(size_t i=0;i<c->nsp;i++)wr(b+8+i*4,4,c->spells[i]);int ok=putPatch(c->spellStart,c->spellEnd-c->spellStart,b,z);release(b);if(!ok)return 0;}}return 1;}
static B* edited(Doc*d,size_t*out){if(docSkillOverLimit(d)||!serializeCollections(d))return 0;for(size_t i=1;i<np;i++){Patch p=patches[i];size_t j=i;while(j&&patches[j-1].p>p.p){patches[j]=patches[j-1];j--;}patches[j]=p;}size_t total=d->n,cursor=0;for(size_t i=0;i<np;i++){Patch*p=&patches[i];if(p->p<cursor||p->p>d->n||p->n>d->n-p->p||p->size>512ull*1024*1024)return 0;cursor=p->p+p->n;total=total-p->n+p->size;if(total>512ull*1024*1024)return 0;}B*b=alloc(total);if(!b)return 0;size_t q=0;cursor=0;for(size_t i=0;i<np;i++){Patch*p=&patches[i];size_t z=p->p-cursor;memcpy(b+q,d->b+cursor,z);q+=z;memcpy(b+q,p->data,p->size);q+=p->size;cursor=p->p+p->n;}memcpy(b+q,d->b+cursor,d->n-cursor);*out=total;return b;}
