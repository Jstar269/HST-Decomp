/* HSTMATCH module=hstp_trans_main.prx start=0x0028cd04 end=0x0028cdb4 symbol=FUN_0028cd04 lang=c++ */
/* Clone of src/eboot/FUN_0027ba20_0027ba20.cpp (hstclone.py tag u5cr1s): addresses substituted; the EBOOT text (Codex, gpt-6.3-astra) carried over by an AI agent (Claude Code, claude-opus-5-6): walk the owned pointer array; exact match verified; names and types await human review. */
#include "hst/types.h"

#define OWNED_COUNT 3

extern "C" {
extern u8 DAT_003b2f2c;
extern void FUN_00000a00(...);
extern void * FUN_0001ed28(...);
}
struct Owned { virtual ~Owned(); };
struct Holder {
  const void *vptr;           /* 0x00 */
  char pad04[0x3c - 4];
  Owned *owned[OWNED_COUNT];  /* 0x3c */
};

/* Destructor: delete the owned objects, run the base destructor and free the object when flag > 0. */
extern "C" Holder * FUN_0028cd04(Holder *self,short flag)
{
  Owned *child;
  int i;

  if (self != (Holder *)0x0) {
    self->vptr = &DAT_003b2f2c;
    i = 0;
    do {
      child = self->owned[i];
      if (child != 0) {
        delete child;
        self->owned[i] = 0;
      }
      i = i + 1;
    } while (i < OWNED_COUNT);
    FUN_0001ed28(self,0);
    if (0 < flag) {
      FUN_00000a00(self);
    }
  }
  return self;
}
