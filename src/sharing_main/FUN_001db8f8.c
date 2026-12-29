/* HSTMATCH module=hstp_trans_main.prx start=0x001db8f8 end=0x001db90c symbol=FUN_001db8f8 lang=c99 */
/* Clone of src/eboot/FUN_001cd190.c (hstclone.py tag u4r3s) corrected by an AI agent (Codex, gpt-6.3-astra): use FlowOwner and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/flow_state.h"

bool FUN_001db8f8(FlowOwner *self)
{
  return self->state->unk04 == 10;
}
