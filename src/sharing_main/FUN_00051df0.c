/* HSTMATCH module=hstp_trans_main.prx start=0x00051df0 end=0x00051e04 symbol=FUN_00051df0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the result of the callee is returned, as the callers use it; the object is the Texture of hst/texture.h; exact match verified; names and types await human review. */
#include "hst/texture.h"

extern char DAT_003ba4b0[];
extern void *FUN_000508a0(void *system, int id, int level);

/* The pixels of the texture. */
void *FUN_00051df0(const Texture *self)
{
  return FUN_000508a0(DAT_003ba4b0, self->id, 0);
}
