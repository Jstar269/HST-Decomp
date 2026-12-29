/* HSTMATCH module=hstp_trans_main.prx start=0x00054260 end=0x0005427c symbol=FUN_00054260 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): clear the five state words and trailing flag; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

void FUN_00054260(StateBlock *self)
{
  self->unk00 = 0;
  self->unk04 = 0;
  self->unk08 = 0;
  self->unk0c = 0;
  self->unk10 = 0;
  self->unk14 = 0;
}
