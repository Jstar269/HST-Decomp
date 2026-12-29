/* HSTMATCH module=EBOOT.BIN start=0x002a0e4c end=0x002a0e58 symbol=FUN_002a0e4c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the layout item and its drawing pane come from the pane header; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

/* Hands out the drawing pane of a layout item. */
void FUN_002a0e4c(PaneItem *item, void **pane)
{
  *pane = item->unk20;
}
