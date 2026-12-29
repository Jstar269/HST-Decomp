/* HSTMATCH module=EBOOT.BIN start=0x001c1d74 end=0x001c1e20 symbol=FUN_001c1d74 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
/* Derived from a generated candidate (tag: a1) */
#include "hst/unit_block.h"
#include "hst/adhoc_net.h"
#include "hst/slot_block.h"

extern UnitOwner *DAT_003386c8;
extern AdhocNet *DAT_00338ac4;
extern SetupData *DAT_003415a8;
extern int FUN_000bbba4(void *, void *);

/* The setup data's string field, or 0 when there is no setup data. */
static inline char *GetField20(void)
{
    char *r = 0;
    SetupData *g = DAT_003415a8;
    if (g != 0) {
        r = g->unk20;
    }
    return r;
}

/* Find the entry whose key matches the env's lookup key (the string field when the env flag is set). */
void *FUN_001c1d74(void)
{
    int i;
    void *result;
    UnitBlock *block;
    int key;

    result = 0;
    if (DAT_003386c8 != 0 && DAT_00338ac4 != 0) {
        block = DAT_003386c8->block;
        if (DAT_00338ac4->unk178 != 0) {
            result = GetField20();
        } else {
            for (i = 0; i < UNIT_ENTRY_COUNT; i++) {
                key = FUN_000bbba4(DAT_00338ac4, &DAT_00338ac4->unk38[6]);
                if (block->entry[i].key == key) {
                    result = &block->entry[i];
                }
            }
        }
    }
    return result;
}
