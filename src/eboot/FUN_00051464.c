/* HSTMATCH module=EBOOT.BIN start=0x00051464 end=0x00051478 symbol=FUN_00051464 lang=c99 */
/* Clone of src/sharing_main/FUN_00051df0.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the result of the callee is returned, as the callers use it; the object is the Texture of hst/texture.h; exact match verified; names and types await human review. */
#include "hst/texture.h"

extern char DAT_00311170[];
extern void *FUN_00050044(void *system, int id, int level);

/* The palette of the texture. */
void *FUN_00051464(const Texture *self)
{
  return FUN_00050044(DAT_00311170, self->id, 0);
}
