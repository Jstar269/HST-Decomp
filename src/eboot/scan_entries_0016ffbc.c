/* HSTMATCH module=EBOOT.BIN start=0x0016ffbc end=0x00170068 symbol=FUN_0016ffbc lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): scanned the list with a guarded loop and checked the signed item byte; exact match verified; names and types await human review. */
#include "hst/char_model.h"
#include "hst/table_page.h"

extern void *DAT_00338b08;
extern ItemEntry *FUN_000d8c24(void *, int, int);

#pragma opt_strength_reduction off

/* Returns 1 when any record in the list maps to a live object whose byte-table cell equals the flagged value. */
u32 FUN_0016ffbc(TablePage *self)
{
  ItemEntry *obj;
  u32 count;
  u32 index;
  int *record;

  index = 0;
  if (self->listC.count != 0) {
    do {
      void *context = DAT_00338b08;
      int **entries = self->listC.items;
      record = entries[index];
      obj = FUN_000d8c24(context,3,*record);
      if (obj != 0) {
        if (obj->unk60 >= 0) {
          if (self->tables[2][*record] == TABLE_CELL_FLAGGED) {
            return 1;
          }
        }
      }
      count = self->listC.count;
      index = index + 1;
    } while (index < count);
  }
  return 0;
}
