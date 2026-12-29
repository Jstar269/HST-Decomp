/* HSTMATCH module=EBOOT.BIN start=0x001acb5c end=0x001acc30 symbol=FUN_001acb5c lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5, variant v17) corrected by an AI agent: the loop bound read through a pointer to the sub-object at +0x360 (reloaded each iteration), the element address written (param_1 + (offset + 0x7bc)) + 9 words, locals declared counter/selected/offset; corrected by an AI agent (Claude Code, claude-opus-5-6): index the parts of the menu panel, whose first list row is part 99, in a plain loop; exact match verified; names and types await human review. */
#include "hst/game_state.h"

extern "C" {
extern void FUN_000ffb3c(PaneItem *item, int hidden);
extern void FUN_0010b980(MenuCursor *cursor, int index, int unk);
extern GameState *FUN_0019d474();
}

/* Marks the row of the cursor in the list (flag 0; every other row gets flag 1); when `redirect` is set the marker is first moved to that row. */
extern "C" void FUN_001acb5c(MenuPanel *panel, int redirect)
{
  u32 row;
  u32 cursor = FUN_0019d474()->cursor;

  if (redirect != 0) {
    panel->cursor->Hide(0);
    FUN_0010b980(panel->cursor, cursor, 0);
  }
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
