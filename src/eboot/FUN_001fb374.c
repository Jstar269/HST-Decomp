/* HSTMATCH module=EBOOT.BIN start=0x001fb374 end=0x001fb3bc symbol=FUN_001fb374 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the panel is the SlotPanel of slot_panel.h; exact match verified; names and types await human review. */
#include "hst/slot_panel.h"

/* Resets the panel: clears the two counters and sets the cells to -1. */
void FUN_001fb374(SlotPanel *panel)
{
  int i;

  panel->unk1030 = 0;
  panel->unk1034 = 0;
  for (i = 0; i < PANEL_CELL_COUNT; i++) {
    panel->cells[i] = -1;
  }
}
