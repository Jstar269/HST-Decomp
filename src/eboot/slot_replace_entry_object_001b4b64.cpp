/* HSTMATCH module=EBOOT.BIN start=0x001b4b64 end=0x001b4c84 symbol=FUN_001b4b64 lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/free_slot_001b4b64.c, restructured after the exact twin src/eboot/dup_release_001b4c84.cpp; corrected by an AI agent (Claude Code, claude-opus-5-6): index the entry table and release the slot with ReleaseSlot; exact match verified; names and types await human review. */
#include "hst/slot_table.h"

#define SHARE_LIMIT 2    /* a slot object is deleted only when fewer than this many entries use it */
#define FIRST_LOAD_SLOT 0x15b /* slot number of the first loadable object */

extern "C" void FUN_001b0ef8(SlotTable *table, int slot, int mode, int a, int b);

/* Number of entries in [first, last) that hold `object`. */
static inline int CountObject(const int *first, const int *last, const int &object)
{
    int count = 0;

    for (; first != last; ++first) {
        if (*first == object) {
            ++count;
        }
    }
    return count;
}

/* Empties one entry of the second four-entry table, deleting its object if no other entry uses it. */
static inline void ReleaseEntry(SlotTable *table, int index)
{
    int *entries = table->unk778;
    int *entry = &entries[index];

    if (table->unk778[index] == 0) {
        return;
    }
    if (CountObject(table->unk778, table->unk778 + 4, *entry) < SHARE_LIMIT) {
        for (int i = 0; i < SLOT_COUNT; i++) {
            int object = (int)table->slot[i];
            if (object == *entry) {
                ReleaseSlot(table, i);
                break;
            }
        }
    }
    *entry = 0;
}

/* Puts object `id` into entry `index`, releasing what the entry held before. */
extern "C" void FUN_001b4b64(SlotTable **context, int index, int id, int once)
{
    SlotTable *table = *context;
    int *entries = table->unk778;
    int *entry = &entries[index];

    if (table->unk778[index] != 0) {
        ReleaseEntry(table, index);
    }
    int slot = id + FIRST_LOAD_SLOT;
    FUN_001b0ef8(table, slot, once != 0 ? 1 : 2, 0, 0);
    *entry = (int)table->slot[slot];
}
