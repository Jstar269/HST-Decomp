/* HSTMATCH module=hstp_trans_main.prx start=0x00054130 end=0x000541d8 symbol=FUN_00054130 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the ModelResource of hst/model.h, is passed to the first callee again and is returned as a pointer; exact match verified; names and types await human review. */
#include "hst/model.h"

extern void FUN_00054260(ModelResource *self);
extern int FUN_0005427c(ModelResource *self, const char *name, char *base, int a3, int a4, int a5, unsigned flags);

/* Constructor that loads the file called name. */
ModelResource *FUN_00054130(ModelResource *self, const char *name, char *base, int a3, int a4, int a5, unsigned flags)
{
  self->unk18[0] = 0;
  self->unk18[1] = 0;
  self->unk18[2] = 0;
  self->unk18[3] = 0;
  self->unk18[4] = 0;
  self->unk18[5] = 0;
  FUN_00054260(self);
  FUN_0005427c(self, name, base, a3, a4, a5, flags);
  return self;
}
