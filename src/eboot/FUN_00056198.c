/* HSTMATCH module=EBOOT.BIN start=0x00056198 end=0x000561d4 symbol=FUN_00056198 lang=c99 */
/* Clone of src/sharing_main/FUN_00056dac.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): set the resource pointer and ownership flag; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

extern void FUN_000562b8();

ResourceRef *FUN_00056198(ResourceRef *self,u32 *data)
{
  FUN_000562b8(self);
  self->data = data;
  self->owned = 0;
  return self;
}
