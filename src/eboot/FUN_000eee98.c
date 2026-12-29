/* HSTMATCH module=EBOOT.BIN start=0x000eee98 end=0x000eeec8 symbol=FUN_000eee98 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern void FUN_00103628(PaneBase *, int);

/* Hides the small pane. */
void FUN_000eee98(PaneBase *pane)
{
  FUN_00103628(pane,1);
  pane->hidden = 1;
}
