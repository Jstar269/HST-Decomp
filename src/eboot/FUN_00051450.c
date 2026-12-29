/* HSTMATCH module=EBOOT.BIN start=0x00051450 end=0x00051464 symbol=FUN_00051450 lang=c99 */
/* Clone of src/sharing_main/FUN_00051df0.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the result of the callee is returned, as the callers use it; the object is the Texture of hst/texture.h; exact match verified; names and types await human review. */
#include "hst/texture.h"

extern char DAT_00311170[];
extern void *FUN_0004ffc4(void *system, int id, int level);

/* The pixels of the texture. */
void *FUN_00051450(const Texture *self)
{
  return FUN_0004ffc4(DAT_00311170, self->id, 0);
}
