/* HSTMATCH module=EBOOT.BIN start=0x00225c34 end=0x00225c40 symbol=FUN_00225c34 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): use ModeObj and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mode_parts.h"

extern void FUN_0021b5d8();

void FUN_00225c34(ModeObj *self)
{
  FUN_0021b5d8(self->parts->part08);
}
