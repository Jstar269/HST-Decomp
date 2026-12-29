/* HSTMATCH module=hstp_trans_main.prx start=0x000f6758 end=0x000f6788 symbol=FUN_000f6758 lang=c99 */
/* Clone of src/eboot/FUN_000ee860.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag means hidden, as the draw function shows; the callee has a prototype; exact match verified; names and types await human review. */
#include "hst/pane_shown.h"

extern void FUN_00108f54(PaneFlag54 *pane, int hidden);

/* Hides the pane. */
void FUN_000f6758(PaneFlag54 *pane)
{
  FUN_00108f54(pane, 1);
  pane->hidden = 1;
}
