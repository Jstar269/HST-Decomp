/* HSTMATCH module=EBOOT.BIN start=0x000b3390 end=0x000b33d0 symbol=FUN_000b3390 lang=c99 */
/* Clone of src/sharing_main/FUN_000b65a8.c (hstclone.py tag u4r2e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read the player motion and use two range guards, and by an AI agent (Claude Code, claude-opus-5-6): write the range test as one condition; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

int FUN_000b3390(CharaPlayer *self)
{
  MotionEffect *effect;
  int motion;

  effect = self->model->effect;
  if (effect != 0) {
    motion = effect->motion;
  } else {
    motion = MOTION_UNSET;
  }
  if (motion >= 0x37 && motion < 0x44) return 1;
  return 0;
}
