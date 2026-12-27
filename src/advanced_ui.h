#define BM_GETCHECK 0x00f0
#define BM_SETCHECK 0x00f1
static void visible(H h,int b){if(h)__imp_ShowWindow(h,b?5:0);}
static void comboAdd(H h,const char*s){listAdd(h,s,CB_ADDSTRING);}
static int comboSel(H h){return (int)__imp_SendMessageW(h,CB_GETCURSEL,0,0);}
static void comboSet(H h,int i){__imp_SendMessageW(h,CB_SETCURSEL,i,0);}
static unsigned readControlNumber(H h,unsigned limit){W w[128];char a[128];__imp_GetWindowTextW(h,w,128);narrow(w,a,128);U64 n;if(!num(a,&n)||n>limit)return 0;return (unsigned)n;}
static void numLabel(H h,unsigned n){char s[32];ustr(n,s);label(h,s);}
static H button(const W*s,int x,int y,int w,int h,int id){return ctrl(L"BUTTON",s,WS_TABSTOP,x,y,w,h,id);}
static H combo(int x,int y,int w,int id,int editable){return ctrl(L"COMBOBOX",L"",WS_TABSTOP|WS_VSCROLL|(editable?2:3),x,y,w,230,id);}
static H staticLabel(const W*s,int x,int y,int w,int h){return ctrl(L"STATIC",s,0,x,y,w,h,0);}
static void setDimensions(unsigned w,unsigned h){comboSet(dimW,(int)w-1);comboSet(dimH,(int)h-1);}
static void setupAdvanced(void){
 skillLevel=combo(270,520,185,130,1);for(unsigned i=0;i<=MAX_EDIT_SKILL;i++){char n[24];ustr(i,n);comboAdd(skillLevel,n);}skillMastery=combo(466,520,225,131,0);repairSkillsButton=button(L"Repair skills >64 (all characters)",570,558,330,32,119);const char*masteries[]={"Unlearned","Normal","Expert","Master","Grandmaster"};for(int i=0;i<5;i++)comboAdd(skillMastery,masteries[i]);
 for(int i=0;i<36;i++)spellChecks[i]=ctrl(L"BUTTON",L"",WS_TABSTOP|3,270+(i/12)*310,170+(i%12)*32,305,29,300+i);
 spellPrev=button(L"Previous",270,554,100,32,340);spellNext=button(L"Next",378,554,100,32,341);spellPageLabel=staticLabel(L"",486,560,180,28);spellAll=button(L"Tick this page",674,554,135,32,342);spellNone=button(L"Untick this page",817,554,135,32,343);spellLearnAll=button(L"Learn ALL spells",960,554,235,32,344);
 gridView=ctrl(L"YAMcheIconPanel",L"",0,270,152,546,306,400);
 gridInfo=staticLabel(L"",270,465,545,51);
 moveItem=button(L"Move selected to cell",270,520,220,31,530);delItem=button(L"Remove selected",500,520,200,31,531);propertiesButton=button(L"Item properties",710,520,106,31,532);
 catalogInfo=staticLabel(L"",270,560,545,55);
 invLabels[0]=staticLabel(L"Item catalog / search",830,150,350,22);itemSearch=ctrl(L"EDIT",L"",WS_BORDER|WS_TABSTOP|0x80,830,174,365,28,540);
 itemFilter=combo(830,208,365,541,0);const char*f[]={"All items","Quest items","Artifacts","Relics","Special items","Weapons","Armour & accessories","MAW items","Mod / additional worlds"};for(int i=0;i<9;i++)comboAdd(itemFilter,f[i]);comboSet(itemFilter,0);
 itemPicker=ctrl(L"COMBOBOX",L"",WS_TABSTOP|WS_VSCROLL|3|0x10|0x200,830,243,365,310,542);
 previewView=ctrl(L"YAMcheIconPanel",L"",0,830,276,70,70,551);itemInfo=staticLabel(L"",907,276,288,69);
 invLabels[1]=staticLabel(L"Width",830,356,66,22);dimW=combo(895,351,82,543,0);invLabels[2]=staticLabel(L"Height",990,356,62,22);dimH=combo(1055,351,80,544,0);
 for(int i=1;i<=14;i++){char n[10];ustr(i,n);comboAdd(dimW,n);if(i<=9)comboAdd(dimH,n);}setDimensions(1,1);
 invLabels[3]=staticLabel(L"Quantity",830,390,65,20);itemQty=ctrl(L"EDIT",L"1",WS_TABSTOP|WS_BORDER|0x80,895,385,80,28,545);
 invLabels[4]=staticLabel(L"MAW tier",830,424,90,22);itemTier=combo(925,419,270,546,0);const char*tiers[]={"Standard / base item","Common","Uncommon","Rare","Epic","Ancient","Primordial","Legendary","Celestial"};for(int i=0;i<9;i++)comboAdd(itemTier,tiers[i]);comboSet(itemTier,0);
 invLabels[5]=staticLabel(L"Affix",830,458,90,22);itemAffix=combo(925,453,270,547,0);for(int i=0;i<26;i++){char s[128],n[12];ustr(i+11,n);cp(s,n,sizeof s);app(s," - ",sizeof s);app(s,affixNames[i],sizeof s);comboAdd(itemAffix,s);}comboSet(itemAffix,0);
 addHere=button(L"Add at chosen cell",830,489,175,34,548);autoAdd=button(L"Add / auto-fit",1015,489,180,34,549);
 customItem=button(L"Add ID from search (manual)",830,530,365,32,550);
 invLabels[6]=staticLabel(L"Click occupied squares to select an item; click empty squares to choose a target. Use Auto-fit to find the first available space.",830,569,365,68);
 invLabels[7]=staticLabel(L"",0,0,1,1);invLabels[8]=staticLabel(L"",0,0,1,1);
}
static void pageMode(void){int needed=ready&&selected>=0;int sp=needed&&category==2,inv=needed&&category==4,sk=needed&&category==1;int basic=!sp&&!inv;
 visible(fieldList,basic);visible(editBox,basic&&!sk);visible(applyButton,basic);visible(presetButton,basic);visible(fieldHint,basic||sp);visible(skillLevel,sk);visible(skillMastery,sk);visible(repairSkillsButton,sk);__imp_EnableWindow(repairSkillsButton,sk&&docSkillOverLimit(&doc)>0);
 for(int i=0;i<36;i++)visible(spellChecks[i],sp);visible(spellPrev,sp);visible(spellNext,sp);visible(spellPageLabel,sp);visible(spellAll,sp);visible(spellNone,sp);visible(spellLearnAll,sp);
 visible(gridView,inv);visible(previewView,inv);
 H ish[]={itemSearch,itemFilter,itemPicker,dimW,dimH,itemQty,itemTier,itemAffix,itemInfo,gridInfo,addHere,autoAdd,moveItem,delItem,customItem,propertiesButton,catalogInfo};
 for(unsigned i=0;i<sizeof ish/sizeof *ish;i++)visible(ish[i],inv);for(int i=0;i<7;i++)visible(invLabels[i],inv);visible(invLabels[7],0);visible(invLabels[8],0);
}
static unsigned spellIdsAll[6000];static int spellCount;
static const char*spellName(unsigned id){SpellDef*d=localSpell(id);return d&&d->name[0]?d->name:0;}
static void ensureCatalog(void){if(!catalogLoaded){status("Indexing local game tables, asset archives and supported mods...");__imp_UpdateWindow(win);loadCatalog();catalogLoaded=1;status("Local catalog indexed. Original save remains unchanged.");}}
static void fillSpellPage(void){ensureCatalog();Character*c=doc.chars+selected;spellCount=0;for(int i=0;i<spellLocalCount;i++)spellIdsAll[spellCount++]=spellsLocal[i].id;for(size_t i=0;i<c->nsp&&spellCount<6000;i++)if(!localSpell(c->spells[i]))spellIdsAll[spellCount++]=c->spells[i];
 int pages=(spellCount+35)/36;if(spellPage>=pages)spellPage=pages-1;if(spellPage<0)spellPage=0;for(int i=0;i<36;i++){int j=spellPage*36+i;if(j>=spellCount){pageSpell[i]=0;visible(spellChecks[i],0);continue;}unsigned id=pageSpell[i]=spellIdsAll[j];char s[100],n[20];ustr(id,n);cp(s,n,sizeof s);app(s,"  ",sizeof s);const char*name=spellName(id);app(s,name?name:"Spell (local name unavailable)",sizeof s);label(spellChecks[i],s);__imp_SendMessageW(spellChecks[i],BM_SETCHECK,hasSpell(c,id)>=0,0);visible(spellChecks[i],1);}
 char s[100]="Page ",n[24];ustr(spellPage+1,n);app(s,n,100);app(s," of ",100);ustr(pages,n);app(s,n,100);app(s,"   | Learned: ",100);ustr(c->nsp,n);app(s,n,100);app(s,"/",100);ustr(spellCount,n);app(s,n,100);label(spellPageLabel,s);__imp_EnableWindow(spellPrev,spellPage>0);__imp_EnableWindow(spellNext,spellPage+1<pages);label(fieldHint,"Learn ALL applies across every page. Individual ticks remain editable. Spell school, class and mastery requirements may still restrict casting.");
}
static ItemDef*chosenDef(void){int i=comboSel(itemPicker);return i>=0&&i<itemMapCount?defs+itemMap[i]:0;}
static int matchFilter(const ItemDef*d,int f){if(f==1)return d->quest;if(f>=2&&f<=4)return d->rarity==(unsigned)(f-1);if(f==5)return contains(d->type,"weapon")||ieq(d->type,"Missile");if(f==6)return contains("Armor|Shield|Helm|Belt|Cloak|Gauntlets|Boots|Ring|Amulet",d->type)&&*d->type;if(f==7)return ieq(d->package,"MAW");if(f==8)return !ieq(d->package,"engine")&&!ieq(d->package,"MAW");return 1;}
static void describeChoice(int lookup){__imp_InvalidateRect(previewView,0,0);ItemDef*d=chosenDef();if(!d){label(itemInfo,"No matching item. Search by name or exact number.");return;}char s[360],n[30];cp(s,d->package,sizeof s);app(s," | ",sizeof s);app(s,d->type,sizeof s);app(s,d->quest?" | Quest":"",sizeof s);if(d->rarity)app(s,d->rarity==1?" | Artifact":d->rarity==2?" | Relic":" | Special",sizeof s);(void)lookup;resolveDims(d);if(d->w&&d->h){setDimensions(d->w,d->h);app(s," | Verified size",sizeof s);}else{setDimensions(1,1);app(s," | Size unverified; choose exact footprint or let editor check on Add.",sizeof s);}label(itemInfo,s);}
static void rebuildPicker(void){if(!catalogLoaded||settingCatalog)return;settingCatalog=1;W w[260];char query[260];__imp_GetWindowTextW(itemSearch,w,260);narrow(w,query,260);clean(query);int f=comboSel(itemFilter);__imp_SendMessageW(itemPicker,CB_RESETCONTENT,0,0);itemMapCount=0;for(int i=0;i<defCount&&itemMapCount<10000;i++){ItemDef*d=defs+i;char id[24];ustr(d->id,id);if(!matchFilter(d,f)||(*query&&!contains(d->name,query)&&!contains(id,query)&&!contains(d->package,query)))continue;char s[240];cp(s,id,240);app(s," - ",240);app(s,d->name,240);if(d->quest)app(s," [quest]",240);itemMap[itemMapCount++]=i;comboAdd(itemPicker,s);}if(itemMapCount)comboSet(itemPicker,0);describeChoice(0);settingCatalog=0;}
static int gridFind(Character*c,int x,int y){for(size_t i=0;i<c->ni;i++){Item*t=c->items+i;unsigned a=t->f[IX].value,b=t->f[IY].value,w=t->f[IW].value,h=t->f[IH].value;if(t->f[IID].value&&x>=(int)a&&y>=(int)b&&x<(int)(a+w)&&y<(int)(b+h))return (int)i;}return -1;}
static void paintGrid(void){Character*c=doc.chars+selected;int occupied=0;for(int y=0;y<9;y++)for(int x=0;x<14;x++)if(gridFind(c,x,y)>=0)occupied++;__imp_InvalidateRect(gridView,0,0);
 char s[400]="Target cell ",n[32];ustr(gx+1,n);app(s,n,400);app(s,", ",400);ustr(gy+1,n);app(s,n,400);app(s,"   |   ",400);ustr(126-occupied,n);app(s,n,400);app(s," / 126 cells free",400);
 if(selectedItem>=0&&(size_t)selectedItem<c->ni){Item*t=c->items+selectedItem;ItemDef*d=findDef(t->f[IID].value);app(s,"\nSelected: ",400);app(s,d?d->name:"Item ID",400);app(s," (#",400);ustr(t->f[IID].value,n);app(s,n,400);app(s,")",400);}label(gridInfo,s);__imp_EnableWindow(moveItem,selectedItem>=0);__imp_EnableWindow(delItem,selectedItem>=0);char info[240];ustr(defCount,info);app(info," named items | ",240);ustr(zipCount,n);app(info,n,240);app(info," asset archives indexed | ",240);ustr(iconCount+zipIconCount,n);app(info,n,240);app(info," local icons. Missing art shows numeric IDs.",240);if(!defCount)app(info," No item table found; manual IDs remain available.",240);label(catalogInfo,info);}
static void fillInventory(void){ensureCatalog();rebuildPicker();paintGrid();}
static void addInventory(int automatic,int manual){Character*c=doc.chars+selected;ItemDef*d=chosenDef(),temp={0};if(manual){unsigned id=readControlNumber(itemSearch,0xffffffffu);if(!id){err("Type the exact numeric game item ID in the search box first.");return;}d=findDef(id);if(!d){if(!yes("This number is not in the installed or bundled catalog. Add it only if you know it is defined by an enabled mod. Unknown IDs may be removed by the game. Continue?"))return;temp.id=id;cp(temp.name,"Custom item",100);d=&temp;}}
 if(!d){err("Choose an item from the catalog first.");return;}if(d->quest&&!yes("Add this quest item? Quest progress is unchanged; some quests require other flags or events."))return;if(!ieq(d->package,"engine")&&d->package[0]&&!ieq(d->package,"MAW")&&!yes("This item belongs to a world or mod package. It must be installed and enabled in your game. Continue?"))return;
 unsigned w=(unsigned)(comboSel(dimW)+1),h=(unsigned)(comboSel(dimH)+1);if(d->id&&d!=&temp&&resolveDims(d)){w=d->w;h=d->h;setDimensions(w,h);}else{if(!w||!h||!yes("The local icon or saved footprint could not verify this item's size. Confirm you selected the correct width and height for this item."))return;}
 unsigned qty=readControlNumber(itemQty,999999);if(!qty){err("Enter a quantity of at least 1.");return;}int tier=comboSel(itemTier);if(tier<0)tier=0;int maw=0;for(size_t j=0;j<doc.nc;j++)if(doc.chars[j].hasRuleset)maw=1;if(tier&&!maw){err("MAW rarity is only available for characters with saved MAW ruleset data. Choose Standard / base item.");return;}if(tier&&(d->quest||d->rarity||(!contains(d->type,"weapon")&&!ieq(d->type,"Missile")&&!matchFilter(d,6)))){err("MAW loot rarity is intended for ordinary wearable gear, not quest items, unique artifacts or consumables.");return;}
 if(ieq(d->package,"MAW")&&!maw){err("This item is available in MAW ruleset saves only.");return;}
 ItemSpec spec={0};spec.id=d->id;spec.quantity=qty;spec.w=w;spec.h=h;spec.rarity=d->rarity;spec.charges=d->charges;spec.ench=d->ench;spec.power=d->power;spec.special=d->special;spec.tier=(unsigned)tier;spec.affix=tier>=7?(unsigned)(comboSel(itemAffix)+11):0;spec.itemPower=tier?40:0;spec.dropLevel=tier?(unsigned)(c->f[7].value>65535?65535:c->f[7].value):0;
 int x=gx,y=gy;if(automatic&&!firstFit(c,w,h,&x,&y)){err("No contiguous free rectangle fits this item. Move or remove items first.");return;}if(!inventoryAdd(c,&spec,x,y)){err("Item cannot fit at that cell, or its properties are invalid. Try Auto-fit.");return;}selectedItem=(int)c->ni-1;gx=x;gy=y;mark();paintGrid();
}
static void advanceCommand(int id,int code){if(!ready||selected<0)return;Character*c=doc.chars+selected;
 if(category==2){if(id>=300&&id<336&&code==0&&pageSpell[id-300]){if(!setSpell(c,pageSpell[id-300],__imp_SendMessageW(spellChecks[id-300],BM_GETCHECK,0,0)==1)){err("Spell limit reached. No spell was added.");fillSpellPage();return;}mark();fillSpellPage();}else if(id==340&&code==0){spellPage--;fillSpellPage();}else if(id==341&&code==0){spellPage++;fillSpellPage();}else if(id==342&&code==0){if(!learnAllSpells(c,pageSpell,36)){err("Spell limit reached. No spells were added.");return;}mark();fillSpellPage();}else if(id==343&&code==0){for(int j=0;j<36;j++)if(pageSpell[j])setSpell(c,pageSpell[j],0);mark();fillSpellPage();}else if(id==344&&code==0){if(!learnAllSpells(c,spellIdsAll,spellCount)){err("The full catalog exceeds the save limit or memory is unavailable. No spells were added.");return;}mark();fillSpellPage();status("All catalog spells learned for this character. Save an edited copy to apply.");}return;}
 if(category!=4)return;
 if(id==530&&code==0){if(!inventoryMove(c,selectedItem,gx,gy)){err("The selected item does not fit at this location.");return;}mark();paintGrid();}
 else if(id==531&&code==0&&selectedItem>=0&&yes("Remove the selected item from the edited copy?")){if(inventoryDelete(c,selectedItem)){selectedItem=-1;mark();paintGrid();}}
 else if(id==532&&code==0){category=6;fillRows();}
 else if((id==540&&code==0x300)||(id==541&&code==1))rebuildPicker();
 else if(id==542&&code==1&&!settingCatalog)describeChoice(1);
 else if(id==548&&code==0)addInventory(0,0);else if(id==549&&code==0)addInventory(1,0);else if(id==550&&code==0)addInventory(1,1);
}

#include "icon_ui.h"
