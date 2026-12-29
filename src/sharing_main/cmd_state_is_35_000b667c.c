/* HSTMATCH module=hstp_trans_main.prx start=0x000b667c end=0x000b66a8 symbol=FUN_000b667c lang=c99 */
/* Clone of src/eboot/cmd_state_is_35_000b3464.c (hstclone.py tag dsn8b): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): test the second motion track through the player model; exact match verified; names and types await human review. */

#include "hst/chara_player.h"

int FUN_000b667c(CharaPlayer *self)
{
  MotionEffect *effect = self->model->effect;
  int motion = effect ? effect->motion124 : -1;
  if (motion == 0x35) {
    return 1;
  }
  return 0;
}
