/* HSTMATCH module=EBOOT.BIN start=0x000b3558 end=0x000b35c4 symbol=FUN_000b3558 lang=c99 */
/* Clone of src/sharing_main/FUN_000b6770.c (hstclone.py tag u5cr2e) corrected by an AI agent (Codex, gpt-6.3-astra): use the player motion chain and a range condition; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/chara_player.h"

u32 FUN_000b3558(CharaPlayer *player)
{
  MotionModel *owner = player->model;
  MotionEffect *p = owner->effect;
  int id = p != 0 ? p->motion : MOTION_UNSET;
  if (id >= 0x44 && id < 0x88) return 1;
  switch (id) {
    case 0x98:
    case 0x9a:
    case 0x9c:
      return 1;
    default:
      return 0;
  }
}
