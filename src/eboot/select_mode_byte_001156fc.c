/* HSTMATCH module=EBOOT.BIN start=0x001156fc end=0x0011574c symbol=FUN_001156fc lang=c99 */
/* Clone of src/sharing_main/select_mode_byte_00120618.c (hstclone.py tag u4r2e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): select the byte from the state or its source; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag sh128a) corrected by an AI agent; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

u8 FUN_001156fc(StateSelection *self)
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
