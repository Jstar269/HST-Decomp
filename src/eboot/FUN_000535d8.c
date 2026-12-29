/* HSTMATCH module=EBOOT.BIN start=0x000535d8 end=0x00053618 symbol=FUN_000535d8 lang=c99 */
/* Clone of src/sharing_main/FUN_00054098.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the ModelResource of hst/model.h, is passed to the callee again and is returned as a pointer; exact match verified; names and types await human review. */
#include "hst/model.h"

extern void FUN_000537a0(ModelResource *self);

/* Constructor without a file. */
ModelResource *FUN_000535d8(ModelResource *self)
{
  self->unk18[0] = 0;
  self->unk18[1] = 0;
  self->unk18[2] = 0;
  self->unk18[3] = 0;
  self->unk18[4] = 0;
  self->unk18[5] = 0;
  FUN_000537a0(self);
  return self;
}
