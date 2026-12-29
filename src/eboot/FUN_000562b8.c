/* HSTMATCH module=EBOOT.BIN start=0x000562b8 end=0x000562d8 symbol=FUN_000562b8 lang=c99 */
/* Clone of src/sharing_main/FUN_00056ecc.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): reset the shared resource fields using their native widths; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

void FUN_000562b8(ResourceRef *self)
{
  self->data = 0;
  self->unk04 = 0;
  self->owned = 0;
  self->unk09 = 0;
  self->unk0a = -1;
  self->unk0c = -1;
}
