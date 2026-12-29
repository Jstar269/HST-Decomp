/* HSTMATCH module=EBOOT.BIN start=0x0017d59c end=0x0017d728 symbol=FUN_0017d59c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent: flag local is unsigned char (lbu) and the conditional param_2 reassignment is a ternary; the value record is read as a typed table entry; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): the manager and its value tables are the types of slot_mgr.h; real prototypes, and each value is tested in place; exact match verified; names and types await human review. */
#include "hst/slot_mgr.h"

extern void FUN_000943d0(void *sub, int part);
extern void FUN_0017c39c(SlotMgr *self, int force);
extern void FUN_0017c6d4(SlotMgr *self, int force);
extern void FUN_001fe0f4(int on);
extern int FUN_001fe244(ValueEntry *table, unsigned char *fromTable, int id, unsigned char key, const int *vals, int on, unsigned char last);
extern int FUN_001fe584(ValueEntry *table, int id, unsigned char key, const int *vals, int on);
extern void FUN_001fe7b8(ValueEntry *table);


/* Puts a set of values into the first table and into the working table, and shows the result or the plain slot. */
void FUN_0017d59c(SlotMgr *self, int *vals, unsigned char key, int on, int slot, unsigned char last)
{
  int found;
  unsigned char fromTable;

  fromTable = 0;
  found = FUN_001fe244(self->table, &fromTable, slot, key, vals, on, last);
  if (found != VALUE_UNSET) {
    vals = fromTable != 0 ? self->table[found].vals.v : vals;
    FUN_001fe584(self->table1a0, slot, key, vals, on);
    FUN_001fe7b8(self->table1a0);
    if (on == 0) {
      self->unk19c = 0;
      self->unk2e0 = 0;
      FUN_001fe0f4(0);
      FUN_0017c6d4(self, 1);
      FUN_0017c39c(self, 1);
    }
    else {
      self->unk19c = 3;
      self->unk2e0 = 3;
      if (vals[5] != VALUE_UNSET)
        FUN_000943d0(self->entries[slot]->sub, 5);
      if (vals[3] != VALUE_UNSET)
        FUN_000943d0(self->entries[slot]->sub, 3);
      if (vals[4] != VALUE_UNSET)
        FUN_000943d0(self->entries[slot]->sub, 4);
    }
  }
}
