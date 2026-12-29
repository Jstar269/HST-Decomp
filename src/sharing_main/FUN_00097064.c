/* HSTMATCH module=hstp_trans_main.prx start=0x00097064 end=0x000970ec symbol=FUN_00097064 lang=c99 */
/* Clone of src/eboot/FUN_00095058.c (hstclone.py tag u3r3s), corrected by an AI agent (Codex, gpt-6.3-astra): returned the frame and flag decision without labels; exact match verified; names and types await human review. */

#include "hst/keyed_state.h"

extern int FUN_000970ec();

/* True when mode and key match, the frame check passes and the flag matches (or the mode is 0 or 5). */
int FUN_00097064(KeyedState *self,int mode,int key,unsigned int frame,unsigned char flag)
{
  if (self->mode == mode && self->key == key && FUN_000970ec(self, frame)) {
    if (self->flag == flag || self->mode == 0 || self->mode == 5)
      return 1;
  }
  return 0;
}
