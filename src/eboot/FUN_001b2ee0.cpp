/* HSTMATCH module=EBOOT.BIN start=0x001b2ee0 end=0x001b2f60 symbol=FUN_001b2ee0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): release the slots with the inline function ReleaseSlot of slot_table.h; exact match verified; names and types await human review. */
#include "hst/slot_table.h"

/* Release the objects held in slots 0x3f, 0x3e and 0xac. */
extern "C" void FUN_001b2ee0(SlotTable **ref)
{
  SlotTable *table = *ref;

  if (table->slot[0x3f] != 0)
    ReleaseSlot(table, 0x3f);
  if (table->slot[0x3e] != 0)
    ReleaseSlot(table, 0x3e);
  if (table->slot[0xac] != 0)
    ReleaseSlot(table, 0xac);
}
