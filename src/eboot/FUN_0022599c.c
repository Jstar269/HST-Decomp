/* HSTMATCH module=EBOOT.BIN start=0x0022599c end=0x002259a8 symbol=FUN_0022599c lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): use ModeObj and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mode_parts.h"

u32 FUN_0022599c(ModeObj *self)
{
  return (u32)self->parts->part28;
}
