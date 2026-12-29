/* HSTMATCH module=EBOOT.BIN start=0x001cd284 end=0x001cd290 symbol=FUN_001cd284 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): use the name panel flag; exact match verified; names and types await human review. */
#include "hst/name_box_owner.h"

#include "hst/types.h"

u8 FUN_001cd284(NameBoxOwner *self)
{
  return self->panel->unk90;
}
