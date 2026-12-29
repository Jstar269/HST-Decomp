/* HSTMATCH module=EBOOT.BIN start=0x000fb7b8 end=0x000fb810 symbol=FUN_000fb7b8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the allowed case is tested positively, with one shared return 0; exact match verified; names and types await human review. */
#include "hst/mode_screen.h"
#include "hst/game_mode_state.h"

extern GameModeState * DAT_003386b0;

#define LIMIT_BLOCKS 10 /* a limits value above this blocks the request */

/* Nonzero when the request is allowed: not in mode 9 or 2, and the limit is not exceeded. */
u32 FUN_000fb7b8(ModeScreen *self)
{
  if (DAT_003386b0 == 0 || (DAT_003386b0->mode != 9 && DAT_003386b0->mode != 2)) {
    if (self->core->limits->unkc <= LIMIT_BLOCKS) {
      return 1;
    }
  }
  return 0;
}
