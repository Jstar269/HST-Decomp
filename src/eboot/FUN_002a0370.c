/* HSTMATCH module=EBOOT.BIN start=0x002a0370 end=0x002a038c symbol=FUN_002a0370 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): use the first mode item and its lock mask; exact match verified; names and types await human review. */
#include "hst/mode_list.h"

typedef struct ModeListOwner {
  char pad00[0x54];
  ModeList *list;
} ModeListOwner;

bool FUN_002a0370(ModeListOwner *self)
{
  return (self->list->items[0]->flags & MODE_ITEM_LOCKED) != 0;
}
