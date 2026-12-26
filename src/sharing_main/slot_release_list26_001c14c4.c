/* HSTMATCH module=hstp_trans_main.prx start=0x001c14c4 end=0x001c1598 symbol=FUN_001c14c4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_table.h"

extern int DAT_0038d2bc[];
extern char DAT_00390e3c[];
extern char DAT_003910a8[];
extern char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, const char *, const char *, int);
extern void FUN_00063304(void *, int);

void FUN_001c14c4(SlotTable **ref)
{
  int slot_id;
  SlotTable *table = *ref;
  int i = 0;
  const int *ids = DAT_0038d2bc;
  void **entry;
  void *obj;
  int valid;

  do {
    slot_id = *ids;
    if (slot_id < 0 || slot_id >= SLOT_COUNT) {
      FUN_001bd5cc(DAT_00390e3c, DAT_003910a8, DAT_00390e78, 2860);
      for (;;) {
      }
    }
    valid = slot_id < SLOT_COUNT;
    if (valid) {
      valid = table->slot[slot_id] != 0;
    }
    if (valid) {
      entry = &table->slot[slot_id];
      obj = *entry;
      if (obj != 0) {
        FUN_00063304(obj, 1);
        *entry = 0;
      }
    }
    i = i + 1;
    ids = ids + 1;
  } while (i < 26);
}
