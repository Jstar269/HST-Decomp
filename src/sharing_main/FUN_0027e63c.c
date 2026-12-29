/* HSTMATCH module=hstp_trans_main.prx start=0x0027e63c end=0x0027e754 symbol=FUN_0027e63c lang=c99 */
/* Clone of src/eboot/FUN_0026d5fc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
/* Near-miss wip (lane u6cr1-1, hstgen tag a1 origin) corrected by an AI agent: the type/subtype tests are one && condition; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off
#include "hst/types.h"
#include "hst/shop_scene.h"

extern void FUN_00288bcc();
extern void FUN_0028ae08();

/* Switches the scene to a new state: remembers the previous one, resets the per-state fields and fixes up the item list. */
void FUN_0027e63c(ShopScene *scene,int new_state)
{
  ShopItemVec *items;
  ShopItem *item;
  unsigned int index;
  
  scene->prev_state = scene->state;
  scene->state = new_state;
  scene->unk110 = 1;
  scene->unk180 = SHOP_NO_VALUE;
  FUN_0028ae08();
  scene->unk458 = 0;
  FUN_00288bcc(scene,scene->prev_state,scene->state);
  scene->unk8c3 = 0;
  scene->unk114 = 0;
  scene->unk8c4 = 0;
  scene->unk8bc = 0;
  scene->unk8c8 = 0;
  if (scene->state != 7 && scene->state != 1) {
    scene->unkf8 = 0;
  }
  scene->unk99c = 0;
  scene->unk9a0 = 0;
  scene->unk9a4 = 0;
  scene->unk9a8 = 0;
  scene->unk9ac = 0;
  scene->unk8ce = 0;
  items = &scene->items;
  for (index = 0; index < items->count; index++) {
    item = items->data[index];
    if (item->flag == 1) {
      item->small = 0;
    }
    item = items->data[index];
    if (item->type == 4 && item->subtype == 5) {
      item->flag = 0;
    }
  }
}
