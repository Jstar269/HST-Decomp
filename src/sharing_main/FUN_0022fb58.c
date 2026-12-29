/* HSTMATCH module=hstp_trans_main.prx start=0x0022fb58 end=0x0022fb80 symbol=FUN_0022fb58 lang=c99 */
/* Clone of src/eboot/FUN_000eea50.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the pane is passed on to the draw function, and the flag comes from the shared header; exact match verified; names and types await human review. */
#include "hst/pane_shown.h"

extern void FUN_00108aec(PaneFlag54 *pane);

/* Draws the pane unless it is hidden. */
void FUN_0022fb58(PaneFlag54 *pane)
{
  if (!pane->hidden) {
    FUN_00108aec(pane);
  }
}
