#include "../src/core.c"
#include <assert.h>
int main(void){
 FILE*f=fopen("tests/fixture.oysav","rb");assert(f);fseek(f,0,SEEK_END);size_t n=ftell(f);rewind(f);B*b=alloc(n);assert(fread(b,1,n,f)==n);fclose(f);Doc d;assert(parse(&d,b,n));assert(d.nc==3&&d.active==2&&d.party[0].value==250);size_t z;B*q=edited(&d,&z);assert(q&&z==n&&!memcmp(q,b,n));release(q);
 Character*c=&d.chars[1];assert(c->hasRuleset&&c->ni==1);
 ItemSpec a={0};a.id=516;a.quantity=1;a.w=2;a.h=3;a.rarity=1;
 assert(!inventoryAdd(c,&a,1,2));assert(!inventoryAdd(c,&a,13,8));int x,y;assert(firstFit(c,a.w,a.h,&x,&y));assert(inventoryAdd(c,&a,x,y));assert(c->ni==2&&c->items[1].f[ARTIFACT].value==516&&c->items[1].f[RARITY].value==1);
 ItemSpec m={0};m.id=1;m.quantity=1;m.w=1;m.h=4;m.tier=7;m.affix=13;m.itemPower=40;m.dropLevel=20;assert(inventoryAdd(c,&m,10,0));assert(!inventoryMove(c,2,1,2));assert(inventoryMove(c,2,11,3));
 assert(setNum(&c->items[0].f[QTY],5));c->invEdited=1;
 ItemSpec quest={0};quest.id=14002;quest.quantity=1;quest.w=1;quest.h=1;assert(inventoryAdd(c,&quest,13,8));assert(inventoryDelete(c,1));assert(c->ni==3);
 setNum(d.party,1000000);setNum(&d.chars[0].f[9],99);cure(d.chars,0);c->skills[0].mastery=4;c->skills[0].level=100;c->skillEdited=1;c->spells[c->nsp++]=21;c->spellEdited=1;
 q=edited(&d,&z);Doc e;assert(q);if(!parse(&e,q,z)){puts(e.error);return 4;}Character*t=&e.chars[1];assert(e.party[0].value==1000000&&e.chars[0].f[9].value==99&&t->skills[0].mastery==4&&t->skills[0].level==100&&t->nsp==3&&t->ni==3);
 assert(t->items[0].f[QTY].value==5);assert(t->items[1].f[IID].value==1&&t->items[1].f[IX].value==11&&t->items[1].f[IY].value==3&&t->items[1].rawSize==73);
 B*raw=q+t->items[1].rawStart;assert(raw[33]==1&&raw[38]==7&&rd(raw+39,2)==13&&rd(raw+41,2)==40&&rd(raw+43,2)==20&&raw[63]==2);assert(t->items[2].f[IID].value==14002);assert(!memcmp(b+n-512,q+z-512,512));
 assert(!memcmp(b+c->items[0].rawStart+33,q+t->items[0].rawStart+33,c->items[0].rawSize-33));
 freeDoc(&e);freeDoc(&d);clearPatches();release(q);release(b);puts("PASS: unchanged round trip, artifact and quest creation, MAW legendary fields, item quantity, collision rejection, auto-fit, relocation, removal, spell and skill editing, intact unknown item metadata and campaign tail");return 0;
}
