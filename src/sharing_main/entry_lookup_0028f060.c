/* HSTMATCH module=hstp_trans_main.prx start=0x0028f060 end=0x0028f0a8 symbol=FUN_0028f060 lang=c99 */
/* Clone of src/eboot/entry_lookup_0027dc90.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/entry_pool.h"

extern PoolEntry *DAT_003f3b14;

/* Find the pool entry whose key matches; store its index in *out_index when given, return 0 if none. */
PoolEntry *FUN_0028f060(int key,int *out_index)
{
  PoolEntry *result;
  PoolEntry *base;
  int i;
  PoolEntry *entry;

  result = 0;
  base = DAT_003f3b14;
  entry = base;
  for (i = 0; i < ENTRY_POOL_SLOTS; i++) {
    if (key == entry->key) {
      result = base + i;
      if (out_index != 0) {
        *out_index = i;
      }
      break;
    }
    entry = entry + 1;
  }
  return result;
}
// near miss from lane od3 (unreviewed)
