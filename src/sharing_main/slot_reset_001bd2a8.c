/* HSTMATCH module=hstp_trans_main.prx start=0x001bd2a8 end=0x001bd3ac symbol=FUN_001bd2a8 lang=c99 */
/* Clone of src/eboot/slot_reset_001afbd0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: while (iVar3 >= 0) loop test, declaration order (pointer after the index), the small clear loops written over the arrays, opt_unroll_loops off (rolled loops); readability pass; exact match verified; names and types await human review. */
#pragma opt_unroll_loops off
#include "hst/types.h"
#include "hst/slot_table.h"

extern int FUN_00063304();

/* Delete every owned slot object (except SLOT_KEEP) and put the counters back to their idle values. */
void FUN_001bd2a8(SlotTable *self)
{
  u32 k;
  int index;
  void **slotp;
  
  index = SLOT_COUNT - 1;
  slotp = &self->slot[SLOT_COUNT - 1];
  do {
    if ((index != SLOT_KEEP) && (*slotp != 0)) {
      FUN_00063304(*slotp,1);
      *slotp = 0;
    }
    index = index + -1;
    slotp = slotp + -1;
  } while (index >= 0);
  self->court_sound = -1;
  self->unk7a0 = -1;
  self->unk7a4 = -1;
  self->unk7a8 = -1;
  self->unk7ac = -1;
  self->unk7b0 = SLOT_COUNT;
  self->unk7b4 = -1;
  self->unk7b8 = SLOT_COUNT;
  self->unk7bc = -1;
  self->unk7c0 = SLOT_COUNT;
  self->unk7c4 = -1;
  self->unk7c8 = SLOT_COUNT;
  for (k = 0; k < 4; k++) {
    self->unk768[k] = 0;
    self->unk798[k] = 0;
  }
  {
    u32 j;
    for (j = 0; j < 4; j++) {
      self->unk778[j] = 0;
    }
  }
  self->unk788 = 0;
  {
    u32 j;
    for (j = 0; j < 2; j++) {
      self->unk78c[j] = 0;
    }
  }
  self->unk794 = 0;
}
