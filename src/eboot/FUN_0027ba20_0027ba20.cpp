/* HSTMATCH module=EBOOT.BIN start=0x0027ba20 end=0x0027bad0 symbol=FUN_0027ba20 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5/v17c) corrected by an AI agent (Codex, gpt-6.3-astra): walk the owned pointer array, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/types.h"

#define OWNED_COUNT 3

extern "C" {
extern u8 DAT_00309c44;
extern void FUN_00000a00(...);
extern void * FUN_0001f0f0(...);
}
struct Owned { virtual ~Owned(); };
struct Holder {
  const void *vptr;           /* 0x00 */
  char pad04[0x3c - 4];
  Owned *owned[OWNED_COUNT];  /* 0x3c */
};

/* Destructor: delete the owned objects, run the base destructor and free the object when flag > 0. */
extern "C" Holder * FUN_0027ba20(Holder *self,short flag)
{
  Owned *child;
  int i;

  if (self != (Holder *)0x0) {
    self->vptr = &DAT_00309c44;
    i = 0;
    do {
      child = self->owned[i];
      if (child != 0) {
        delete child;
        self->owned[i] = 0;
      }
      i = i + 1;
    } while (i < OWNED_COUNT);
    FUN_0001f0f0(self,0);
    if (0 < flag) {
      FUN_00000a00(self);
    }
  }
  return self;
}
