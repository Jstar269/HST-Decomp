/* HSTMATCH module=hstp_trans_main.prx start=0x00054098 end=0x000540d8 symbol=FUN_00054098 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the ModelResource of hst/model.h, is passed to the callee again and is returned as a pointer; exact match verified; names and types await human review. */
#include "hst/model.h"

extern void FUN_00054260(ModelResource *self);

/* Constructor without a file. */
ModelResource *FUN_00054098(ModelResource *self)
{
  self->unk18[0] = 0;
  self->unk18[1] = 0;
  self->unk18[2] = 0;
  self->unk18[3] = 0;
  self->unk18[4] = 0;
  self->unk18[5] = 0;
  FUN_00054260(self);
  return self;
}
