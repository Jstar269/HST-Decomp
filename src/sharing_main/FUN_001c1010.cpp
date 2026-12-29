/* HSTMATCH module=hstp_trans_main.prx start=0x001c1010 end=0x001c1090 symbol=FUN_001c1010 lang=c++ */
/* Clone of src/eboot/FUN_001b2ee0.cpp (hstclone.py tag u3r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): release the slots with the inline function ReleaseSlot of slot_table.h; exact match verified; names and types await human review. */
#include "hst/slot_table.h"

/* Release the objects held in slots 0x3f, 0x3e and 0xac. */
extern "C" void FUN_001c1010(SlotTable **ref)
{
  SlotTable *table = *ref;

  if (table->slot[0x3f] != 0)
    ReleaseSlot(table, 0x3f);
  if (table->slot[0x3e] != 0)
    ReleaseSlot(table, 0x3e);
  if (table->slot[0xac] != 0)
    ReleaseSlot(table, 0xac);
}
