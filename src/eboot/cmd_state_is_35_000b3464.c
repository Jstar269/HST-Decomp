/* HSTMATCH module=EBOOT.BIN start=0x000b3464 end=0x000b3490 symbol=FUN_000b3464 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): test the second motion track through the player model; exact match verified; names and types await human review. */

#include "hst/chara_player.h"

int FUN_000b3464(CharaPlayer *self)
{
  MotionEffect *effect = self->model->effect;
  int motion = effect ? effect->motion124 : -1;
  if (motion == 0x35) {
    return 1;
  }
  return 0;
}
