/* HSTMATCH module=hstp_trans_main.prx start=0x001db978 end=0x001db984 symbol=FUN_001db978 lang=c99 */
/* Clone of src/eboot/FUN_001cd29c.c (hstclone.py tag u4r3s) corrected by an AI agent (Codex, gpt-6.3-astra): use FlowOwner and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/flow_state.h"

u32 FUN_001db978(FlowOwner *self)
{
  return self->state->unkf4;
}
