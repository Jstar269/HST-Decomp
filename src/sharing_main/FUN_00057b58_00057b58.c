/* HSTMATCH module=hstp_trans_main.prx start=0x00057b58 end=0x00057bdc symbol=FUN_00057b58 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent (Codex, gpt-6.3-astra): use the buffer owner and count source members; exact match verified; names and types await human review. */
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
extern u32 FUN_0002fe30(int param_1);
extern void FUN_00057bdc();
extern void FUN_00058514();
extern void FUN_000589c0();

void FUN_00057b58(Buffers *self)
{
  int iVar1;
  void *buffer;

  FUN_00057bdc();
  if (self->source != 0) {
    iVar1 = (self->source->unk08 != 0)
               ? FUN_0002fe30(self->source->unk08)
               : 0;
    buffer = FUN_00010184(0x10,iVar1 << 6);
    self->first = buffer;
    buffer = FUN_00010184(0x10,iVar1 << 6);
    self->second = buffer;
    FUN_000589c0(self);
  }
  FUN_00058514(self);
}
