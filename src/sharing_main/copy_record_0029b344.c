/* HSTMATCH module=hstp_trans_main.prx start=0x0029b344 end=0x0029b3d8 symbol=FUN_0029b344 lang=c99 */
/* Clone of src/eboot/copy_record_00289ba8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent: typed the copied record fields as floats; readability pass; exact match verified; names and types await human review. */
#include "hst/vec.h"

/* Record pool: the number of records in use and the start of the record array. */
typedef struct RecPool {
  int unk00;          /* 0x00 */
  int count;          /* 0x04 records in use */
  Float4 *base;       /* 0x08 */
} RecPool;

/* Insert cursor: the slot to write and the pool it belongs to. */
typedef struct RecCursor {
  Float4 *slot;       /* 0x00 */
  RecPool *pool;      /* 0x04 */
} RecCursor;

/* Store `src` at the cursor's slot; a slot past the records in use also grows the pool's count. Returns the slot. */
int FUN_0029b344(RecCursor *cursor,Float4 *src)
{
  int diff;
  Float4 *slot;
  
  slot = cursor->slot;
  diff = (int)slot - (int)cursor->pool->base;
  if (diff / 16 < cursor->pool->count) {
    slot->x = src->x;
    slot->y = src->y;
    slot->z = src->z;
    slot->w = src->w;
  }
  else {
    if (slot != (Float4 *)0x0) {
      slot->x = src->x;
      slot->y = src->y;
      slot->z = src->z;
      slot->w = src->w;
    }
    cursor->pool->count = cursor->pool->count + 1;
  }
  return (int)cursor->slot;
}
