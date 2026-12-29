/* HSTMATCH module=EBOOT.BIN start=0x002260e0 end=0x00226118 symbol=FUN_002260e0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_pane.h"

extern void FUN_00103628();

/* Hides the screen's pane. */
void FUN_002260e0(SlotPaneScreen *screen)
{
  PaneSlotObj *pane;
  
  pane = screen->ctx->pane;
  FUN_00103628(pane,1);
  pane->hidden = 1;
}
