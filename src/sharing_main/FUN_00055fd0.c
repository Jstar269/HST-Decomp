/* HSTMATCH module=hstp_trans_main.prx start=0x00055fd0 end=0x00055fdc symbol=FUN_00055fd0 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag u1gs); corrected by an AI agent (Codex, gpt-6.3-astra): read the owned resource word; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

u32 FUN_00055fd0(StateResourceOwner *self)
{
  return self->resource->unk0c;
}
