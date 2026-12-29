/* HSTMATCH module=hstp_trans_main.prx start=0x00235654 end=0x0023568c symbol=FUN_00235654 lang=c99 */
/* Clone of src/eboot/FUN_002260e0.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_pane.h"

extern void FUN_00108f54();

/* Hides the screen's pane. */
void FUN_00235654(SlotPaneScreen *screen)
{
  PaneSlotObj *pane;
  
  pane = screen->ctx->pane;
  FUN_00108f54(pane,1);
  pane->hidden = 1;
}
