/* HSTMATCH module=EBOOT.BIN start=0x001b498c end=0x001b4a70 symbol=FUN_001b498c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): index the entry table, count the users of the object in an inline function and release the slot with ReleaseSlot; exact match verified; names and types await human review. */
#include "hst/slot_table.h"

#define SHARE_LIMIT 2 /* the object is deleted only when fewer than this many entries use it */

/* Number of entries that hold `object`. */
static inline int CountObject(const int *entry, const int *end, const int &object)
{
  int count = 0;

  for (; entry != end; ++entry) {
    if (*entry == object)
      ++count;
  }
  return count;
}

extern "C" void FUN_001b498c(SlotTable **ctx, int index)
{
  SlotTable *table = *ctx;
  int *entries = table->unk768;
  int *entry = &entries[index];

  if (table->unk768[index] == 0)
    return;
  if (CountObject(table->unk768, table->unk768 + 4, *entry) < SHARE_LIMIT) {
    for (int i = 0; i < SLOT_COUNT; i++) {
      int object = (int)table->slot[i];
      if (object == *entry) {
        ReleaseSlot(table, i);
        break;
      }
    }
  }
  *entry = 0;
  table->unk798[index] = 0;
}
