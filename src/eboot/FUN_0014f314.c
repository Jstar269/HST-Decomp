/* HSTMATCH module=EBOOT.BIN start=0x0014f314 end=0x0014f32c symbol=FUN_0014f314 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/list_head.h"

/* Initialise an empty list: no elements, sentinel linked to itself. */
DListHead * FUN_0014f314(DListHead *list)
{
  list->size = 0;
  list->sentinel.next = &list->sentinel;
  list->sentinel.prev = &list->sentinel;
  return list;
}
