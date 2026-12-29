/* HSTMATCH module=hstp_trans_main.prx start=0x001c8c6c end=0x001c8c88 symbol=FUN_001c8c6c lang=c99 */
/* Clone of src/eboot/FUN_001baf24.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): index the array of object references; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x75];
  u8 unk75;
} Item;

typedef struct {
  char pad00[4];
  Item ***items;
} ItemList;

u8 FUN_001c8c6c(ItemList *list, int index)
{
  return (*list->items[index])->unk75;
}
