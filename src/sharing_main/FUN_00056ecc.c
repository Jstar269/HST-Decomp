/* HSTMATCH module=hstp_trans_main.prx start=0x00056ecc end=0x00056eec symbol=FUN_00056ecc lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): reset the shared resource fields using their native widths; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

void FUN_00056ecc(ResourceRef *self)
{
  self->data = 0;
  self->unk04 = 0;
  self->owned = 0;
  self->unk09 = 0;
  self->unk0a = -1;
  self->unk0c = -1;
}
