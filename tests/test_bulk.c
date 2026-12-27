#include "../src/core.c"
#include "../src/catalog.h"
#define YAMCHE_DATA_ONLY
#include "../src/items_runtime.h"
#include <assert.h>
int main(void){
 FILE*f=fopen("tests/fixture.oysav","rb");assert(f);fseek(f,0,SEEK_END);size_t n=ftell(f);rewind(f);B*b=alloc(n);assert(fread(b,1,n,f)==n);fclose(f);Doc d;assert(parse(&d,b,n));Character*c=d.chars+1;size_t known=sizeof skillCatalog/sizeof *skillCatalog;
 assert(setSkillValue(c,"LocalModSkill",8,2));assert(setSpell(c,99999,1));int sword=skillIndex(c,"Sword");cp(c->skills[sword].name,"Existing display name",256);c->skills[sword].level=1200;
 assert(maxAllSkills(c,skillCatalog,known));assert(c->ns==known+1&&c->skills[sword].level==1200&&eq(c->skills[sword].name,"Existing display name"));for(size_t i=0;i<c->ns;i++)assert(c->skills[i].level>=MAX_EDIT_SKILL&&c->skills[i].mastery==4);
 assert(maxAllSkills(c,skillCatalog,known)&&c->ns==known+1);
 finalCatalog();assert(spellLocalCount==192);
 /* Add synthetic installed spells, beyond the previous fixed allocation. */
 for(unsigned i=1000;i<1400;i++)addSpellDef(i,"Synthetic extra spell");
 unsigned ids[6000];for(int i=0;i<spellLocalCount;i++)ids[i]=spellsLocal[i].id;ids[spellLocalCount]=0;ids[spellLocalCount+1]=1;
 assert(learnAllSpells(c,ids,spellLocalCount+2));assert(c->nsp==(size_t)spellLocalCount+1&&c->nsp>258&&hasSpell(c,99999)>=0);assert(learnAllSpells(c,ids,spellLocalCount+2)&&c->nsp==(size_t)spellLocalCount+1);
 for(int i=0;i<spellLocalCount;i++)assert(hasSpell(c,ids[i])>=0);
 assert(setSpell(c,1,0)&&hasSpell(c,1)<0);assert(setSpell(c,1,1)&&hasSpell(c,1)>=0);
 size_t z;B*q=edited(&d,&z);Doc e;assert(q&&parse(&e,q,z));Character*t=e.chars+1;assert(t->ns==known+1&&t->nsp==(size_t)spellLocalCount+1);assert(hasSpell(t,99999)>=0&&skillIndex(t,"LocalModSkill")>=0);for(size_t i=0;i<t->ns;i++)assert(t->skills[i].level>=MAX_EDIT_SKILL&&t->skills[i].mastery==4);
 assert(e.chars[0].ns==2&&e.chars[0].skills[0].level==3&&e.chars[0].nsp==2&&e.chars[2].ns==2&&e.chars[2].nsp==2);assert(!memcmp(b+n-512,q+z-512,512));freeDoc(&e);freeDoc(&d);clearPatches();release(q);release(b);
 /* Capacity failure must not partially edit the character; duplicate/zero IDs do not consume slots. */
 Character a={0};unsigned *extra=alloc((MAX_SAVE_SPELLS+1)*sizeof(unsigned));for(unsigned i=0;i<=MAX_SAVE_SPELLS;i++)extra[i]=i+1;assert(!learnAllSpells(&a,extra,MAX_SAVE_SPELLS+1)&&a.nsp==0&&!a.spellEdited);assert(learnAllSpells(&a,extra,MAX_SAVE_SPELLS)&&a.nsp==MAX_SAVE_SPELLS);assert(!setSpell(&a,MAX_SAVE_SPELLS+1,1)&&a.nsp==MAX_SAVE_SPELLS);release(extra);release(a.spells);
 Character k={0};assert(reserveSkills(&k,MAX_SAVE_SKILLS));k.ns=MAX_SAVE_SKILLS;for(size_t i=0;i<k.ns;i++){ustr(i,k.skills[i].key);k.skills[i].level=1;k.skills[i].mastery=1;}assert(!maxAllSkills(&k,skillCatalog,known)&&!k.skillEdited&&k.skills[0].level==1);assert(!setSkillValue(&k,"NewSkill",1,1));release(k.skills);
 puts("PASS: all 57 catalog skills plus saved mod skills, all 192 baseline spells plus 400 synthetic mod spells, idempotence, bounded growth, atomic limits, and unchanged other characters");
 return 0;
}
