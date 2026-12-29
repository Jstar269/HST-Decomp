/* HSTMATCH module=hstp_trans_main.prx start=0x000b65e8 end=0x000b6644 symbol=FUN_000b65e8 lang=c99 */
/* Clone of src/eboot/fun_000b33d0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: separated the inner pointer from its loaded value and kept the nested positive range checks; readability pass; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

extern int FUN_00095a24();

/* True when the model's current motion is in 5..8 and the extra check on the model fails. */
int FUN_000b65e8(CharaPlayer *self)
{
  MotionModel *model = self->model;
  MotionEffect *effect = model->effect;
  int motion;
  if (effect != 0) motion = effect->motion;
  else motion = MOTION_UNSET;
  if (motion >= 5) {
    if (motion < 9) {
      if (FUN_00095a24(model,0) == 0) return 1;
    }
  }
  return 0;
}
