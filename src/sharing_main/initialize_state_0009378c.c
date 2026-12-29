/* HSTMATCH module=hstp_trans_main.prx start=0x0009378c end=0x00093860 symbol=FUN_0009378c lang=c99 data=0x00378af0 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the arrays are reset in plain loops in place of moving word pointers; exact match verified; names and types await human review. Data: its string literals (2 strings, 0x002d28d4-0x002d28ea) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/model_set.h"

extern int DAT_003e1a30[2][4];
extern char DAT_00378a5c[];
extern char DAT_00378a68[];
extern void FUN_000963e0();

#pragma opt_unroll_loops off

/* Reset the object to its initial state and rebuild its two bone sub-objects. */
void FUN_0009378c(ModelSet *self)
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
    DAT_003e1a30[j][0] = 0;
    DAT_003e1a30[j][1] = 0;
    DAT_003e1a30[j][2] = 0;
  }
  for (k = 0; k < MSET_LINK_COUNT; k++)
    self->link[k] = -1;
  self->unk20 = -1;
  self->entries = 0;
  FUN_000963e0(self->unk80,"Bip01Spine",DAT_00378a68);
  FUN_000963e0(self->unkb0,DAT_00378a5c,"Bip01Neck");
}
