/* HSTMATCH module=hstp_trans_main.prx start=0x000b515c end=0x000b51e4 symbol=FUN_000b515c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): read the shared scene, play-mode flag and player threshold; exact match verified; names and types await human review. */

#include "hst/chara_player.h"

extern CharaScene *DAT_003e19f0;
extern PlayModeState *DAT_003e95c4;
extern float DAT_003ea528;


int FUN_000b515c(CharaPlayer *self)
{
  int mode = DAT_003e19f0->mode;
  if (mode == 4 || mode == 5 || (mode == 7 && DAT_003e95c4->flags->unk78 == 0)) {
    if (self->unk43c >= 0.7f * DAT_003ea528) {
      return 1;
    }
  }
  return 0;
}
