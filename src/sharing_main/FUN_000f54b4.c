/* HSTMATCH module=hstp_trans_main.prx start=0x000f54b4 end=0x000f54f0 symbol=FUN_000f54b4 lang=c99 */
/* Clone of src/eboot/FUN_000efdec.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on to the draw function; exact match verified; names and types await human review. */
#include "hst/pausable_obj.h"

extern void FUN_0005ffd8();
extern void FUN_00108aec(PausableObj *self);

void FUN_000f54b4(PausableObj *self)
{
  if (self->disabled == 0) {
    FUN_00108aec(self);
    FUN_0005ffd8(self->unk90,self->unk9c);
  }
}
