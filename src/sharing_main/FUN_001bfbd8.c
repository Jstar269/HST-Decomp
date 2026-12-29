/* HSTMATCH module=hstp_trans_main.prx start=0x001bfbd8 end=0x001bfc3c symbol=FUN_001bfbd8 lang=c99 */
/* Clone of src/eboot/FUN_001b1be0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: the handle tested first is FUN_00063930's argument (Ghidra dropped it, so retail loads it into a0); readability pass; exact match verified; names and types await human review. */
#include "hst/slot_fade.h"

extern void FUN_000637a8();
extern int FUN_00063930(int);
extern int FUN_00063a00();

/* If handle_cur is set: clear it when FUN_00063930 rejects it, otherwise call FUN_000637a8(handle, 1) when FUN_00063a00 reports less than 1. */
void FUN_001bfbd8(SlotFadeTable **ctx)
{
  int handle;
  int ok;
  SlotFadeTable *self;
  
  self = *ctx;
  handle = self->handle_cur;
  if (handle <= 0) {
    return;
  }
  ok = FUN_00063930(handle);
  if (ok == 0) {
    self->handle_cur = -1;
  }
  else {
    ok = FUN_00063a00(self->handle_cur);
    if (ok < 1) {
      FUN_000637a8(self->handle_cur,1);
    }
  }
}
