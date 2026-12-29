/* HSTMATCH module=EBOOT.BIN start=0x001f4b60 end=0x001f4bbc symbol=FUN_001f4b60 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5), corrected by an AI agent (Codex, gpt-6.3-astra): called the third virtual method through each populated group slot; exact match verified; names and types await human review. */
#include "hst/slot_group.h"

extern "C" unsigned int DAT_00338714;

extern "C" void FUN_001f4b60(SlotGroup *group)
{
  int i = 0;
  do {
    GroupSlot *slot = group->slot[i];
    if (slot != 0)
      slot->m2(DAT_00338714);
    ++i;
  } while (i < SLOT_GROUP_COUNT);
}
