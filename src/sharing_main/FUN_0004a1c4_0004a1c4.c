/* HSTMATCH module=hstp_trans_main.prx start=0x0004a1c4 end=0x0004a220 symbol=FUN_0004a1c4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2/v16) corrected by an AI agent (Codex, gpt-6.3-astra): release the handle or its backing buffer; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

extern u8 DAT_003ba4b0;
extern void FUN_000009e4();
extern void FUN_000506b8();

void FUN_0004a1c4(StateBuffer *self)
{
  if (self->handle >= 0) {
    FUN_000506b8(&DAT_003ba4b0,self->handle);
    self->handle = -1;
    self->data = 0;
  }
  else {
    if (self->data != 0) {
      FUN_000009e4(self->data);
      self->data = 0;
    }
  }
}
