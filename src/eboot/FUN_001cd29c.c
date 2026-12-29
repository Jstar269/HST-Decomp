/* HSTMATCH module=EBOOT.BIN start=0x001cd29c end=0x001cd2a8 symbol=FUN_001cd29c lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): use FlowOwner and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/flow_state.h"

u32 FUN_001cd29c(FlowOwner *self)
{
  return self->state->unkf4;
}
