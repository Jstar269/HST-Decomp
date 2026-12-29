/* HSTMATCH module=hstp_trans_main.prx start=0x0025e1cc end=0x0025e29c symbol=FUN_0025e1cc lang=c99 */
/* Clone of src/eboot/initialize_slots_0024df94.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: reordered nested-loop counters; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

/* Slot grid dimensions: two sides, 16 rows, 6 slots per row. */
#define SLOT_SIDES 2
#define SLOT_ROWS 0x10
#define SLOT_COLUMNS 6

/* Words after the grid that are cleared with it: two records of seven. */
#define SLOT_RECORDS 2
#define SLOT_RECORD_WORDS 7

typedef struct SlotGrid {
  char pad00[0xc0];
  u32 unkc0;              /* 0xc0 */
  u32 unkc4;              /* 0xc4 */
  u32 records[SLOT_RECORDS * SLOT_RECORD_WORDS]; /* 0xc8 */
} SlotGrid;

extern void FUN_0025e430();

/* Reset every slot of the grid (first side flagged) and clear the two trailing records. */
SlotGrid * FUN_0025e1cc(SlotGrid *self)
{
  int side;
  int row;
  int slot;
  
  side = 0;
  do {
    row = 0;
    do {
      slot = 0;
      do {
        FUN_0025e430(self,side == 0,row,slot,0xffffffff);
        slot = slot + 1;
      } while (slot < SLOT_COLUMNS);
      row = row + 1;
    } while (row < SLOT_ROWS);
    side = side + 1;
  } while (side < SLOT_SIDES);
  self->unkc0 = 0;
  self->unkc4 = 0;
  {
    int word;
    for (word = 0; word < SLOT_RECORDS * SLOT_RECORD_WORDS; word++) {
      self->records[word] = 0;
    }
  }
  return self;
}
