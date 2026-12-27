#include "../src/core.c"
#define YAMCHE_DATA_ONLY
#include "../src/items_runtime.h"
#include <assert.h>
int main(void){
 const B a[]="1\tsword_test\tTest Sword\t100\tWeapon\tSword\t2d4\t0\t0\t1\tSword\t1\t0\t0\t0\t0\tTest item\n";
 parseTsv(a,sizeof a-1,"engine");assert(defCount==1);assert(findDef(1)&&ieq(findDef(1)->name,"Test Sword"));
 const B y[]="- number: 14001\n  picture: test_icon\n  name: Test Quest Token\n  equip_stat: Misc\n  content_flags: QuestItem\n- {number: 14002, picture: test_ring, name: Test Relic, equip_stat: Ring, material: Relic}\n";
 parseYaml(y,sizeof y-1,"test_mod");assert(defCount==3);assert(findDef(14001)->quest&&findDef(14002)->rarity==2);
 const B sp[]="1\t1\tTest Light\tNone\n2\t2\tTest Flame\tFire\n";parseSpells(sp,sizeof sp-1);
 const B vis[]="inventory\t1\t\t\t\t\t2\t4\t1\t1\n";parseVisuals(vis,sizeof vis-1);finalCatalog();
 assert(findDef(1)->w==2&&findDef(1)->h==4);assert(ieq(localSpell(1)->name,"Test Light"));assert(spellLocalCount==192);
 puts("PASS: local item TSV, mod YAML, footprint and spell parsing (synthetic data)");return 0;
}
