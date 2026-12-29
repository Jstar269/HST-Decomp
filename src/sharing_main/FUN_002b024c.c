/* HSTMATCH module=hstp_trans_main.prx start=0x002b024c end=0x002b0258 symbol=FUN_002b024c lang=c99 */
/* Clone of src/eboot/FUN_001d62f8.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the layout item and its drawing pane come from the pane header; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

/* Hands out the drawing pane of a layout item. */
void FUN_002b024c(PaneItem *item, void **pane)
{
  *pane = item->unk20;
}
