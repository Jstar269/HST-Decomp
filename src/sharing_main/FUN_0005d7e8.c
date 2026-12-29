/* HSTMATCH module=hstp_trans_main.prx start=0x0005d7e8 end=0x0005d83c symbol=FUN_0005d7e8 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): name the allocation pointer and element count; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_000009e4();
typedef struct Array {
    char pad00[0x20];
    int count;
    void *data;
} Array;

extern void *FUN_00000a90();

void FUN_0005d7e8(Array *self,int param_2)
{
  void *data;

  if (self->data != 0) {
    FUN_000009e4(self->data);
    self->data = 0;
  }
  self->count = param_2;
  if (0 < param_2) {
    data = FUN_00000a90(param_2 << 6);
    self->data = data;
  }
}
