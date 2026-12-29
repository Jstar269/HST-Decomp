/* HSTMATCH module=EBOOT.BIN start=0x00115588 end=0x001155c0 symbol=FUN_00115588 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on to the draw function; exact match verified; names and types await human review. */
#include "hst/pane_mode.h"

extern void FUN_001031e8(PaneModeObj *self);

/* Draws the pane unless the flag is set and the count is positive. */
void FUN_00115588(PaneModeObj *self)
{
  if (((self->flags & 8) == 0) || (self->unk88 < 1)) {
    FUN_001031e8(self);
  }
}
