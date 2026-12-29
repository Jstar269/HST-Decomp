/* HSTMATCH module=EBOOT.BIN start=0x001aa208 end=0x001aa244 symbol=FUN_001aa208 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_select.h"
#include "hst/selection_panel.h"

extern u32 FUN_0016b0c0();
extern SlotSelect * FUN_0019d474();

/* Sets the item's sprite frame from the table lookup for the current unk2ec value. */
void FUN_001aa208(SelectionPanel *panel)
{
  int offset;
  
  offset = FUN_0016b0c0(FUN_0019d474()->unk2ec);
  panel->items[7].spr->frame = panel->items[7].spr->baseFrame + offset;
}
