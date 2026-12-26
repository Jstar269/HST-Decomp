/* HSTMATCH module=hstp_trans_main.prx start=0x001c170c end=0x001c17bc symbol=FUN_001c170c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_table.h"

extern char DAT_00390e3c[];
extern char DAT_00390e68[];
extern char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, const char *, const char *, int);
extern void FUN_00063304(void *, int);

void FUN_001c170c(SlotTable **ref, int idx)
{
  SlotTable *table = *ref;
  int ok;
  void *obj;

  if (idx >= 50) {
    FUN_001bd5cc(DAT_00390e3c, DAT_00390e68, DAT_00390e78, 2216);
    for (;;) {
    }
  }
  ok = 0;
  if (idx < SLOT_COUNT) {
    if (table->slot[idx] != 0) {
      ok = 1;
    } else {
      ok = 0;
    }
  }
  if (ok) {
    obj = table->slot[idx];
    if (obj != 0) {
      FUN_00063304(obj, 1);
      *(void **)((char *)table->slot + idx * sizeof(void *)) = 0;
    }
  }
}
