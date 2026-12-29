/* HSTMATCH module=hstp_trans_main.prx start=0x001cc9c8 end=0x001cca9c symbol=FUN_001cc9c8 lang=c99 */
/* Clone of src/eboot/helper_001bec74.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: used a direct signed-byte guard and the retail nested likely-branch ordering; readability pass; exact match verified; names and types await human review. */
#include "hst/flag_tables.h"

extern u32 DAT_003e1e48;
extern MgrEntry *FUN_000dca74();
extern u32 FUN_001c972c();
extern void FUN_001cd708();

/* Clear the mark byte of each of the 640 kind-1 entries; mark entries that exist (all when `all` is set, state 1, or accepted by FUN_001c972c). */
void FUN_001cc9c8(FlagTables *self,int all)
{
  MgrEntry *entry;
  int i;
  
  i = 0;
  do {
    entry = FUN_000dca74(DAT_003e1e48,1,i);
    self->marks1[i] = 0;
    if (entry != 0 && entry->state >= 0) {
      if (all != 0) {
        FUN_001cd708(self,i,5);
      }
      else if (entry->state == 1) {
        FUN_001cd708(self,i,5);
      }
      else {
        if (FUN_001c972c(self,1,i) != 0) {
          FUN_001cd708(self,i,5);
        }
      }
    }
    i = i + 1;
  } while (i < MARK_COUNT);
}
