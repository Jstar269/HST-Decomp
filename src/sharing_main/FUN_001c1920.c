/* HSTMATCH module=hstp_trans_main.prx start=0x001c1920 end=0x001c192c symbol=FUN_001c1920 lang=c99 */
/* Clone of src/eboot/FUN_001b3538.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): set the fallback sound id; exact match verified; names and types await human review. */
#include "hst/sound_mgr.h"

#include "hst/types.h"

void FUN_001c1920(SoundMgrHolder *self,u32 param_2)
{
  self->mgr->fallback_id = param_2;
}
