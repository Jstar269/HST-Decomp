/* HSTMATCH module=EBOOT.BIN start=0x000b34d8 end=0x000b3558 symbol=FUN_000b34d8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

extern int FUN_000b3558(CharaPlayer *);
extern int DAT_002d4360;

static inline int frame_matches(MotionEffect *effect)
{
  float frame;
  if (effect)
    frame = effect->frame104;
  else
    frame = 0.0f;
  return frame == (float)(3 - DAT_002d4360);
}

int FUN_000b34d8(CharaPlayer *player)
{
  MotionModel *model;
  MotionEffect *effect;
  if (FUN_000b3558(player) != 0) {
    model = player->model;
    effect = model->effect;
    return frame_matches(effect);
  }
  return 0;
}
