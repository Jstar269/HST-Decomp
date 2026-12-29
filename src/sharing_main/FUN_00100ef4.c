/* HSTMATCH module=hstp_trans_main.prx start=0x00100ef4 end=0x00100f4c symbol=FUN_00100ef4 lang=c99 */
/* Clone of src/eboot/FUN_000fb7b8.c (hstclone.py tag u3r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the allowed case is tested positively, with one shared return 0; exact match verified; names and types await human review. */
#include "hst/mode_screen.h"
#include "hst/game_mode_state.h"

extern GameModeState * DAT_003e19f0;

#define LIMIT_BLOCKS 10 /* a limits value above this blocks the request */

/* Nonzero when the request is allowed: not in mode 9 or 2, and the limit is not exceeded. */
u32 FUN_00100ef4(ModeScreen *self)
{
  if (DAT_003e19f0 == 0 || (DAT_003e19f0->mode != 9 && DAT_003e19f0->mode != 2)) {
    if (self->core->limits->unkc <= LIMIT_BLOCKS) {
      return 1;
    }
  }
  return 0;
}
