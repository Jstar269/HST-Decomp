/* HSTMATCH module=hstp_trans_main.prx start=0x0010c8c0 end=0x0010c984 symbol=FUN_0010c8c0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/sprite_rows.h"

extern char DAT_002d1460[];
extern char DAT_002d1444[];
extern char DAT_002d1438[];
extern void FUN_0010532c(const char *, const char *, const char *, int);

static inline SpriteRow *get_row(SpriteRowList *list, int idx)
{
  int off;
  if (idx + 1 <= 0 || idx + 1 >= list->count) {
    FUN_0010532c(DAT_002d1460, DAT_002d1444, DAT_002d1438, 57);
    for (;;) {
    }
  }
  off = idx * 8;
  return (SpriteRow *)(off + (int)list->rows);
}

unsigned short FUN_0010c8c0(SpriteRowOwner *self, int idx)
{
  SpriteRowList *list = self->list;
  if (list != 0 && list->count >= 2) {
    int hi = get_row(list, idx)->d;
    int lo = get_row(list, idx)->b;
    return (unsigned short)(hi - lo + 1);
  }
  return self->f8;
}
