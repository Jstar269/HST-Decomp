/* HSTMATCH module=hstp_trans_main.prx start=0x001c15fc end=0x001c16b4 symbol=FUN_001c15fc lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_table.h"

extern char DAT_00390e3c[];
extern char DAT_00390ef4[];
extern char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, const char *, const char *, int);
extern void FUN_00063304(void *, int);

void FUN_001c15fc(SlotTable **ref, int idx)
{
  int slot_id;
  SlotTable *table = *ref;
  int ok;
  void *obj;

  if (idx - 1 < 0 || idx - 1 >= 10) {
    FUN_001bd5cc(DAT_00390e3c, DAT_00390ef4, DAT_00390e78, 2302);
    for (;;) {
    }
  }
  slot_id = idx + 39;
  ok = 0;
  if (slot_id < SLOT_COUNT) {
    if (table->slot[slot_id] != 0) {
      ok = 1;
    } else {
      ok = 0;
    }
  }
  if (ok) {
    obj = table->slot[slot_id];
    if (obj != 0) {
      FUN_00063304(obj, 1);
      *(void **)((char *)table->slot + slot_id * sizeof(void *)) = 0;
    }
  }
}
