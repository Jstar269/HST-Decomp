/* HSTMATCH module=EBOOT.BIN start=0x001af80c end=0x001af8d8 symbol=FUN_001af80c lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: declaration order (sets the saved registers), a pointer to the iVar1+0x360 block for the loop count reads, and the entry address grouped as (iVar4 + (iVar5 + 0x7bc)) + 9; corrected by an AI agent (Claude Code, claude-opus-5-6): index the parts of the menu panel, whose first list row is part 99, in a plain loop; exact match verified; names and types await human review. */
#include "hst/game_state.h"

extern "C" {
extern void FUN_000ffb3c(PaneItem *item, int hidden);
extern void FUN_0010b980(MenuCursor *cursor, int index, int unk);
extern GameState *FUN_0019d474();
}

/* Moves the marker to the row of the cursor and marks that row in the list (flag 0; every other row gets flag 1). */
extern "C" void FUN_001af80c(MenuPanelState *state)
{
  MenuPanel *panel = state->panel;
  u32 row;
  u32 cursor = FUN_0019d474()->cursor;

  panel->cursor->Hide(0);
  FUN_0010b980(panel->cursor, cursor, 0);
  ItemList *items = &FUN_0019d474()->items;
  for (row = 0; row < items->count; row++) {
    MenuPart &part = panel->part[MENU_PART_ROW + row];
    /* the highlighted row gets flag 0, every other row flag 1 */
    if (cursor == row)
      FUN_000ffb3c(part.item, 0);
    else
      FUN_000ffb3c(part.item, 1);
  }
}
