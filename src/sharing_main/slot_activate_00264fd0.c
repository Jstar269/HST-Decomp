/* HSTMATCH module=hstp_trans_main.prx start=0x00264fd0 end=0x00265048 symbol=FUN_00264fd0 lang=c99 */
/* Clone of src/eboot/slot_activate_00254b58.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: replaced numeric address 0x3eaad8 with &DAT_003eaad8; readability pass; exact match verified; names and types await human review. */

#include "hst/slot_queue.h"

extern char DAT_003eaad8;
extern void *DAT_003f468c[SLOT_QUEUE_COUNT];
extern void FUN_001a164c();
extern unsigned int FUN_001bfc3c();
extern void FUN_002643dc();

/* Starts the entry of a slot (if it has one) and marks the slot ready. */
void FUN_00264fd0(SlotQueueObj *self,int index)
{
  if (DAT_003f468c[index] != 0) {
    FUN_001a164c(DAT_003f468c[index],index,0,1);
    FUN_002643dc(index);
    self->ready[index] = 1;
    FUN_001bfc3c(&DAT_003eaad8,0x16);
  }
}
