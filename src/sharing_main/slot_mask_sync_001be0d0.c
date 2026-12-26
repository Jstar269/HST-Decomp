/* HSTMATCH module=hstp_trans_main.prx start=0x001be0d0 end=0x001be2d4 symbol=FUN_001be0d0 lang=c99 */
/* Reconstruction by an AI agent: port of slot_mask_sync_001b06d4.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00390e3c[];
extern const char DAT_003910a8[];
extern const char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, ...);
#include "hst/slot_table.h"

extern void FUN_00063304(void *, int);
extern void FUN_001be964(SlotTable *, int, int, int, int);

/* Load the `count` slots listed in `slots`; when `prune` is set, first delete every slot object that is not in the list. */
void FUN_001be0d0(SlotTable *table, int *slots, int count, int prune)
{
    int i, j;
    unsigned char used[SLOT_COUNT];
    unsigned char *p;
    int n;

    if (prune != 0) {
        n = SLOT_COUNT;
        p = used;
        if (p != 0) {
            do {
                *p++ = 0;
            } while (--n);
        }
        for (i = 0; i < count; i++)
            used[slots[i]] = 1;
        for (j = 0; j < SLOT_COUNT; j++) {
            if (used[j] == 0) {
                if (table->slot[j] != 0) {
                    FUN_00063304(table->slot[j], 1);
                    table->slot[j] = 0;
                }
            }
        }
    }
    for (j = 0; j < count; j++) {
        if (!(slots[j] >= 0 && slots[j] < 474)) { FUN_001bd5cc(DAT_00390e3c, DAT_003910a8, DAT_00390e78, 2849); for (;;) {} }
        FUN_001be964(table, slots[j], 0, 0, 0);
    }
}
