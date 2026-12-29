/* HSTMATCH module=hstp_trans_main.prx start=0x001883dc end=0x00188458 symbol=FUN_001883dc lang=c99 */
/* Clone of src/eboot/six_slot_dispatch_0017bce8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (compiled with strength reduction off: i*4 is multiplied in each pass); exact match verified; names and types await human review. */
#include "hst/six_slot_owner.h"
#pragma opt_strength_reduction off

extern void FUN_00058090();

/* Passes each of the six slot values to the handle of the selected item. */
void FUN_001883dc(SixSlotOwner *self,int sel)
{
  int handle = self->items[sel]->unk68;
  if (handle != 0) {
    for (int i = 0; i < SIX_SLOT_COUNT; i++) {
      FUN_00058090(handle, i, self->slotValues[i], 0);
    }
  }
}
