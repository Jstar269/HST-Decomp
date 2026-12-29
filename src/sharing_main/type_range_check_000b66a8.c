/* HSTMATCH module=hstp_trans_main.prx start=0x000b66a8 end=0x000b66e8 symbol=FUN_000b66a8 lang=c99 */
/* Clone of src/eboot/type_range_check_000b3490.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

/* True when the model's current motion id is in 118..129. */
int FUN_000b66a8(CharaPlayer *self)
{
  MotionModel *model = self->model;
  MotionEffect *effect = model->effect;
  int motion = effect ? effect->motion : MOTION_UNSET;
  if (motion >= 118) {
    if (motion < 130) return 1;
  }
  return 0;
}
