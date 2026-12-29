/* HSTMATCH module=EBOOT.BIN start=0x001f94ac end=0x001f94b8 symbol=FUN_001f94ac lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/slot_panel.h"

extern void FUN_001e7c64(void *page, int on);

void FUN_001f94ac(SlotPanel *self)
{
  FUN_001e7c64(self->unk510, 1);
}
