/* HSTMATCH module=EBOOT.BIN start=0x001cd594 end=0x001cd5a0 symbol=FUN_001cd594 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): read the name owner info word; exact match verified; names and types await human review. */
#include "hst/name_box_owner.h"

#include "hst/types.h"

u32 FUN_001cd594(NameBoxOwner *self)
{
  return self->info->unk3c;
}
