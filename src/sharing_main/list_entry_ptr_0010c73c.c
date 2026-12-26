/* HSTMATCH module=hstp_trans_main.prx start=0x0010c73c end=0x0010c7ec symbol=FUN_0010c73c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u8 DAT_003e3a1c;
extern char DAT_002d140c[];
extern char DAT_002d13d4[];
extern char DAT_002d13c8[];
extern void FUN_0010532c(const char *, const char *, const char *, int);

struct SpriteEntryList {
  int count;
  int pad;
  char *data;
};

struct SpriteEntryOwner {
  char pad[0x54];
  struct SpriteEntryList *list;
  char pad2;
  char name[1];
};

char *FUN_0010c73c(struct SpriteEntryOwner *self, int idx)
{
  struct SpriteEntryList *list = self->list;
  int count;
  if (list == 0) return self->name;
  count = list->count;
  if (idx >= 0 && count >= 2 && idx + 1 < count) {
    if (DAT_003e3a1c == 0 || list->data == 0 || idx + 1 <= 0 || idx + 1 >= count) {
      FUN_0010532c(DAT_002d140c, DAT_002d13d4, DAT_002d13c8, 51);
      for (;;) {
      }
    }
    return list->data + idx * 0x80;
  }
  return self->name;
}
