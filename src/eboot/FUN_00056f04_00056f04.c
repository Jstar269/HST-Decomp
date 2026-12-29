/* HSTMATCH module=EBOOT.BIN start=0x00056f04 end=0x00056f88 symbol=FUN_00056f04 lang=c99 */
/* Clone of src/sharing_main/FUN_00057b58_00057b58.c (hstclone.py tag u5cr2e) corrected by an AI agent (Codex, gpt-6.3-astra): use the buffer owner and count source members; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Source {
    char pad00[0x8];
    int unk08;
} Source;

typedef struct Buffers {
    char pad00[0x8c];
    Source *source;
    char pad90[0xd0];
    void *first;
    void *second;
} Buffers;

extern void *FUN_00010184();
extern u32 FUN_0002fe08(int param_1);
extern void FUN_00056f88();
extern void FUN_000578c0();
extern void FUN_00057d6c();

void FUN_00056f04(Buffers *self)
{
  int iVar1;
  void *buffer;

  FUN_00056f88();
  if (self->source != 0) {
    iVar1 = (self->source->unk08 != 0)
               ? FUN_0002fe08(self->source->unk08)
               : 0;
    buffer = FUN_00010184(0x10,iVar1 << 6);
    self->first = buffer;
    buffer = FUN_00010184(0x10,iVar1 << 6);
    self->second = buffer;
    FUN_00057d6c(self);
  }
  FUN_000578c0(self);
}
