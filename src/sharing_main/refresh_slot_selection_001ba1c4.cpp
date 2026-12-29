/* HSTMATCH module=hstp_trans_main.prx start=0x001ba1c4 end=0x001ba298 symbol=FUN_001ba1c4 lang=c++ */
/* Clone of src/eboot/refresh_slot_selection_001acb5c.cpp (hstclone.py tag c20s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): index the parts of the menu panel, whose first list row is part 99, in a plain loop; exact match verified; names and types await human review. */
#include "hst/game_state.h"

extern "C" {
extern void FUN_00105470(PaneItem *item, int hidden);
extern void FUN_00111b58(MenuCursor *cursor, int index, int unk);
extern GameState *FUN_001aa91c();
}

/* Marks the row of the cursor in the list (flag 0; every other row gets flag 1); when `redirect` is set the marker is first moved to that row. */
extern "C" void FUN_001ba1c4(MenuPanel *panel, int redirect)
{
  u32 row;
  u32 cursor = FUN_001aa91c()->cursor;

  if (redirect != 0) {
    panel->cursor->Hide(0);
    FUN_00111b58(panel->cursor, cursor, 0);
  }
  ItemList *items = &FUN_001aa91c()->items;
  for (row = 0; row < items->count; row++) {
    MenuPart &part = panel->part[MENU_PART_ROW + row];
    /* the highlighted row gets flag 0, every other row flag 1 */
    if (cursor == row)
      FUN_00105470(part.item, 0);
    else
      FUN_00105470(part.item, 1);
  }
}
