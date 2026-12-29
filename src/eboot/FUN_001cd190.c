/* HSTMATCH module=EBOOT.BIN start=0x001cd190 end=0x001cd1a4 symbol=FUN_001cd190 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): use FlowOwner and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/flow_state.h"

bool FUN_001cd190(FlowOwner *self)
{
  return self->state->unk04 == 10;
}
