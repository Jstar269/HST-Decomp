/* HSTMATCH module=hstp_trans_main.prx start=0x000b65a8 end=0x000b65e8 symbol=FUN_000b65a8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v2) corrected by an AI agent (Codex, gpt-6.3-astra): read the player motion and use two range guards, and by an AI agent (Claude Code, claude-opus-5-6): write the range test as one condition; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

int FUN_000b65a8(CharaPlayer *self)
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
