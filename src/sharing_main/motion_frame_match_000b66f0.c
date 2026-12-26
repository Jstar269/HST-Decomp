/* HSTMATCH module=hstp_trans_main.prx start=0x000b66f0 end=0x000b6770 symbol=FUN_000b66f0 lang=c99 */
/* Clone of src/eboot/motion_frame_match_000b34d8.c (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

extern int FUN_000b6770(CharaPlayer *);
extern int DAT_0037a6c4;

static inline int frame_matches(MotionEffect *effect)
{
  float frame;
  if (effect)
    frame = effect->frame104;
  else
    frame = 0.0f;
  return frame == (float)(3 - DAT_0037a6c4);
}

int FUN_000b66f0(CharaPlayer *player)
{
  MotionModel *model;
  MotionEffect *effect;
  if (FUN_000b6770(player) != 0) {
    model = player->model;
    effect = model->effect;
    return frame_matches(effect);
  }
  return 0;
}
