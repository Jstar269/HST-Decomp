/* HSTMATCH module=EBOOT.BIN start=0x00055480 end=0x0005548c symbol=FUN_00055480 lang=c99 */
/* Clone of src/sharing_main/FUN_00055fd0.c (hstclone.py tag u1ae): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read the owned resource word; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

u32 FUN_00055480(StateResourceOwner *self)
{
  return self->resource->unk0c;
}
