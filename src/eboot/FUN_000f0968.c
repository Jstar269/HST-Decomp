/* HSTMATCH module=EBOOT.BIN start=0x000f0968 end=0x000f0994 symbol=FUN_000f0968 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/ingame_panes.h"

extern void FUN_00103628();

/* Show the ace pane. */
void FUN_000f0968(AcePane *self)
{
  FUN_00103628(self,0);
  self->base.hidden = 0;
}
