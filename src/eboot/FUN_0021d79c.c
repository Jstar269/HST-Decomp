/* HSTMATCH module=EBOOT.BIN start=0x0021d79c end=0x0021d7c4 symbol=FUN_0021d79c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64b) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the pane is passed on to the draw function, and the flag comes from the shared header; exact match verified; names and types await human review. */
#include "hst/pane_shown.h"

extern void FUN_001031e8(PaneFlag54 *pane);

/* Draws the pane unless it is hidden. */
void FUN_0021d79c(PaneFlag54 *pane)
{
  if (!pane->hidden) {
    FUN_001031e8(pane);
  }
}
