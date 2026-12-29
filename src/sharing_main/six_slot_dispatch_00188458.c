/* HSTMATCH module=hstp_trans_main.prx start=0x00188458 end=0x001884d4 symbol=FUN_00188458 lang=c99 */
/* Clone of src/eboot/six_slot_dispatch_0017bd64.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (same six-slot loop as 0x0017bce8, field +0x74) (compiled with strength reduction off: i*4 is multiplied in each pass); exact match verified; names and types await human review. */
#include "hst/six_slot_owner.h"
#pragma opt_strength_reduction off

extern void FUN_00058090();

/* Passes each of the six slot values to the handle of the selected item. */
void FUN_00188458(SixSlotOwner *self,int sel)
{
  int handle = self->items[sel]->unk74;
  if (handle != 0) {
    for (int i = 0; i < SIX_SLOT_COUNT; i++) {
      FUN_00058090(handle, i, self->slotValues[i], 0);
    }
  }
}
