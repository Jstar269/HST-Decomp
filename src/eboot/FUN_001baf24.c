/* HSTMATCH module=EBOOT.BIN start=0x001baf24 end=0x001baf40 symbol=FUN_001baf24 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): index the array of object references; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x75];
  u8 unk75;
} Item;

typedef struct {
  char pad00[4];
  Item ***items;
} ItemList;

u8 FUN_001baf24(ItemList *list, int index)
{
  return (*list->items[index])->unk75;
}
