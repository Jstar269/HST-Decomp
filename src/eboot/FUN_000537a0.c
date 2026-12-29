/* HSTMATCH module=EBOOT.BIN start=0x000537a0 end=0x000537bc symbol=FUN_000537a0 lang=c99 */
/* Clone of src/sharing_main/FUN_00054260.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): clear the five state words and trailing flag; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

void FUN_000537a0(StateBlock *self)
{
  self->unk00 = 0;
  self->unk04 = 0;
  self->unk08 = 0;
  self->unk0c = 0;
  self->unk10 = 0;
  self->unk14 = 0;
}
