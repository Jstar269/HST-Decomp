/* HSTMATCH module=EBOOT.BIN start=0x001fb4ec end=0x001fb4fc symbol=FUN_001fb4ec lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_panel.h"

bool FUN_001fb4ec(SlotPanel *self)
{
  return self->handle == -1;
}
