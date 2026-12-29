/* HSTMATCH module=hstp_trans_main.prx start=0x001dfc70 end=0x001dfcc8 symbol=FUN_001dfc70 lang=c99 */
/* Clone of src/eboot/update_pair_001d1e6c.c (hstclone.py tag u5fr1s) corrected by an AI agent (Codex, gpt-6.3-astra): walked both handles of PairItemsObj and compared the selected index, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/pair_items_obj.h"

extern void FUN_00105470(void *, int);

/* Call the item hook on both items; the flag is 1 for every item except the selected one. */
void FUN_001dfc70(PairItemsObj *self, unsigned int selected)
{
    unsigned int i;
    for (i = 0; i < PAIR_ITEM_COUNT; i++) {
        FUN_00105470(self->items[i], i != selected);
    }
}
