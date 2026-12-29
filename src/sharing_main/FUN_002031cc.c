/* HSTMATCH module=hstp_trans_main.prx start=0x002031cc end=0x0020321c symbol=FUN_002031cc lang=c99 */
/* Clone of src/eboot/FUN_001f4c04.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a) corrected by an AI agent: split the byte guard so the dependent object load fills its delay slot before the global-pointer check; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_group.h"

extern u32 DAT_003e1a54;
extern void FUN_0005d42c(int param_1, int param_2, float *param_3);

/* Pass the child's float field to the global handler when the group is active and the child's kind is 1. */
void FUN_002031cc(SlotGroup *self)
{
  GroupChild *child;
  int kind;
  u32 global;

  if (self->active == 0) return;
  child = self->child;
  global = DAT_003e1a54;
  if (global == 0) return;
  kind = child->kind;
  if (kind != 1) return;
  FUN_0005d42c(global, 0, &child->unk110);
}
