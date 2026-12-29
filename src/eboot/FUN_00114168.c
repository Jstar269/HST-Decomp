/* HSTMATCH module=EBOOT.BIN start=0x00114168 end=0x00114178 symbol=FUN_00114168 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag probe2); corrected by an AI agent (Codex, gpt-6.3-astra): set the state target flag; exact match verified; names and types await human review. */
#include "hst/state_host.h"

#include "hst/types.h"

extern void FUN_00114190();

void FUN_00114168(StateHost *self)
{
  self->target->unk90a = 1;
  FUN_00114190();
}
