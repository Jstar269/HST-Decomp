/* HSTMATCH module=EBOOT.BIN start=0x0022305c end=0x00223094 symbol=FUN_0022305c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the pane is hidden with 1 and shown with 0, the names said the opposite; exact match verified; names and types await human review. */
#include "hst/dual_entry_pane.h"

extern void FUN_00103628();

/* Hides the pane. */
void FUN_0022305c(ChildPane *pane)
{
  FUN_00103628(pane,1);
  pane->hidden = 1;
  pane->unk60 = -1;
}
