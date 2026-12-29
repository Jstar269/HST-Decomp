/* HSTMATCH module=hstp_trans_main.prx start=0x001bd3ac end=0x001bd448 symbol=FUN_001bd3ac lang=c99 */
/* Clone of src/eboot/FUN_001afcd4.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s256a) corrected by an AI agent: the do-while rewritten as a for loop with an inclusive bound (i <= 0x179); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_table.h"

extern u8 DAT_0038d214;
extern u8 DAT_0038d21c;
extern u8 DAT_0038d224;
extern u8 DAT_0038d238;
extern void FUN_001bde64(SlotTable *, int);
extern void FUN_001be2d4(SlotTable *, u8 *, int);

/* Slot ids released together (inclusive range). */
enum { SLOT_RANGE_FIRST = 0x16a, SLOT_RANGE_LAST = 0x179 };

void FUN_001bd3ac(SlotTable *self)
{
  int slot;
  
  for (slot = SLOT_RANGE_FIRST; slot <= SLOT_RANGE_LAST; slot++) {
    FUN_001bde64(self,slot);
  }
  self->unk788 = 0;
  FUN_001be2d4(self,&DAT_0038d238,4);
  FUN_001be2d4(self,&DAT_0038d224,5);
  FUN_001be2d4(self,&DAT_0038d21c,2);
  FUN_001be2d4(self,&DAT_0038d214,2);
}
