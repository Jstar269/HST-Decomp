/* HSTMATCH module=EBOOT.BIN start=0x0005ca5c end=0x0005cab0 symbol=FUN_0005ca5c lang=c99 */
/* Clone of src/sharing_main/FUN_0005d7e8.c (hstclone.py tag c20r) corrected by an AI agent (Codex, gpt-6.3-astra): name the allocation pointer and element count; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_000009e4();
typedef struct Array {
    char pad00[0x20];
    int count;
    void *data;
} Array;

extern void *FUN_00000a90();

void FUN_0005ca5c(Array *self,int param_2)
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
