/* HSTMATCH module=hstp_trans_main.prx start=0x000f4b48 end=0x000f4c2c symbol=FUN_000f4b48 lang=c++ */
/* Clone of src/eboot/deleting_dtor_two_slots_000ef480.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a5, variant v17c) corrected by an AI agent: flag byte typed unsigned char, the global pointer read once into a local inside the flag block, locals declared index/walking pointer/element; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

enum { SLOT_COUNT = 2 };

struct VC_0 { virtual ~VC_0(); };

struct GlobalState {
  char pad00[0xc];
  int unkc;                 /* 0x0c */
  char pad10[0x52 - 0x10];
  u8 unk52;                 /* 0x52 */
};

struct Self {
  const void *vtable;       /* 0x00 */
  char pad04[0x55 - 0x4];
  u8 registered;            /* 0x55 when set, the global state is reset on destruction */
  char pad56[0x94 - 0x56];
  VC_0 *slots[SLOT_COUNT];  /* 0x94 */
  void *owned;              /* 0x9c released with FUN_0005c688 */
};

extern "C" {
extern u8 DAT_003b0bc0;
extern GlobalState * DAT_003daec4;
extern void FUN_00000a00(...);
extern int FUN_0005c688(...);
extern u32 * FUN_001087a8(...);
}

/* Deleting destructor: releases the owned object and the two slot objects, then runs the base destructor. */
extern "C" Self * FUN_000f4b48(Self *self,short delete_flag)
{
  int i;
  VC_0 *item;

  if (self != 0) {
    self->vtable = &DAT_003b0bc0;
    if (self->owned != 0) {
      FUN_0005c688(self->owned,1);
      self->owned = 0;
    }
    i = 0;
    do {
      item = self->slots[i];
      if (item != 0) {
        delete item;
        self->slots[i] = 0;
      }
      i = i + 1;
    } while (i < SLOT_COUNT);
    if (self->registered != 0) {
      GlobalState *g = DAT_003daec4;
      g->unkc = 0;
      g->unk52 = 0;
    }
    FUN_001087a8(self,0);
    if (0 < delete_flag) {
      FUN_00000a00(self);
    }
  }
  return self;
}
