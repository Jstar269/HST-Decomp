/* HSTMATCH module=EBOOT.BIN start=0x0004a1f4 end=0x0004a250 symbol=FUN_0004a1f4 lang=c99 */
/* Clone of src/sharing_main/FUN_0004a1c4_0004a1c4.c (hstclone.py tag u1r2e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): release the handle or its backing buffer; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag sh2/v16) corrected by an AI agent; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

extern u8 DAT_00311170;
extern void FUN_000009e4();
extern void FUN_0004fe04();

void FUN_0004a1f4(StateBuffer *self)
{
  if (self->handle >= 0) {
    FUN_0004fe04(&DAT_00311170,self->handle);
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
