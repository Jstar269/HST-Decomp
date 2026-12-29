/* HSTMATCH module=hstp_trans_main.prx start=0x001c192c end=0x001c1978 symbol=FUN_001c192c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2/v0) corrected by an AI agent (Codex, gpt-6.3-astra): select the stage sound or its fallback; exact match verified; names and types await human review. */
#include "hst/sound_mgr.h"

#include "hst/types.h"

u32 FUN_001c192c(SoundMgrHolder *self)
{
  int stage;
  int r;

  stage = self->mgr->stage_id;
  stage = (stage < 0) ? self->mgr->fallback_id : stage;
  r = 0;
  switch (stage) {
  case 1:
  case 0xf:
  case 0x10:
    r = 1;
  }
  return r;
}
