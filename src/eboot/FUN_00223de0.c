/* HSTMATCH module=EBOOT.BIN start=0x00223de0 end=0x00223e18 symbol=FUN_00223de0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/dual_entry_pane.h"

extern void FUN_000ffb3c();
extern void FUN_00103628();

/* Shows the pane, but hides its layer. */
void FUN_00223de0(DualEntryPane *pane)
{
  FUN_00103628(pane,0);
  pane->base.hidden = 0;
  FUN_000ffb3c(pane->layer,1);
}
