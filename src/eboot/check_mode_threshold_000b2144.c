/* HSTMATCH module=EBOOT.BIN start=0x000b2144 end=0x000b21cc symbol=FUN_000b2144 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); corrected by an AI agent (Codex, gpt-6.3-astra): read the shared scene and play-mode flag; corrected by an AI agent (Claude Code, claude-opus-5-6): one condition for the modes, as in the Sharing half; exact match verified; names and types await human review. */

#include "hst/chara_player.h"

extern CharaScene *DAT_003386b0;
extern PlayModeState *DAT_00340284;
extern float DAT_003411e8;


/* True when the game mode allows it and the player's value at 0x43c reaches 0.7 of the global limit. */
int FUN_000b2144(CharaPlayer *self)
{
  int mode = DAT_003386b0->mode;
  if (mode == 4 || mode == 5 || (mode == 7 && DAT_00340284->flags->unk78 == 0)) {
    if (self->unk43c >= 0.7f * DAT_003411e8) {
      return 1;
    }
  }
  return 0;
}
