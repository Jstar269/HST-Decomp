/* HSTMATCH module=EBOOT.BIN start=0x001b3538 end=0x001b3544 symbol=FUN_001b3538 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): set the fallback sound id; exact match verified; names and types await human review. */
#include "hst/sound_mgr.h"

#include "hst/types.h"

void FUN_001b3538(SoundMgrHolder *self,u32 param_2)
{
  self->mgr->fallback_id = param_2;
}
