/* HSTMATCH module=EBOOT.BIN start=0x00053670 end=0x00053718 symbol=FUN_00053670 lang=c99 */
/* Clone of src/sharing_main/FUN_00054130.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the ModelResource of hst/model.h, is passed to the first callee again and is returned as a pointer; exact match verified; names and types await human review. */
#include "hst/model.h"

extern void FUN_000537a0(ModelResource *self);
extern int FUN_000537bc(ModelResource *self, const char *name, char *base, int a3, int a4, int a5, unsigned flags);

/* Constructor that loads the file called name. */
ModelResource *FUN_00053670(ModelResource *self, const char *name, char *base, int a3, int a4, int a5, unsigned flags)
{
  self->unk18[0] = 0;
  self->unk18[1] = 0;
  self->unk18[2] = 0;
  self->unk18[3] = 0;
  self->unk18[4] = 0;
  self->unk18[5] = 0;
  FUN_000537a0(self);
  FUN_000537bc(self, name, base, a3, a4, a5, flags);
  return self;
}
