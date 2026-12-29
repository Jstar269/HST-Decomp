/* HSTMATCH module=hstp_trans_main.prx start=0x00230b04 end=0x00230b2c symbol=FUN_00230b04 lang=c99 */
/* Clone of src/eboot/FUN_00221590.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the pane is passed on to the draw function, and the flag comes from the shared header; exact match verified; names and types await human review. */
#include "hst/pane_shown.h"

extern void FUN_00108aec(PaneFlag58 *pane);

/* Draws the pane unless it is hidden. */
void FUN_00230b04(PaneFlag58 *pane)
{
  if (!pane->hidden) {
    FUN_00108aec(pane);
  }
}
