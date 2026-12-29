/* HSTMATCH module=EBOOT.BIN start=0x001d1e6c end=0x001d1ec4 symbol=FUN_001d1e6c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent (Codex, gpt-6.3-astra): walked both handles of PairItemsObj and compared the selected index, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/pair_items_obj.h"

extern void FUN_000ffb3c(void *, int);

/* Call the item hook on both items; the flag is 1 for every item except the selected one. */
void FUN_001d1e6c(PairItemsObj *self, unsigned int selected)
{
    unsigned int i;
    for (i = 0; i < PAIR_ITEM_COUNT; i++) {
        FUN_000ffb3c(self->items[i], i != selected);
    }
}
