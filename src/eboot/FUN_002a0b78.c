/* HSTMATCH module=EBOOT.BIN start=0x002a0b78 end=0x002a0b84 symbol=FUN_002a0b78 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): read the nested value; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#include "hst/types.h"

u32 FUN_002a0b78(ScreenValueOwner *self)
{
  return self->value->unk08;
}
