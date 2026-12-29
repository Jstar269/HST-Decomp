/* HSTMATCH module=hstp_trans_main.prx start=0x00209a8c end=0x00209ad4 symbol=FUN_00209a8c lang=c99 */
/* Clone of src/eboot/FUN_001fb374.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the panel is the SlotPanel of slot_panel.h; exact match verified; names and types await human review. */
#include "hst/slot_panel.h"

/* Resets the panel: clears the two counters and sets the cells to -1. */
void FUN_00209a8c(SlotPanel *panel)
{
  int i;

  panel->unk1030 = 0;
  panel->unk1034 = 0;
  for (i = 0; i < PANEL_CELL_COUNT; i++) {
    panel->cells[i] = -1;
  }
}
