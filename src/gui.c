#define _WIN32 1
#include "core.c"
#include "save_transaction.h"
#include "catalog.h"
#define WINAPI API
typedef long long LRESULT;typedef unsigned long long WPARAM;typedef long long LPARAM;
typedef struct{unsigned lo,hi;} FT;
typedef struct{unsigned attrs;FT creation,access,write;unsigned sizehi,sizelo,res0,res1;W name[260],alternate[14];} FIND;
typedef struct{int x,y;} POINT;
typedef struct{int left,top,right,bottom;} RECT;
typedef struct{H hdc;int erase;RECT rect;int restore,incUpdate;B reserved[32];} PAINT;
typedef struct{unsigned type,id,item,action,state;H hwnd,dc;RECT rect;U64 data;} DRAWITEM;
typedef struct{unsigned type,id,item,width,height;U64 data;} MEASUREITEM;
typedef struct{unsigned size;int width,height;unsigned short planes,bits;unsigned compression,imageSize;int xp,yp;unsigned used,important;} BITMAPINFO;
extern H (API *__imp_BeginPaint)(H,PAINT*);
extern int (API *__imp_EndPaint)(H,const PAINT*);
extern int (API *__imp_GetClientRect)(H,RECT*);
extern int (API *__imp_InvalidateRect)(H,const RECT*,int);
extern int (API *__imp_DrawTextW)(H,const W*,int,RECT*,unsigned);
extern int (API *__imp_StretchDIBits)(H,int,int,int,int,int,int,int,int,const void*,const BITMAPINFO*,unsigned,unsigned);
extern int (API *__imp_SetBkMode)(H,int);
extern unsigned (API *__imp_SetTextColor)(H,unsigned);
extern H (API *__imp_SelectObject)(H,H);
typedef struct{H hwnd;unsigned msg;WPARAM wp;LPARAM lp;unsigned time;POINT pt;unsigned priv;} MSG;
typedef LRESULT (API *WndProc)(H,unsigned,WPARAM,LPARAM);
typedef struct{unsigned cbSize,style;WndProc proc;int clsExtra,wndExtra;H instance,icon,cursor,background;const W *menu,*name;H smallIcon;} WCLASS;
extern H (API *__imp_GetModuleHandleW)(const W*);
extern unsigned (API *__imp_GetModuleFileNameW)(H,W*,unsigned);
extern H (API *__imp_CreateFileW)(const W*,unsigned,unsigned,H,unsigned,unsigned,H);
extern int (API *__imp_ReadFile)(H,void*,unsigned,unsigned*,H);
extern int (API *__imp_WriteFile)(H,const void*,unsigned,unsigned*,H);
extern int (API *__imp_GetFileSizeEx)(H,long long*);
extern int (API *__imp_CloseHandle)(H);
extern int (API *__imp_CreateDirectoryW)(const W*,H);
extern unsigned (API *__imp_GetCurrentDirectoryW)(unsigned,W*);
extern unsigned (API *__imp_GetEnvironmentVariableW)(const W*,W*,unsigned);
typedef struct{H owner,root;W*display;const W*title;unsigned flags;H callback;LPARAM param;int image;} BROWSE;
extern H (API *__imp_SHBrowseForFolderW)(BROWSE*);
extern int (API *__imp_SHGetPathFromIDListW)(H,W*);
extern void (API *__imp_CoTaskMemFree)(H);
extern H (API *__imp_FindFirstFileW)(const W*,FIND*);
extern int (API *__imp_FindNextFileW)(H,FIND*);
extern int (API *__imp_FindClose)(H);
extern unsigned (API *__imp_GetFileAttributesW)(const W*);
extern int (API *__imp_DeleteFileW)(const W*);
extern int (API *__imp_MoveFileExW)(const W*,const W*,unsigned);
extern int (API *__imp_FlushFileBuffers)(H);
extern unsigned (API *__imp_GetLastError)(void);
extern int (API *__imp_MultiByteToWideChar)(unsigned,unsigned,const char*,int,W*,int);
extern int (API *__imp_WideCharToMultiByte)(unsigned,unsigned,const W*,int,char*,int,const char*,int*);
extern void (API *__imp_ExitProcess)(unsigned);
extern H (API *__imp_CreateWindowExW)(unsigned,const W*,const W*,unsigned,int,int,int,int,H,H,H,H);
extern unsigned short (API *__imp_RegisterClassExW)(const WCLASS*);
extern H (API *__imp_LoadCursorW)(H,const W*);
extern H (API *__imp_LoadIconW)(H,const W*);
extern H (API *__imp_LoadImageW)(H,const W*,unsigned,int,int,unsigned);
extern int (API *__imp_ShowWindow)(H,int);
extern int (API *__imp_UpdateWindow)(H);
extern LRESULT (API *__imp_DefWindowProcW)(H,unsigned,WPARAM,LPARAM);
extern LRESULT (API *__imp_SendMessageW)(H,unsigned,WPARAM,LPARAM);
extern int (API *__imp_GetMessageW)(MSG*,H,unsigned,unsigned);
extern int (API *__imp_TranslateMessage)(const MSG*);
extern LRESULT (API *__imp_DispatchMessageW)(const MSG*);
extern void (API *__imp_PostQuitMessage)(int);
extern int (API *__imp_MessageBoxW)(H,const W*,const W*,unsigned);
extern int (API *__imp_SetWindowTextW)(H,const W*);
extern int (API *__imp_GetWindowTextW)(H,W*,int);
extern int (API *__imp_EnableWindow)(H,int);
extern H (API *__imp_GetStockObject)(int);
extern int (API *__imp_SetProcessDPIAware)(void);
extern H (API *__imp_ShellExecuteW)(H,const W*,const W*,const W*,const W*,int);
#define INVALID ((H)(intptr_t)-1)
#define WS_CHILD 0x40000000u
#define WS_VISIBLE 0x10000000u
#define WS_TABSTOP 0x00010000u
#define WS_VSCROLL 0x00200000u
#define WS_BORDER 0x00800000u
#define WM_COMMAND 0x111
#define WM_CREATE 1
#define WM_CLOSE 0x10
#define WM_DESTROY 2
#define WM_SETFONT 0x30
#define LB_ADDSTRING 0x180
#define LB_RESETCONTENT 0x184
#define LB_SETCURSEL 0x186
#define LB_GETCURSEL 0x188
#define CB_ADDSTRING 0x143
#define CB_RESETCONTENT 0x14b
#define CB_SETCURSEL 0x14e
#define CB_GETCURSEL 0x147
#define MB_ICONERROR 0x10
#define MB_ICONINFORMATION 0x40
#define MB_YESNO 4
#define IDYES 6
static W GAME[600],SAVE_DIR[600],TOOL_DIR[600],BACKUP_DIR[600],configFile[600];
static int gameLocated=0;
static W currentPath[600],sourceName[260];
static H instance,win,savePicker,partyList,fieldList,editBox,statusLabel,heading,fieldHint,saveButton,overwriteButton,presetButton,applyButton,refreshButton;
static H categoryButtons[7];
static H skillLevel,skillMastery,repairSkillsButton;static H spellChecks[36],spellPrev,spellNext,spellPageLabel,spellAll,spellNone,spellLearnAll;static int spellPage=0;static unsigned pageSpell[36];
static H gridView,previewView,itemSearch,itemFilter,itemPicker,dimW,dimH,itemQty,itemTier,itemAffix,itemInfo,gridInfo,addHere,autoAdd,moveItem,delItem,customItem,propertiesButton,catalogInfo,invLabels[9];
static int itemMap[10000],itemMapCount,selectedItem=-1,gx=0,gy=0,catalogLoaded=0,settingCatalog=0;
static Doc doc;
static int selected=-1,category=0,selectedRow=-1,dirty=0,ready=0;
static const char*partyNames[]={"Gold","Bank gold","Food","Fine gold"};
enum{ACT_FIELD,ACT_SKILL,ACT_SPELL,ACT_COND,ACT_RO};
typedef struct{int type;Field*f;int ix;unsigned id;char name[220];} Row;
static Row rows[18000];static int rowCount;
typedef struct{W name[260];U64 time;} SaveEnt;
static SaveEnt saves[512];static int saveCount;
static const char*catNames[]={"Attributes","Skills","Spells","Conditions","Inventory","Equipment","Item details"};
static int wlen(const W*s){int i=0;while(s[i])i++;return i;}
static void wcopy(W*d,const W*s,int cap){int i=0;while(i+1<cap&&s[i]){d[i]=s[i];i++;}d[i]=0;}
static void wapp(W*d,const W*s,int cap){int n=wlen(d);if(n<cap)wcopy(d+n,s,cap-n);}
static int weq(const W*a,const W*b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static void wide(const char*s,W*d,int cap){if(!__imp_MultiByteToWideChar(65001,0,s,-1,d,cap)){d[0]=0;}}
static void narrow(const W*s,char*d,int cap){if(!__imp_WideCharToMultiByte(65001,0,s,-1,d,cap,0,0))d[0]=0;}
static void label(H h,const char*s){W w[1024];wide(s,w,1024);__imp_SetWindowTextW(h,w);}
static void status(const char*s){label(statusLabel,s);}
static void err(const char*s){W w[1024];wide(s,w,1024);__imp_MessageBoxW(win,w,L"YAMM Save Editor",MB_ICONERROR);}
static int yes(const char*s){W w[1024];wide(s,w,1024);return __imp_MessageBoxW(win,w,L"YAMM Save Editor",MB_YESNO|0x30)==IDYES;}
static void listAdd(H h,const char*s,unsigned msg){W w[512];wide(s,w,512);__imp_SendMessageW(h,msg,0,(LPARAM)w);}
static H ctrl(const W*cls,const W*text,unsigned style,int x,int y,int width,int height,int id){
 H h=__imp_CreateWindowExW(0,cls,text,WS_CHILD|WS_VISIBLE|style,x,y,width,height,win,(H)(intptr_t)id,instance,0);
 __imp_SendMessageW(h,WM_SETFONT,(WPARAM)__imp_GetStockObject(17),1);return h;
}
static void pathJoin(W*d,const W*folder,const W*name){wcopy(d,folder,600);wapp(d,L"\\",600);wapp(d,name,600);}
static B*loadFile(const W*path,size_t*n){H f=__imp_CreateFileW(path,0x80000000u,1|2,0,3,0x80,0);if(f==INVALID)return 0;long long z=0;if(!__imp_GetFileSizeEx(f,&z)||z<=0||z>512ll*1024*1024){__imp_CloseHandle(f);return 0;}B*b=alloc((size_t)z);if(!b){__imp_CloseHandle(f);return 0;}size_t p=0;while(p<(size_t)z){unsigned len=(unsigned)((z-p)>1048576?1048576:z-p),done=0;if(!__imp_ReadFile(f,b+p,len,&done,0)||done==0){release(b);__imp_CloseHandle(f);return 0;}p+=done;}__imp_CloseHandle(f);*n=p;return b;}
#include "items_runtime.h"
static int writeNew(const W*path,const B*b,size_t n){H f=__imp_CreateFileW(path,0x40000000,0,0,1,0x80,0);if(f==INVALID)return 0;size_t p=0;while(p<n){unsigned len=(unsigned)((n-p)>1048576?1048576:n-p),done=0;if(!__imp_WriteFile(f,b+p,len,&done,0)||!done){__imp_CloseHandle(f);__imp_DeleteFileW(path);return 0;}p+=done;}int ok=__imp_FlushFileBuffers(f);__imp_CloseHandle(f);if(!ok)__imp_DeleteFileW(path);return ok;}
static int dirExists(const W*p){unsigned a=__imp_GetFileAttributesW(p);return a!=0xffffffffu&&(a&16);}
static void parentPath(W*p){int n=wlen(p);while(n>3&&p[n-1]=='\\')p[--n]=0;while(n>3&&p[n-1]!='\\'&&p[n-1]!='/')n--;if(n>3)p[n-1]=0;else if(n==3&&p[1]==':')p[3]=0;else p[0]=0;}
static int chooseRoot(const W*root){W test[600];if(!root[0]||wlen(root)>480)return 0;pathJoin(test,root,L"saves");if(!dirExists(test))return 0;wcopy(GAME,root,600);wcopy(SAVE_DIR,test,600);pathJoin(TOOL_DIR,GAME,L"YAMMEditor");pathJoin(BACKUP_DIR,TOOL_DIR,L"Backups");gameLocated=1;return 1;}
static void configPath(void){W local[600],folder[600];unsigned n=__imp_GetEnvironmentVariableW(L"LOCALAPPDATA",local,600);if(n&&n<480){pathJoin(folder,local,L"YAMche");if(__imp_CreateDirectoryW(folder,0)||dirExists(folder))pathJoin(configFile,folder,L"game-folder.txt");}}
static void rememberRoot(void){if(!configFile[0]||!gameLocated)return;H f=__imp_CreateFileW(configFile,0x40000000,0,0,2,0x80,0);if(f==INVALID)return;unsigned wrote=0,n=(wlen(GAME)+1)*2;__imp_WriteFile(f,GAME,n,&wrote,0);__imp_CloseHandle(f);}
static void detectGame(void){configPath();W p[600];unsigned n=__imp_GetModuleFileNameW(0,p,600);if(n&&n<599){parentPath(p);for(int i=0;i<4&&p[0];i++){if(chooseRoot(p))return;W old[600];wcopy(old,p,600);parentPath(p);if(weq(old,p))break;}}
 n=__imp_GetCurrentDirectoryW(600,p);if(n&&n<599&&chooseRoot(p))return;
 if(configFile[0]){size_t z=0;B*b=loadFile(configFile,&z);if(b){if(z>=4&&z<=1200&&z%2==0&&rd(b+z-2,2)==0)chooseRoot((const W*)b);release(b);}}
}
static void saveControls(void){__imp_EnableWindow(saveButton,ready&&dirty);__imp_EnableWindow(overwriteButton,ready&&dirty);}
static void mark(void){dirty=1;status("Unsaved edits: choose Save edited copy or confirm Overwrite current save.");saveControls();}
static void row(int type,Field*f,int ix,unsigned id,const char*n,const char*v){if(rowCount>=18000)return;Row*r=&rows[rowCount++];r->type=type;r->f=f;r->ix=ix;r->id=id;cp(r->name,n,sizeof r->name);char x[450];cp(x,n,sizeof x);app(x,"   =   ",sizeof x);app(x,v,sizeof x);listAdd(fieldList,x,LB_ADDSTRING);}
static void frow(const char*n,Field*f,int ro){char v[256];valueText(f,v);row(ro?ACT_RO:ACT_FIELD,f,0,0,n,v);}
static void skillRow(Character*c,const char*k){int i=skillIndex(c,k);char v[80],n[32];if(i<0)cp(v,"0,0 (unlearned)",sizeof v);else{ustr(c->skills[i].level,v);app(v,",",sizeof v);ustr(c->skills[i].mastery,n);app(v,n,sizeof v);if(c->skills[i].level>MAX_EDIT_SKILL)app(v," (above 64)",sizeof v);}row(ACT_SKILL,0,i,0,k,v);}
static void itemRows(Item*z,const char*prefix,int equip){
 for(int i=0;i<17;i++){if(equip&&i>=QTY&&i<=IY)continue;char n[220];cp(n,prefix,sizeof n);app(n," / ",sizeof n);app(n,itemNames[i],sizeof n);frow(n,&z->f[i],i==IID||i==IW||i==IH||i==IX||i==IY||i==ARTIFACT||i==RARITY);}
}
static void fillSpellPage(void);static void fillInventory(void);static void pageMode(void);
static void fillRows(void){
 pageMode();
 __imp_SendMessageW(fieldList,LB_RESETCONTENT,0,0);rowCount=0;selectedRow=-1;label(editBox,"");__imp_EnableWindow(applyButton,0);
 if(!ready){label(heading,"No save loaded");label(fieldHint,"Create an OpenYAMM 3.30 manual save and click Refresh.");return;}
 if(selected<0){label(heading,"Party treasury");label(fieldHint,"Enter a new value for the selected resource.");for(int i=0;i<4;i++)frow(partyNames[i],&doc.party[i],0);label(presetButton,"Give 1,000,000 gold");return;}
 Character*c=doc.chars+selected;char title[400];cp(title,c->f[0].text,sizeof title);app(title,"  |  ",sizeof title);app(title,c->f[2].text,sizeof title);app(title,"  |  ",sizeof title);app(title,catNames[category],sizeof title);label(heading,title);
 if(category==4){fillInventory();return;}if(category==2){fillSpellPage();return;}
 if(category==0){for(int i=0;i<c->nf;i++)frow(c->labels[i],&c->f[i],i==1||i==2||i==4||i==5);label(fieldHint,"Select an attribute. Class, race and role are read-only to preserve character rules.");label(presetButton,"Attributes to 100");}
 else if(category==1){for(size_t i=0;i<sizeof skillCatalog/sizeof skillCatalog[0];i++)skillRow(c,skillCatalog[i]);for(size_t i=0;i<c->ns;i++){int found=0;for(size_t j=0;j<sizeof skillCatalog/sizeof skillCatalog[0];j++)if(eq(c->skills[i].key,skillCatalog[j]))found=1;if(!found)skillRow(c,c->skills[i].key);}label(fieldHint,"Choose a skill level from 0 to 64 and a mastery, then Apply value. Max ALL learns missing skills at 64 / GM. Repair >64 fixes old oversized skill levels without learning new skills.");label(presetButton,"Max ALL skills (64 / GM)");}
 else if(category==3){for(int i=0;i<18;i++)row(ACT_COND,0,i,0,condNames[i],c->conditions.text[17-i]=='1'?"Active":"Clear");label(fieldHint,"Select an active condition and enter 0 to clear it and its saved timers.");label(presetButton,"Cure all conditions");}
 else if(category==6){for(size_t i=0;i<c->ni;i++){char n[100]="Item ";char t[32];ustr(i+1,t);app(n,t,sizeof n);app(n," (ID ",sizeof n);ustr(c->items[i].f[IID].value,t);app(n,t,sizeof n);app(n,")",sizeof n);itemRows(&c->items[i],n,0);}label(fieldHint,"Edit existing quantities, enchantments and charges. Item IDs and dimensions remain unchanged.");label(presetButton,"Identify and repair all");}
 else if(category==5){for(int i=0;i<16;i++)if(c->equip[i].f[IID].value)itemRows(&c->equip[i],eqNames[i],1);label(fieldHint,"Edit properties of equipped items; IDs stay unchanged.");label(presetButton,"Identify and repair all");}
}
static void fillParty(void){__imp_SendMessageW(partyList,LB_RESETCONTENT,0,0);if(!ready)return;listAdd(partyList,"Party treasury",LB_ADDSTRING);for(size_t i=0;i<doc.nc;i++){char s[300];cp(s,i<doc.active?"":"[Inn] ",sizeof s);app(s,doc.chars[i].f[0].text,sizeof s);app(s," - ",sizeof s);app(s,doc.chars[i].f[2].text,sizeof s);listAdd(partyList,s,LB_ADDSTRING);}__imp_SendMessageW(partyList,LB_SETCURSEL,(WPARAM)(selected+1),0);}
static void selectRow(void){selectedRow=(int)__imp_SendMessageW(fieldList,LB_GETCURSEL,0,0);if(selectedRow<0||selectedRow>=rowCount){__imp_EnableWindow(applyButton,0);return;}Row*r=rows+selectedRow;char value[256]="";Character*c=selected>=0?doc.chars+selected:0;if(r->f)valueText(r->f,value);else if(c&&r->type==ACT_SKILL){int i=skillIndex(c,r->name);if(i<0)cp(value,"0,0",sizeof value);else{char t[32];ustr(c->skills[i].level,value);app(value,",",sizeof value);ustr(c->skills[i].mastery,t);app(value,t,sizeof value);}}else if(c&&r->type==ACT_SPELL)cp(value,hasSpell(c,r->id)>=0?"1":"0",sizeof value);else if(c&&r->type==ACT_COND)cp(value,c->conditions.text[17-r->ix]=='1'?"1":"0",sizeof value);label(editBox,value);if(r->type==ACT_SKILL&&c){int i=skillIndex(c,r->name);unsigned lv=i>=0?c->skills[i].level:0,ma=i>=0?c->skills[i].mastery:0;char n[32];ustr(lv,n);label(skillLevel,n);__imp_SendMessageW(skillMastery,CB_SETCURSEL,ma,0);}__imp_EnableWindow(applyButton,r->type!=ACT_RO);}
static int updateSkill(Character*c,const char*key,const char*value){char a[64],b[64];size_t i=0;while(value[i]&&value[i]!=','&&i<63){a[i]=value[i];i++;}a[i]=0;if(value[i]!=',')return 0;cp(b,value+i+1,sizeof b);U64 level,mastery;if(!num(a,&level)||!num(b,&mastery)||level>MAX_EDIT_SKILL||mastery>4)return 0;return setSkillValue(c,key,(unsigned)level,(unsigned)mastery);}
static void applyEdit(void){if(!ready||selectedRow<0||selectedRow>=rowCount)return;Row*r=&rows[selectedRow];W w[512];char s[512];__imp_GetWindowTextW(editBox,w,512);narrow(w,s,512);Character*c=selected>=0?doc.chars+selected:0;int ok=0;if(r->type==ACT_FIELD){
 if(r->f->n==1&&r->f->kind!=2&&(r->f->value<=1)){if(!eq(s,"0")&&!eq(s,"1")){err("A flag must be 0 or 1.");return;}}
 if(eq(r->name,"Level")){U64 l;if(!num(s,&l)||l<1||l>1000){err("Level must be 1 to 1000.");return;}}
 if(selected<0&&*s=='-'){err("Party resources must not be negative.");return;}
 ok=changeField(r->f,s);
 }else if(c&&r->type==ACT_SKILL){__imp_GetWindowTextW(skillLevel,w,512);narrow(w,s,512);U64 lv;if(!num(s,&lv)||lv>MAX_EDIT_SKILL){err("Skill level must be 0 to 64. Higher values may break the game.");return;}char m[32];int ma=(int)__imp_SendMessageW(skillMastery,CB_GETCURSEL,0,0);if(ma>=0){ustr((U64)ma,m);app(s,",",sizeof s);app(s,m,sizeof s);ok=updateSkill(c,r->name,s);}}else if(c&&r->type==ACT_SPELL&&(eq(s,"0")||eq(s,"1")))ok=setSpell(c,r->id,*s=='1');else if(c&&r->type==ACT_COND&&eq(s,"0"))ok=cure(c,r->ix);
 if(ok&&category==6&&c)c->invEdited=1;
 if(!ok){err("Invalid input or unsupported change. Use the format shown below the field list.");return;}int old=selectedRow;mark();fillParty();fillRows();if(old<rowCount){__imp_SendMessageW(fieldList,LB_SETCURSEL,old,0);selectRow();}}
static void preset(void){if(!ready)return;if(selected<0){setNum(&doc.party[0],1000000);}
 else{Character*c=doc.chars+selected;if(category==0){for(int i=9;i<16;i++)setNum(&c->f[i],100);}else if(category==1){if(!maxAllSkills(c,skillCatalog,sizeof skillCatalog/sizeof *skillCatalog)){err("Not enough capacity to learn all skills. No changes applied.");return;}}else if(category==2){return;}else if(category==3)cure(c,-1);else{Item*z=category==6?c->items:c->equip;size_t n=category==6?c->ni:16;if(category==6)c->invEdited=1;for(size_t i=0;i<n;i++)if(z[i].f[IID].value){setNum(&z[i].f[IDENT],1);setNum(&z[i].f[BROKEN],0);}}}mark();fillRows();}
static int repairSkills(void){if(!ready)return 0;size_t n=docSkillOverLimit(&doc);if(!n)return 1;char msg[400],number[32];ustr(n,number);cp(msg,"This save contains ",sizeof msg);app(msg,number,sizeof msg);app(msg," skill levels above 64. Lower those levels to 64 across ALL saved party and inn characters? Existing mastery, lower levels and unlearned skills stay unchanged. No file is written until you save.",sizeof msg);W w[500];wide(msg,w,500);if(__imp_MessageBoxW(win,w,L"Repair excessive skill levels",MB_YESNO|0x30|0x100)!=IDYES)return 0;clampAllOverLimit(&doc);mark();fillRows();status("Over-limit skill levels repaired to 64. Save to apply the changes.");return 1;}
static void scan(void){saveCount=0;__imp_SendMessageW(savePicker,CB_RESETCONTENT,0,0);if(!gameLocated)return;FIND fd;W pattern[600];pathJoin(pattern,SAVE_DIR,L"*.oysav");H h=__imp_FindFirstFileW(pattern,&fd);if(h!=INVALID){do{if(!(fd.attrs&16)&&saveCount<512){SaveEnt*e=&saves[saveCount++];wcopy(e->name,fd.name,260);e->time=((U64)fd.write.hi<<32)|fd.write.lo;}}while(__imp_FindNextFileW(h,&fd));__imp_FindClose(h);}
 for(int i=1;i<saveCount;i++){SaveEnt e=saves[i];int j=i;while(j&&saves[j-1].time<e.time){saves[j]=saves[j-1];j--;}saves[j]=e;}__imp_SendMessageW(savePicker,CB_RESETCONTENT,0,0);for(int i=0;i<saveCount;i++)__imp_SendMessageW(savePicker,CB_ADDSTRING,0,(LPARAM)saves[i].name);if(saveCount)__imp_SendMessageW(savePicker,CB_SETCURSEL,0,0);
}
static void closeDoc(void){B*b=doc.b;freeDoc(&doc);release(b);clearPatches();ready=0;dirty=0;saveControls();}
static void openSelected(int ask){int i=(int)__imp_SendMessageW(savePicker,CB_GETCURSEL,0,0);if(i<0||i>=saveCount)return;if(ask&&dirty&&!yes("Discard the pending edits and load this save?")){for(int j=0;j<saveCount;j++)if(weq(saves[j].name,sourceName)){__imp_SendMessageW(savePicker,CB_SETCURSEL,j,0);break;}return;}
 closeDoc();if(wlen(SAVE_DIR)+1+wlen(saves[i].name)>=600){err("Save path is too long.");fillParty();fillRows();return;}pathJoin(currentPath,SAVE_DIR,saves[i].name);wcopy(sourceName,saves[i].name,260);size_t n;B*b=loadFile(currentPath,&n);if(!b){status("Couldn't read save file. Close OpenYAMM and refresh.");fillParty();fillRows();return;}
 if(!parse(&doc,b,n)){char e[400];cp(e,doc.error,sizeof e);closeDoc();status(e);err(e);fillParty();fillRows();return;}ready=1;selected=-1;selectedItem=-1;gx=gy=0;category=0;spellPage=0;fillParty();fillRows();saveControls();char s[400];cp(s,"Loaded latest save automatically | Map: ",sizeof s);app(s,doc.map,sizeof s);app(s," | Original stays unchanged",sizeof s);status(s);}
/* Verify the precise bytes of a file without allocating another full save. */
static int equalBytes(const B*a,const B*b,size_t n){for(size_t i=0;i<n;i++)if(a[i]!=b[i])return 0;return 1;}
static int fileMatches(H f,const B*bytes,size_t n){long long size=0;if(!__imp_GetFileSizeEx(f,&size)||size<0||(U64)size!=n)return 0;B*buf=alloc(65536);if(!buf)return 0;int ok=1;for(size_t p=0;p<n;){size_t len=n-p>65536?65536:n-p;if(!readAt(f,p,buf,len)||!equalBytes(buf,bytes+p,len)){ok=0;break;}p+=len;}release(buf);return ok;}
static int pathMatches(const W*path,const B*bytes,size_t n){H f=__imp_CreateFileW(path,0x80000000u,1|4,0,3,0x80,0);if(f==INVALID)return 0;int ok=fileMatches(f,bytes,n);__imp_CloseHandle(f);return ok;}
typedef struct{const W*source,*backup,*stage;H lock;} WinSave;
static int winSourceMatches(void*ctx,const B*b,size_t n){WinSave*t=ctx;return fileMatches(t->lock,b,n)&&pathMatches(t->source,b,n);}
static int winWriteBackup(void*ctx,const B*b,size_t n){WinSave*t=ctx;return writeNew(t->backup,b,n)&&pathMatches(t->backup,b,n);}
static int winWriteStage(void*ctx,const B*b,size_t n){return writeNew(((WinSave*)ctx)->stage,b,n);}
static int winStageMatches(void*ctx,const B*b,size_t n){return pathMatches(((WinSave*)ctx)->stage,b,n);}
static int winReplace(void*ctx){WinSave*t=ctx;/* Windows may refuse to replace an open destination, so release our read lock immediately before the same-directory rename. */__imp_CloseHandle(t->lock);t->lock=INVALID;return __imp_MoveFileExW(t->stage,t->source,1|8);}
static void winDiscardStage(void*ctx){__imp_DeleteFileW(((WinSave*)ctx)->stage);}
static int confirmOverwrite(void){
 W warning[1000];wcopy(warning,L"WARNING: This will permanently replace the selected save file:\r\n\r\n",1000);wapp(warning,currentPath,1000);
 wapp(warning,L"\r\n\r\nThere is no Undo in YAMche after overwriting. A separate backup of the original will be created before the replacement. Close OpenYAMM before continuing.\r\n\r\nDo you want to overwrite this save?",1000);
 return __imp_MessageBoxW(win,warning,L"Confirm permanent save overwrite",MB_YESNO|0x30|0x100)==IDYES;
}
static int savePaths(int overwrite,W*outName,W*out,W*backupName,W*backup,W*stage){
 W base[260];wcopy(base,sourceName,260);int len=wlen(base);if(len>=6)base[len-6]=0;if(wlen(base)>200)base[200]=0;
 for(int k=1;k<10000;k++){W wn[40];char sn[32];ustr(k,sn);wide(sn,wn,40);wcopy(backupName,base,260);wapp(backupName,L"-original-",260);wapp(backupName,wn,260);wapp(backupName,L".oysav",260);if(wlen(BACKUP_DIR)+1+wlen(backupName)>=600)return 0;pathJoin(backup,BACKUP_DIR,backupName);
 if(__imp_GetFileAttributesW(backup)!=0xffffffffu)continue;
 if(overwrite){wcopy(outName,sourceName,260);wcopy(out,currentPath,600);W stageName[260];wcopy(stageName,base,260);wapp(stageName,L"-yamche-stage-",260);wapp(stageName,wn,260);wapp(stageName,L".tmp",260);if(wlen(SAVE_DIR)+1+wlen(stageName)>=600)return 0;pathJoin(stage,SAVE_DIR,stageName);if(__imp_GetFileAttributesW(stage)!=0xffffffffu)continue;}
 else{wcopy(outName,base,260);wapp(outName,L"-edited-",260);wapp(outName,wn,260);wapp(outName,L".oysav",260);if(wlen(SAVE_DIR)+1+wlen(outName)>=600)return 0;pathJoin(out,SAVE_DIR,outName);if(__imp_GetFileAttributesW(out)!=0xffffffffu)continue;}
 return 1;}return 0;
}
static void makeEditedSave(int overwrite){
 if(!ready||!dirty)return;if(overwrite&&!confirmOverwrite())return;if(docSkillOverLimit(&doc)&&!repairSkills()){status("Save cancelled: repair skill levels above 64 first.");return;}
 size_t n=0;B*b=edited(&doc,&n);if(!b){err("Could not serialize edited data.");return;}
 Doc test;if(!parse(&test,b,n)){char e[400];cp(e,"Output rejected: ",sizeof e);app(e,test.error,sizeof e);freeDoc(&test);release(b);err(e);return;}
 int valid=test.active==doc.active&&test.nc==doc.nc&&eq(test.map,doc.map);
 for(size_t j=0;valid&&j<doc.nc;j++){Character*a=doc.chars+j,*v=test.chars+j;if(a->ni!=v->ni||a->ns!=v->ns||a->nsp!=v->nsp)valid=0;for(size_t k=0;valid&&k<a->ni;k++)for(int m=0;m<17;m++)if(a->items[k].f[m].value!=v->items[k].f[m].value)valid=0;for(size_t k=0;valid&&k<a->ns;k++)if(!eq(a->skills[k].key,v->skills[k].key)||a->skills[k].level!=v->skills[k].level||a->skills[k].mastery!=v->skills[k].mastery)valid=0;for(size_t k=0;valid&&k<a->nsp;k++)if(a->spells[k]!=v->spells[k])valid=0;}
 if(!valid){freeDoc(&test);release(b);err("Output failed party and map verification.");return;}
 __imp_CreateDirectoryW(TOOL_DIR,0);__imp_CreateDirectoryW(BACKUP_DIR,0);
 W outName[260],backup[600],out[600],backupName[260],stage[600];const char*error=0;
 if(!dirExists(BACKUP_DIR)){error="Could not create the backup folder. Nothing was saved.";goto fail;}
 if(!savePaths(overwrite,outName,out,backupName,backup,stage)){error="No unused backup or output name found.";goto fail;}
 if(overwrite){
 unsigned attrs=__imp_GetFileAttributesW(currentPath);if(attrs==0xffffffffu||(attrs&(16|0x400))){error="Selected save is missing, or is a directory or redirected file. Refresh before overwriting.";goto fail;}
 /* Deny concurrent writers and renames while preparing and verifying the replacement. */
 H lock=__imp_CreateFileW(currentPath,0x80000000u,1,0,3,0x80,0);
 if(lock==INVALID){error="The save is busy or unavailable. Close OpenYAMM and refresh before overwriting.";goto fail;}
 WinSave ctx={currentPath,backup,stage,lock};SaveTransaction txn={&ctx,winSourceMatches,winWriteBackup,winWriteStage,winStageMatches,winReplace,winDiscardStage};
 SaveResult result=overwriteTransaction(&txn,doc.b,doc.n,b,n);if(ctx.lock!=INVALID)__imp_CloseHandle(ctx.lock);
 if(result!=SAVE_REPLACED){switch(result){case SAVE_SOURCE_CHANGED:error="The save changed on disk since it was loaded, or could not be verified. Overwrite cancelled. Refresh and try again.";break;case SAVE_BACKUP_FAILED:error="Could not create and verify a backup. The overwrite was cancelled.";break;case SAVE_STAGE_FAILED:error="Could not write the temporary save. The original backup remains.";break;case SAVE_STAGE_INVALID:error="Temporary save verification failed. The original backup remains.";break;default:error="Windows could not replace the save. The original backup remains in YAMMEditor\\Backups. Close OpenYAMM and check the file permissions.";break;}goto fail;}
 }else{
 if(!writeNew(backup,doc.b,doc.n)||!pathMatches(backup,doc.b,doc.n)){error="Could not create and verify a backup. Nothing edited was saved.";goto fail;}
 if(!writeNew(out,b,n)){error="Could not write edited copy. Original backup remains.";goto fail;}if(!pathMatches(out,b,n)){error="Edited copy verification failed. Original backup remains; do not load the unverified copy.";goto fail;}
 }
 /* Rebase in-memory state to the verified saved bytes, including all new offsets. */
 {B*old=doc.b;freeDoc(&doc);release(old);clearPatches();doc=test;dirty=0;ready=1;wcopy(currentPath,out,600);wcopy(sourceName,outName,260);saveControls();scan();for(int i=0;i<saveCount;i++)if(weq(saves[i].name,sourceName)){__imp_SendMessageW(savePicker,CB_SETCURSEL,i,0);break;}fillParty();fillRows();}
 {W msg[1000];wcopy(msg,overwrite?L"Save overwritten successfully:\r\n":L"Edited copy saved successfully:\r\n",1000);wapp(msg,outName,1000);wapp(msg,L"\r\n\r\nOriginal backup:\r\n",1000);wapp(msg,backup,1000);label(statusLabel,overwrite?"Current save replaced. Original backup preserved.":"Edited copy saved. Original and backup preserved.");__imp_MessageBoxW(win,msg,L"Saved successfully",MB_ICONINFORMATION);}return;
 fail:freeDoc(&test);release(b);err(error?error:"Save failed.");
}

#include "advanced_ui.h"
static void chooseGame(void){if(dirty&&!yes("Discard pending edits and switch game folders?"))return;W display[260],path[600];BROWSE bi={0};bi.owner=win;bi.display=display;bi.title=L"Select the OpenYAMM directory that contains the saves folder.";bi.flags=1;H item=__imp_SHBrowseForFolderW(&bi);if(!item)return;int ok=__imp_SHGetPathFromIDListW(item,path);__imp_CoTaskMemFree(item);if(!ok)return;
 W root[600];wcopy(root,path,600);if(!chooseRoot(root)){parentPath(root);if(!chooseRoot(root)){err("No saves directory found. Select the OpenYAMM game folder (or its saves subfolder).");return;}}
 closeDoc();resetCatalog();catalogLoaded=0;selected=-1;category=0;rememberRoot();scan();if(saveCount)openSelected(0);else{fillParty();fillRows();status("No .oysav files found. Make a manual save, close the game, and click Refresh.");}
}
static LRESULT API proc(H h,unsigned m,WPARAM w,LPARAM l){if(m==WM_CREATE){win=h;ctrl(L"STATIC",L"YAMche - OpenYAMM 3.30 Character & Inventory Editor",0,16,10,950,24,0);ctrl(L"BUTTON",L"Choose game folder",WS_TABSTOP,985,8,210,29,117);
 ctrl(L"STATIC",L"Save game (newest first)",0,16,43,170,21,0);savePicker=ctrl(L"COMBOBOX",L"",WS_TABSTOP|WS_VSCROLL|3,190,40,780,250,101);refreshButton=ctrl(L"BUTTON",L"Refresh / load newest",WS_TABSTOP,985,39,210,31,102);
 ctrl(L"STATIC",L"Party members",0,16,85,220,22,0);partyList=ctrl(L"LISTBOX",L"",WS_BORDER|WS_TABSTOP|WS_VSCROLL|1,16,108,240,485,103);
 heading=ctrl(L"STATIC",L"No save loaded",0,270,85,920,23,0);
 for(int i=0;i<7;i++){W name[40];wide(catNames[i],name,40);categoryButtons[i]=ctrl(L"BUTTON",name,WS_TABSTOP,270+i*132,110,128,30,110+i);}
 fieldList=ctrl(L"LISTBOX",L"",WS_BORDER|WS_TABSTOP|WS_VSCROLL|1,270,148,925,366,104);
 editBox=ctrl(L"EDIT",L"",WS_BORDER|WS_TABSTOP|0x80,270,520,410,30,105);
 applyButton=ctrl(L"BUTTON",L"Apply value",WS_TABSTOP,700,520,130,30,106);
 presetButton=ctrl(L"BUTTON",L"Quick preset",WS_TABSTOP,270,558,290,32,107);
 fieldHint=ctrl(L"STATIC",L"",0,270,600,925,44,0);
 saveButton=ctrl(L"BUTTON",L"Save edited copy",WS_TABSTOP,16,596,240,29,108);
 overwriteButton=ctrl(L"BUTTON",L"Overwrite current save...",WS_TABSTOP,16,628,240,29,118);
 ctrl(L"BUTTON",L"Open saves directory",WS_TABSTOP,16,660,240,28,109);
 statusLabel=ctrl(L"STATIC",L"Locating recent saves...",0,270,650,925,42,0);saveControls();__imp_EnableWindow(applyButton,0);setupAdvanced();scan();if(saveCount)openSelected(0);else{pageMode();status(gameLocated?"No .oysav files found. Create a manual save in OpenYAMM first.":"Choose your OpenYAMM folder to get started.");}return 0;}
 if(m==0x002c){MEASUREITEM*mi=(MEASUREITEM*)l;if(mi&&mi->id==542){mi->height=30;return 1;}}
 if(m==0x002b){DRAWITEM*di=(DRAWITEM*)l;if(di&&di->id==542){paintCatalogChoice(di);return 1;}}
 if(m==WM_COMMAND){int id=(int)(w&0xffff),code=(int)((w>>16)&0xffff);if(id==101&&code==1)openSelected(1);else if(id==102&&code==0){if(!dirty||yes("Discard pending edits and reload newest save?")){scan();if(saveCount)openSelected(0);else status("No saves found.");}}else if(id==103&&code==1){selected=(int)__imp_SendMessageW(partyList,LB_GETCURSEL,0,0)-1;selectedItem=-1;gx=gy=0;spellPage=0;fillRows();}else if(id==104&&code==1)selectRow();else if(id==106&&code==0)applyEdit();else if(id==107&&code==0)preset();else if(id==108&&code==0)makeEditedSave(0);else if(id==118&&code==0)makeEditedSave(1);else if(id==119&&code==0&&ready&&category==1)repairSkills();else if(id==109&&code==0){if(gameLocated)__imp_ShellExecuteW(win,L"open",SAVE_DIR,0,0,1);else chooseGame();}else if(id==117&&code==0)chooseGame();else if(id>=110&&id<=116&&code==0){if(ready){category=id-110;selectedItem=-1;gx=gy=0;spellPage=0;if(selected<0){selected=0;fillParty();}fillRows();}}else advanceCommand(id,code);return 0;}
 if(m==WM_CLOSE){if(dirty&&!yes("Close without saving pending changes?"))return 0;}if(m==WM_DESTROY){closeDoc();__imp_PostQuitMessage(0);return 0;}return __imp_DefWindowProcW(h,m,w,l);}
void API entry(void){
 __imp_SetProcessDPIAware();instance=__imp_GetModuleHandleW(0);
 detectGame();
 WCLASS wc={0};wc.cbSize=sizeof wc;wc.proc=proc;wc.instance=instance;wc.cursor=__imp_LoadCursorW(0,(const W*)(intptr_t)32512);wc.icon=__imp_LoadIconW(instance,(const W*)(intptr_t)101);if(!wc.icon)wc.icon=__imp_LoadIconW(0,(const W*)(intptr_t)32512);wc.smallIcon=__imp_LoadImageW(instance,(const W*)(intptr_t)101,1,16,16,0x8000);if(!wc.smallIcon)wc.smallIcon=wc.icon;wc.background=(H)(intptr_t)16;wc.name=L"YAMMNativeEditor243";if(!__imp_RegisterClassExW(&wc)){__imp_MessageBoxW(0,L"Could not initialize window.",L"YAMM Save Editor",16);__imp_ExitProcess(1);}
 const W*mainClass=wc.name;wc.name=L"YAMcheIconPanel";wc.proc=iconPanelProc;wc.background=0;wc.icon=0;wc.smallIcon=0;if(!__imp_RegisterClassExW(&wc))__imp_ExitProcess(1);
 win=__imp_CreateWindowExW(0,mainClass,L"YAMche 2.5 - OpenYAMM 3.30",0x00CA0000u,50,35,1230,745,0,0,instance,0);if(!win){__imp_MessageBoxW(0,L"Could not open editor window.",L"YAMM Save Editor",16);__imp_ExitProcess(1);}__imp_ShowWindow(win,1);__imp_UpdateWindow(win);if(!gameLocated)chooseGame();MSG msg;while(__imp_GetMessageW(&msg,0,0,0)>0){__imp_TranslateMessage(&msg);__imp_DispatchMessageW(&msg);}__imp_ExitProcess(0);
}

#ifdef YAMCHE_STANDARD_TOOLCHAIN
/* Conventional CRT startup and linker; no custom PE entrypoint in review builds. */
int main(void){entry();return 0;}
#endif
