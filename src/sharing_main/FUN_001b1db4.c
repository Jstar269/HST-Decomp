/* HSTMATCH module=hstp_trans_main.prx start=0x001b1db4 end=0x001b1df0 symbol=FUN_001b1db4 lang=c99 */
/* Clone of src/eboot/FUN_001a47e8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded; range check written as one && condition); exact match verified; names and types await human review. */
#include "hst/slot_select.h"

/* Set the 0/1 mode; 0xff and out-of-range values select 0. */
void FUN_001b1db4(SlotSelect *self,int mode)
{
  if (mode == 0xff) {
    self->mode = 0;
  }
  else if (mode >= 0 && mode < 2) {
    self->mode = mode;
  }
  else {
    self->mode = 0;
  }
}
