/* HSTMATCH module=EBOOT.BIN start=0x000f19b4 end=0x000f19e4 symbol=FUN_000f19b4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the flag means hidden, as the draw function shows; the callee has a prototype; exact match verified; names and types await human review. */
#include "hst/pane_shown.h"

extern void FUN_00103628(PaneFlag78 *pane, int hidden);

/* Hides the pane. */
void FUN_000f19b4(PaneFlag78 *pane)
{
  FUN_00103628(pane, 1);
  pane->hidden = 1;
}
