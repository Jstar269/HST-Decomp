/* HSTMATCH module=hstp_trans_main.prx start=0x00203128 end=0x00203184 symbol=FUN_00203128 lang=c++ */
/* Clone of src/eboot/FUN_001f4b60_001f4b60.cpp (hstclone.py tag u5cr1s), from Ghidra pseudocode (hstgen.py tag a5), corrected by an AI agent (Codex, gpt-6.3-astra): called the third virtual method through each populated group slot; exact match verified; names and types await human review. */
#include "hst/slot_group.h"

extern "C" unsigned int DAT_003e1a54;

extern "C" void FUN_00203128(SlotGroup *group)
{
  int i = 0;
  do {
    GroupSlot *slot = group->slot[i];
    if (slot != 0)
      slot->m2(DAT_003e1a54);
    ++i;
  } while (i < SLOT_GROUP_COUNT);
}
