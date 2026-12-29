/* HSTMATCH module=hstp_trans_main.prx start=0x00051e04 end=0x00051e18 symbol=FUN_00051e04 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the result of the callee is returned, as the callers use it; the object is the Texture of hst/texture.h; exact match verified; names and types await human review. */
#include "hst/texture.h"

extern char DAT_003ba4b0[];
extern void *FUN_00050920(void *system, int id, int level);

/* The palette of the texture. */
void *FUN_00051e04(const Texture *self)
{
  return FUN_00050920(DAT_003ba4b0, self->id, 0);
}
