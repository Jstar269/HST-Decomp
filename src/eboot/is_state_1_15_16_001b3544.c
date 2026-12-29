/* HSTMATCH module=EBOOT.BIN start=0x001b3544 end=0x001b3590 symbol=FUN_001b3544 lang=c99 */
/* Clone of src/sharing_main/is_state_1_15_16_001c192c.c (hstclone.py tag s10170158a2r1e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): select the stage sound or its fallback; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag sh2/v0) corrected by an AI agent; exact match verified; names and types await human review. */
#include "hst/sound_mgr.h"

#include "hst/types.h"

u32 FUN_001b3544(SoundMgrHolder *self)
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
