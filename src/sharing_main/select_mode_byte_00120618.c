/* HSTMATCH module=hstp_trans_main.prx start=0x00120618 end=0x00120668 symbol=FUN_00120618 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh128a) corrected by an AI agent (Codex, gpt-6.3-astra): select the byte from the state or its source; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

u8 FUN_00120618(StateSelection *self)
{
  switch (self->mode) {
    case 1:
      return self->source->unk6c;
    case 2:
    case 5:
      return self->unk7c;
    case 6:
      return self->unk84;
    default:
      return 0;
  }
}
