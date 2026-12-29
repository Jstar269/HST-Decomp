/* HSTMATCH module=hstp_trans_main.prx start=0x001cff88 end=0x001d0034 symbol=FUN_001cff88 lang=c99 */
/* Clone of src/eboot/get_indexed_entry_20_001c1d74.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
/* Derived from a generated candidate (tag: a1) */
#include "hst/unit_block.h"
#include "hst/adhoc_net.h"
#include "hst/slot_block.h"

extern UnitOwner *DAT_003e1a08;
extern AdhocNet *DAT_003e1e04;
extern SetupData *DAT_003ea8e8;
extern int FUN_000bf018(void *, void *);

/* The setup data's string field, or 0 when there is no setup data. */
static inline char *GetField20(void)
{
    char *r = 0;
    SetupData *g = DAT_003ea8e8;
    if (g != 0) {
        r = g->unk20;
    }
    return r;
}

/* Find the entry whose key matches the env's lookup key (the string field when the env flag is set). */
void *FUN_001cff88(void)
{
    int i;
    void *result;
    UnitBlock *block;
    int key;

    result = 0;
    if (DAT_003e1a08 != 0 && DAT_003e1e04 != 0) {
        block = DAT_003e1a08->block;
        if (DAT_003e1e04->unk178 != 0) {
            result = GetField20();
        } else {
            for (i = 0; i < UNIT_ENTRY_COUNT; i++) {
                key = FUN_000bf018(DAT_003e1e04, &DAT_003e1e04->unk38[6]);
                if (block->entry[i].key == key) {
                    result = &block->entry[i];
                }
            }
        }
    }
    return result;
}
