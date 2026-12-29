/* HSTMATCH module=hstp_trans_main.prx start=0x001c2450 end=0x001c2514 symbol=FUN_001c2450 lang=c99 */
/* Clone of src/eboot/FUN_001b4464_001b4464.c (hstclone.py tag u1r1s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the current fade handle and level in the shared slot table layout; exact match verified; names and types await human review. */
#include "hst/slot_fade.h"

extern void FUN_000637a8(int handle,int arg);
extern void FUN_000639e0(int handle,float amount,int level);

/* Switch between the two handles: nonzero `first` starts handle_a and quiets handle_b, zero does the reverse. */
void FUN_001c2450(SlotFadeTable **ctx,int first)
{
  SlotFadeTable *self = *ctx;

  if (first != 0) {
    if (self->handle_a >= 0) {
      FUN_000639e0(self->handle_a,0.5f,0);
      self->handle_cur = self->handle_a;
      self->level = 0.0f;
    }
    if (self->handle_b >= 0) {
      FUN_000639e0(self->handle_b,0.0f,128);
    }
  } else {
    if (self->handle_b >= 0) {
      FUN_000639e0(self->handle_b,0.5f,0);
    }
    if (self->handle_a < 0) return;
    FUN_000639e0(self->handle_a,0.0f,128);
    if (self->handle_cur >= 0) {
      FUN_000637a8(self->handle_cur,0);
      self->handle_cur = -1;
    }
    self->level = 1.0f;
  }
}
