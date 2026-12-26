/* HSTMATCH module=hstp_trans_main.prx start=0x001cd8fc end=0x001cdb3c symbol=FUN_001cd8fc lang=c99 data=0x00391c5c */
/* Reconstruction by an AI agent: port of item_flag_set_001bfa44.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00391910[];
extern const char DAT_00391c24[];
extern const char DAT_00391964[];
extern void FUN_001c9440(const char *, ...);
#include "hst/types.h"
#include "hst/item_table.h"

extern u8 DAT_00391c44;
extern u8 DAT_00391c4c;
extern u8 DAT_00391c54;
extern int DAT_003eaa8c;
extern int FUN_0000d644(const char *);
extern int FUN_00014d64(const char *, void *);
extern int FUN_00065fa4(int);
extern const char *FUN_000661a8(int, int, int);

/* Write `value` into the flag arrays for every item of entry `entry`, picking the array by the item's type name. */
void FUN_001cd8fc(ItemTable *table, int entry, int value)
{
  const char *item;
  int list;
  int i;
  int id;
  unsigned char *p;

  list = DAT_003eaa8c;
  if (list == 0)
    return;
  if (entry < 0)
    return;
  if (!(entry < FUN_00065fa4(list)))
    return;
  for (i = 0; i < 4; i++) {
    item = FUN_000661a8(list, entry + 1, i + 1);
    if (item != 0) {
      if (FUN_00014d64(item, &DAT_00391c44)) {
        id = FUN_0000d644(item + 5);
        if (id >= 0 && id < ITEM_FLAG_COUNT)
          p = &table->flag_a[id];
        else
          p = 0;
        if (p != 0) {
          if (!(value >= 0 && value < 7)) { FUN_001c9440(DAT_00391910, DAT_00391c24, DAT_00391964, 1955); for (;;) {} }
          *p = value;
        }
      } else if (FUN_00014d64(item, &DAT_00391c4c)) {
        id = FUN_0000d644(item + 5);
        if (id >= 0 && id < ITEM_FLAG_COUNT)
          p = &table->flag_b[id];
        else
          p = 0;
        if (p != 0) {
          if (!(value >= 0 && value < 7)) { FUN_001c9440(DAT_00391910, DAT_00391c24, DAT_00391964, 1980); for (;;) {} }
          *p = value;
        }
      } else if (FUN_00014d64(item, &DAT_00391c54)) {
        id = FUN_0000d644(item + 5);
        if (id >= 0 && id < ITEM_FLAG_COUNT)
          p = &table->flag_c[id];
        else
          p = 0;
        if (p != 0) {
          if (!(value >= 0 && value < 7)) { FUN_001c9440(DAT_00391910, DAT_00391c24, DAT_00391964, 2005); for (;;) {} }
          *p = value;
        }
      }
    } else {
      FUN_001c9440("ItemIsNull\n");
    }
  }
}
