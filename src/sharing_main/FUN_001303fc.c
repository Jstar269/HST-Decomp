/* HSTMATCH module=hstp_trans_main.prx start=0x001303fc end=0x00130404 symbol=FUN_001303fc lang=c99 */
/* Clone of src/eboot/FUN_00125228.c (hstclone.py tag x14): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

ActorChild *FUN_001303fc(ActorState *self)
{
  return self->children[2];
}
