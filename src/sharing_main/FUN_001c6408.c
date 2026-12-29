/* HSTMATCH module=hstp_trans_main.prx start=0x001c6408 end=0x001c6440 symbol=FUN_001c6408 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; prototypes in place of casts; exact match verified; names and types await human review. */
#include "hst/state_obj.h"

extern char DAT_003eaad8[];
extern int FUN_001c0018(void *sound, int *handle);

/* Releases the handle at 0x68 and clears the two values that belong to it. */
void FUN_001c6408(StateObj *self)
{
  FUN_001c0018(DAT_003eaad8, &self->handle68);
  self->unk74 = 0;
  self->unk70 = 0;
}
