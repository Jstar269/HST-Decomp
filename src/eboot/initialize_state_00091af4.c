/* HSTMATCH module=EBOOT.BIN start=0x00091af4 end=0x00091bc8 symbol=FUN_00091af4 lang=c99 data=0x002d28d4 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the arrays are reset in plain loops in place of moving word pointers; exact match verified; names and types await human review. Data: its string literals (2 strings, 0x002d28d4-0x002d28ea) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/model_set.h"

extern int DAT_003386f0[2][4];
extern char DAT_002d2840[];
extern char DAT_002d284c[];
extern void FUN_000944bc();

#pragma opt_unroll_loops off

/* Reset the object to its initial state and rebuild its two bone sub-objects. */
void FUN_00091af4(ModelSet *self)
{
  unsigned int i;
  unsigned int j;
  unsigned int k;

  for (i = 0; i < MODEL_SLOT_COUNT; i++)
    self->model[i] = 0;
  self->unk68 = -1;
  self->unk6c = 0;
  self->unk70 = 0;
  self->unk74 = 0;
  self->unk75 = 0;
  for (j = 0; j < 2; j++) {
    DAT_003386f0[j][0] = 0;
    DAT_003386f0[j][1] = 0;
    DAT_003386f0[j][2] = 0;
  }
  for (k = 0; k < MSET_LINK_COUNT; k++)
    self->link[k] = -1;
  self->unk20 = -1;
  self->entries = 0;
  FUN_000944bc(self->unk80,"Bip01Spine",DAT_002d284c);
  FUN_000944bc(self->unkb0,DAT_002d2840,"Bip01Neck");
}
