/* HSTMATCH module=hstp_trans_main.prx start=0x001be2d4 end=0x001be3c4 symbol=FUN_001be2d4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_table.h"

extern char DAT_00390e3c[];
extern char DAT_003910a8[];
extern char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, const char *, const char *, int);
extern void FUN_00063304(void *, int);

void FUN_001be2d4(SlotTable *table, int *list, int n)
{
  int i;
  int idx;
  void *obj;
  int ok;

  for (i = 0; i < n; i++) {
    idx = list[i];
    if (idx < 0 || idx >= SLOT_COUNT) {
      FUN_001bd5cc(DAT_00390e3c, DAT_003910a8, DAT_00390e78, 2860);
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
}
