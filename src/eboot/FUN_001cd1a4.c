/* HSTMATCH module=EBOOT.BIN start=0x001cd1a4 end=0x001cd1b8 symbol=FUN_001cd1a4 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): test the state in the name panel, and by an AI agent (Claude Code, claude-opus-5-6): read the state through the panel type; exact match verified; names and types await human review. */
#include "hst/name_box_owner.h"

#include "hst/types.h"

bool FUN_001cd1a4(NameBoxOwner *self)
{
  return self->panel->state == 6;
}
