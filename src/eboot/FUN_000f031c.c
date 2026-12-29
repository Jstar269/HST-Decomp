/* HSTMATCH module=EBOOT.BIN start=0x000f031c end=0x000f0350 symbol=FUN_000f031c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/ingame_panes.h"

extern void FUN_00103628();

/* Hide the fade-cycle pane, with its fade level at zero. */
void FUN_000f031c(FadeCyclePane *self)
{
  FUN_00103628(self,1);
  self->base.hidden = 1;
  self->scale = 0.0f;
}
