/* HSTMATCH module=EBOOT.BIN start=0x00115088 end=0x00115094 symbol=FUN_00115088 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent (Codex, gpt-6.3-astra): use StateHost and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/state_host.h"

extern void FUN_00114190();

void FUN_00115088(StateHost *self)
{
  self->target->unk90a = 0;
  FUN_00114190();
}
