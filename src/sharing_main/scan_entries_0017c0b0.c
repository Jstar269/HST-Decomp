/* HSTMATCH module=hstp_trans_main.prx start=0x0017c0b0 end=0x0017c15c symbol=FUN_0017c0b0 lang=c99 */
/* Clone of src/eboot/scan_entries_0016fe64.c (hstclone.py tag km3) corrected by an AI agent (Codex, gpt-6.3-astra): scan TablePage.listA with a counted do loop; exact match verified; names and types await human review. */
#include "hst/table_page.h"

typedef struct Element {
  char pad00[0x60];
  signed char flag;
} Element;

extern void *DAT_003e1e48;
extern Element *FUN_000dca74(void *, int, int);

#pragma opt_strength_reduction off

u32 FUN_0017c0b0(TablePage *page)
{
  Element *element;
  u32 count;
  u32 i;
  int *id;

  i = 0;
  if (page->listA.count != 0) {
    do {
      void *context = DAT_003e1e48;
      int **entries = page->listA.items;
      id = entries[i];
      element = FUN_000dca74(context, 1, *id);
      if (element != 0 && element->flag >= 0) {
        if (page->tables[0][*id] == TABLE_CELL_FLAGGED) {
          return 1;
        }
      }
      count = page->listA.count;
      i++;
    } while (i < count);
  }
  return 0;
}
