/* HSTMATCH module=EBOOT.BIN start=0x001af500 end=0x001af600 symbol=FUN_001af500 lang=c++ */
/* Clone of src/sharing_main/refresh_slot_selection_001bcbd8.cpp (hstclone.py tag u3r2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): index the parts of the menu panel, whose first list row is part 99, in a plain loop; exact match verified; names and types await human review. */
#include "hst/game_state.h"

extern "C" void FUN_000ffb3c(PaneItem *item, int hidden);
extern "C" void FUN_0010b6d4(void *cursor, int first, int last);
extern "C" GameState *FUN_0019d474();
extern "C" void FUN_001acc30(MenuPanel *panel, int on);
extern "C" void FUN_001acf64(MenuPanel *panel, int on);
extern "C" void FUN_001ad350(MenuPanel *panel, int on);
extern "C" void FUN_001ad604(MenuPanel *panel, int on);
extern "C" void FUN_001ad89c(MenuPanel *panel, int on);

extern "C" void FUN_001af500(MenuPanelState *state)
{
  MenuPanel *panel = state->panel;

  FUN_000ffb3c(panel->part[3].item, 1);
  FUN_0010b6d4(panel->cursor, 24, 29);
  u32 cursor = FUN_0019d474()->cursor;
  ItemList *items = &FUN_0019d474()->items;
  for (u32 row = 0; row < items->count; row++) {
    MenuPart &part = panel->part[MENU_PART_ROW + row];
    /* the highlighted row gets flag 0, every other row flag 1 */
    if (cursor == row)
      FUN_000ffb3c(part.item, 0);
    else
      FUN_000ffb3c(part.item, 1);
  }
  FUN_001acc30(panel, 0);
  FUN_001acf64(panel, 0);
  FUN_001ad350(panel, 0);
  FUN_001ad604(panel, 1);
  FUN_001ad89c(panel, 0);
}
