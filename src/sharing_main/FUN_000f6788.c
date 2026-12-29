/* HSTMATCH module=hstp_trans_main.prx start=0x000f6788 end=0x000f67b4 symbol=FUN_000f6788 lang=c99 */
/* Clone of src/eboot/FUN_000eecc4.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag means hidden, as the draw function shows; the callee has a prototype; exact match verified; names and types await human review. */
#include "hst/pane_shown.h"

extern void FUN_00108f54(PaneFlag54 *pane, int hidden);

/* Shows the pane again. */
void FUN_000f6788(PaneFlag54 *pane)
{
  FUN_00108f54(pane, 0);
  pane->hidden = 0;
}
