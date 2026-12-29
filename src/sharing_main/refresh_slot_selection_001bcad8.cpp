/* HSTMATCH module=hstp_trans_main.prx start=0x001bcad8 end=0x001bcbd8 symbol=FUN_001bcad8 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: adapted 0x1acb5c subobject List and element addressing with uVar6 outer and iVar4 inner loop scoping; corrected by an AI agent (Claude Code, claude-opus-5-6): index the parts of the menu panel, whose first list row is part 99, in a plain loop; exact match verified; names and types await human review. */
#include "hst/game_state.h"

extern "C" void FUN_00105470(PaneItem *item, int hidden);
extern "C" void FUN_001118ac(void *cursor, int first, int last);
extern "C" GameState *FUN_001aa91c();
extern "C" void FUN_001ba298(MenuPanel *panel, int on);
extern "C" void FUN_001ba5cc(MenuPanel *panel, int on);
extern "C" void FUN_001ba9b8(MenuPanel *panel, int on);
extern "C" void FUN_001bac6c(MenuPanel *panel, int on);
extern "C" void FUN_001baf04(MenuPanel *panel, int on);

extern "C" void FUN_001bcad8(MenuPanelState *state)
{
  MenuPanel *panel = state->panel;

  FUN_00105470(panel->part[2].item, 1);
  FUN_001118ac(panel->cursor, 15, 23);
  u32 cursor = FUN_001aa91c()->cursor;
  ItemList *items = &FUN_001aa91c()->items;
  for (u32 row = 0; row < items->count; row++) {
    MenuPart &part = panel->part[MENU_PART_ROW + row];
    /* the highlighted row gets flag 0, every other row flag 1 */
    if (cursor == row)
      FUN_00105470(part.item, 0);
    else
      FUN_00105470(part.item, 1);
  }
  FUN_001ba298(panel, 0);
  FUN_001ba5cc(panel, 0);
  FUN_001ba9b8(panel, 1);
  FUN_001bac6c(panel, 0);
  FUN_001baf04(panel, 0);
}
