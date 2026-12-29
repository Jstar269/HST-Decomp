/* HSTMATCH module=EBOOT.BIN start=0x00095058 end=0x000950e0 symbol=FUN_00095058 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): returned the frame and flag decision without labels; exact match verified; names and types await human review. */

#include "hst/keyed_state.h"

extern int FUN_000950e0();

/* True when mode and key match, the frame check passes and the flag matches (or the mode is 0 or 5). */
int FUN_00095058(KeyedState *self,int mode,int key,unsigned int frame,unsigned char flag)
{
  if (self->mode == mode && self->key == key && FUN_000950e0(self, frame)) {
    if (self->flag == flag || self->mode == 0 || self->mode == 5)
      return 1;
  }
  return 0;
}
