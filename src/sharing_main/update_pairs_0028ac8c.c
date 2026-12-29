/* HSTMATCH module=hstp_trans_main.prx start=0x0028ac8c end=0x0028ad10 symbol=FUN_0028ac8c lang=c99 */
/* Clone of src/eboot/update_pairs_002799a8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: declaration order and loop pointer; readability pass; exact match verified; names and types await human review. */
#include "hst/mode_menu.h"

#define SLOT_COUNT 16

extern void FUN_00105470(void *, int);

/* Of the 16 slots, the one at `selected` gets 0 for both of its objects, all others 1. */
void FUN_0028ac8c(ModeMenu *self, int selected)
{
    int i;
    for (i = 0; i < SLOT_COUNT; i++) {
        if (i == selected) {
            FUN_00105470(self->slots[i].left, 0);
            FUN_00105470(self->slots[i].right, 0);
        } else {
            FUN_00105470(self->slots[i].left, 1);
            FUN_00105470(self->slots[i].right, 1);
        }
    }
}
