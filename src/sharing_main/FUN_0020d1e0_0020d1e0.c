/* HSTMATCH module=hstp_trans_main.prx start=0x0020d1e0 end=0x0020d294 symbol=FUN_0020d1e0 lang=c99 */
/* Clone of src/eboot/FUN_001fea10_001fea10.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: the range checks and the lookup go through the typed row array; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct ResRow {
  u8 **items;     /* 0x00 */
  int count;      /* 0x04 */
  int unk8;       /* 0x08 */
} ResRow;

typedef struct ResHeader {
  char pad0[8];
  int row_count;  /* 0x08 */
} ResHeader;

typedef struct ResEntry {
  char pad0[4];
  int ready;          /* 0x04 */
  ResHeader *header;  /* 0x08 */
  ResRow *rows;       /* 0x0c */
} ResEntry;

extern u8 DAT_002d10cc;
extern u8 DAT_002d10d0;
extern u8 DAT_002d10d4;
extern u8 * FUN_001991d4();

/* Looks up item [col] of row [row] in resource entry [kind]; a placeholder is returned when
   the entry is not ready or an index is out of range. */
u8 * FUN_0020d1e0(u32 kind,int row,int col)
{
  ResEntry *entry;
  u8 *result;
  
  entry = (ResEntry *)(FUN_001991d4(kind));
  if (entry->ready == 0) {
    result = &DAT_002d10d4;
  }
  else if ((row < 0) || (row >= entry->header->row_count)) {
    result = &DAT_002d10d0;
  }
  else if ((col < 0) || (col >= entry->rows[row].count)) {
    result = &DAT_002d10cc;
  }
  else {
    result = entry->rows[row].items[col];
  }
  return result;
}
