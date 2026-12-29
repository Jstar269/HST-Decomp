/* HSTMATCH module=hstp_trans_main.prx start=0x001c2280 end=0x001c230c symbol=FUN_001c2280 lang=c99 */
/* Clone of src/eboot/update_float_state_001b413c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: fixed parameter types, helper prototype and call arguments, and the early-return flow; readability pass; exact match verified; names and types await human review. */
#include "hst/slot_fade.h"

extern void FUN_000637a8();
extern void FUN_000639e0(int, float, int);

/* Apply `level` (0.0f to 1.0f, scaled to 0..128) to handle_a and record it. */
void FUN_001c2280(SlotFadeTable **ctx,float level,float amount)
{
  SlotFadeTable *self;
  
  self = *ctx;
  if (self->handle_a < 0) {
    return;
  }
  FUN_000639e0(self->handle_a,amount,(int)(level * 128.0f));
  if (level <= 0.0f) {
    self->handle_cur = self->handle_a;
  }
  else if (self->handle_cur >= 0) {
    FUN_000637a8(self->handle_cur,0);
    self->handle_cur = -1;
  }
  self->level = level;
}
