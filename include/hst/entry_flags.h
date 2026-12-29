/* Bit masks of the per-index flag bytes kept in the global system block. */
#ifndef HST_ENTRY_FLAGS_H
#define HST_ENTRY_FLAGS_H

enum EntryFlagMask {
  ENTRY_FLAG_A = 1,
  ENTRY_FLAG_B = 2,
  ENTRY_FLAG_C = 4
};

typedef struct EntryFlagTable {
  char pad00[0xc100];
  unsigned char flags[256];
} EntryFlagTable;

#endif
