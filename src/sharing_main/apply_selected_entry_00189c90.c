/* HSTMATCH module=hstp_trans_main.prx start=0x00189c90 end=0x00189e1c symbol=FUN_00189c90 lang=c99 */
/* Clone of src/eboot/apply_selected_entry_0017d59c.c (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the manager and its value tables are the types of slot_mgr.h; real prototypes, and each value is tested in place; exact match verified; names and types await human review. */
#include "hst/slot_mgr.h"

extern void FUN_000962f4(void *sub, int part);
extern void FUN_00188a90(SlotMgr *self, int force);
extern void FUN_00188dc8(SlotMgr *self, int force);
extern void FUN_0020c8c4(int on);
extern int FUN_0020ca14(ValueEntry *table, unsigned char *fromTable, int id, unsigned char key, const int *vals, int on, unsigned char last);
extern int FUN_0020cd54(ValueEntry *table, int id, unsigned char key, const int *vals, int on);
extern void FUN_0020cf88(ValueEntry *table);


/* Puts a set of values into the first table and into the working table, and shows the result or the plain slot. */
void FUN_00189c90(SlotMgr *self, int *vals, unsigned char key, int on, int slot, unsigned char last)
{
  int found;
  unsigned char fromTable;

  fromTable = 0;
  found = FUN_0020ca14(self->table, &fromTable, slot, key, vals, on, last);
  if (found != VALUE_UNSET) {
    vals = fromTable != 0 ? self->table[found].vals.v : vals;
    FUN_0020cd54(self->table1a0, slot, key, vals, on);
    FUN_0020cf88(self->table1a0);
    if (on == 0) {
      self->unk19c = 0;
      self->unk2e0 = 0;
      FUN_0020c8c4(0);
      FUN_00188dc8(self, 1);
      FUN_00188a90(self, 1);
    }
    else {
      self->unk19c = 3;
      self->unk2e0 = 3;
      if (vals[5] != VALUE_UNSET)
        FUN_000962f4(self->entries[slot]->sub, 5);
      if (vals[3] != VALUE_UNSET)
        FUN_000962f4(self->entries[slot]->sub, 3);
      if (vals[4] != VALUE_UNSET)
        FUN_000962f4(self->entries[slot]->sub, 4);
    }
  }
}
