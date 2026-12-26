/* HSTMATCH module=hstp_trans_main.prx start=0x001bdbf8 end=0x001bdcfc symbol=FUN_001bdbf8 lang=c99 */
/* Reconstruction by an AI agent: port of set_slot_001b043c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00390e3c[];
extern const char DAT_00391030[];
extern const char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, ...);
extern const char DAT_00390e8c[];
#include "hst/slot_table.h"

#define SLOT_ID_BASE 0x15b   /* added to the caller's id to get the slot number */

extern void FUN_001bdfd8(SlotTable *, int);
extern void FUN_001be964(SlotTable *, int, int, int, int);

/* Release the old reference in entry `index`, load slot (id + SLOT_ID_BASE) (mode 1 when flag is set, else 2) and store its object in the entry. */
void FUN_001bdbf8(SlotTable *table, int index, int id, int flag)
{
    int *entry;
    int mode;
    int slot_id;

    if (!(0 <= index && index < 4)) { FUN_001bd5cc(DAT_00390e3c, DAT_00391030, DAT_00390e78, 2705); for (;;) {} }
    if (!(id >= 0 && id < 15)) { FUN_001bd5cc(DAT_00390e3c, DAT_00390e8c, DAT_00390e78, 2706); for (;;) {} }
    if (table->unk778[index] != 0) {
        FUN_001bdfd8(table, index);
    }
    slot_id = id + SLOT_ID_BASE;
    if (flag != 0) {
        mode = 1;
    } else {
        mode = 2;
    }
    FUN_001be964(table, slot_id, mode, 0, 0);
    table->unk778[index] = (int)table->slot[slot_id];
}
